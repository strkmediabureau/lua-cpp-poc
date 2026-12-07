#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
extern "C" {
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
}

static size_t write_cb(char* ptr, size_t size, size_t nmemb, void* userdata) {
    static_cast<std::string*>(userdata)->append(ptr, size * nmemb);
    return size * nmemb;
}

// Sends a prompt to the AI API and returns the answer as text
static std::string ask_ai_http(const std::string& prompt) {
    const char* key = std::getenv("ANTHROPIC_API_KEY");
    if (!key) return "(AI explanation skipped: ANTHROPIC_API_KEY is not set)";

    nlohmann::json body = {
        {"model", "claude-haiku-5-5"},
        {"max_tokens", 200},
        {"messages", {{{"role", "user"}, {"content", prompt}}}}
    };
    std::string payload = body.dump();
    std::string response;

    CURL* curl = curl_easy_init();
    if (!curl) return "Error: could not initialise curl";

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, ("x-api-key: " + std::string(key)).c_str());
    headers = curl_slist_append(headers, "anthropic-version: 2023-06-01");
    headers = curl_slist_append(headers, "content-type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, "https://api.anthropic.com/v1/messages");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    CURLcode rc = curl_easy_perform(curl);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    if (rc != CURLE_OK) return "Error: request failed";

    try {
        auto j = nlohmann::json::parse(response);
        if (j.contains("error")) {
            return "API error: " + j["error"].value("message", "unknown");
        }
        return j["content"][0]["text"].get<std::string>();
    } catch (...) {
        return "Error: unexpected API response: " + response;
    }
}

// Lua binding: ask_ai(prompt) -> string
static int l_ask_ai(lua_State* L) {
    const char* prompt = luaL_checkstring(L, 1);
    std::string answer = ask_ai_http(prompt);
    lua_pushstring(L, answer.c_str());
    return 1;
}

int main() {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    lua_register(L, "ask_ai", l_ask_ai);

    // Load the Lua script that contains the business rules
    if (luaL_dofile(L, "scripts/rules.lua") != LUA_OK) {
        std::cerr << "Lua error: " << lua_tostring(L, -1) << std::endl;
        lua_close(L);
        return 1;
    }

    // C++ handles the input
    double price;
    int quantity;
    std::cout << "Price per item: ";
    std::cin >> price;
    std::cout << "Quantity: ";
    std::cin >> quantity;

    // Call Lua: calculate(price, quantity)
    lua_getglobal(L, "calculate");
    lua_pushnumber(L, price);
    lua_pushinteger(L, quantity);
    if (lua_pcall(L, 2, 1, 0) != LUA_OK) {
        std::cerr << "Lua error: " << lua_tostring(L, -1) << std::endl;
        lua_close(L);
        return 1;
    }
    double total = lua_tonumber(L, -1);
    lua_pop(L, 1);

    std::cout << std::fixed << std::setprecision(2)
              << "Total incl. VAT: EUR " << total << std::endl;

    // Call Lua: explain(price, quantity), which uses the AI
    lua_getglobal(L, "explain");
    lua_pushnumber(L, price);
    lua_pushinteger(L, quantity);
    if (lua_pcall(L, 2, 1, 0) == LUA_OK) {
        std::cout << "\nExplanation: " << lua_tostring(L, -1) << std::endl;
    } else {
        std::cerr << "Lua error: " << lua_tostring(L, -1) << std::endl;
    }

    lua_close(L);
    return 0;
}