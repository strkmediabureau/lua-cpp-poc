## About this project
This is a small proof of concept I built to explore combining C++ and Lua,
which I had no prior experience with. I created it in a few hours with the
help of an AI assistant (Claude), using it as a learning tool.
I understand the core concept (C++ embeds the Lua interpreter, calls Lua
functions and exposes C++ functions to Lua), but I'm not an expert in either
language yet. Feedback is welcome.

# Lua + C++ Price Calculator

A minimal proof of concept: C++ handles input/output, Lua holds the business rules.

## Why
Pricing rules (VAT, discounts) live in `scripts/rules.lua`.
Change them and rerun, no recompiling needed.

## Setup (macOS)
    xcode-select --install
    brew install lua pkg-config

## Run
    make run

## Structure
- `src/main.cpp`: input/output, embeds the Lua interpreter
- `scripts/rules.lua`: pricing rules

## AI explanation (optional)
Set `ANTHROPIC_API_KEY` to get a short AI-generated explanation of the total.
Without it, the calculator still works. The AI only explains the result;
all calculations are done in Lua.