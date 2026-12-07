-- Business rules live here, so they can change without recompiling the C++ code.
local VAT_RATE = 0.21
local DISCOUNT_RATE = 0.10
local DISCOUNT_THRESHOLD = 10

-- Deterministic calculation: the AI never touches the numbers.
function calculate(price, quantity)
    local subtotal = price * quantity
    if quantity >= DISCOUNT_THRESHOLD then
        subtotal = subtotal * (1 - DISCOUNT_RATE)
    end
    return subtotal * (1 + VAT_RATE)
end

-- Uses the AI only to explain the result in plain language.
function explain(price, quantity)
    local total = calculate(price, quantity)
    local prompt = string.format(
        "Explain in 2 short sentences, in plain English, how this order total was formed. " ..
        "Price per item: %.2f, quantity: %d, a discount of %.0f%% applies from %d items, " ..
        "VAT %.0f%%, final total: %.2f.",
        price, quantity, DISCOUNT_RATE * 100, DISCOUNT_THRESHOLD, VAT_RATE * 100, total)
    return ask_ai(prompt)
end