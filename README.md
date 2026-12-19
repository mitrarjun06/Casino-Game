# Console Casino Management System (C++)

A lightweight, menu-driven C++ console application demonstrating Object-Oriented Programming (OOP) principles through a simulated casino. Players can register, buy chips with rupees (`Rs`), play **Blackjack** or **Dice Roll**, cash out, and view a session transaction report.

## Features

- **Player Management:** Register players with an ID, name, and email; track chip balances.
- **Chip Economy:**
  - Buy chips at `1 chip = Rs 10` (`amount / 10`).
  - Cash out chips at `Rs 10` per chip (`chips * 10`), resetting the player's chip balance to `0`.
- **Games (Polymorphic):**
  - **Blackjack (simplified):** Deals two random values (`1–10`) each to player and dealer, allows one Hit (`h`) or Stand (`s`), draws dealer cards until `>= 17`, and pays `2x` on win (`1x` return on push, `0` on bust/loss).
  - **Dice Roll:** Prompt for a sum guess (`2–12`), rolls two six-sided dice, and pays `5x` on an exact match.
- **Transaction Reporting:** Records every round (`Player ID`, `Game`, `Bet`, `Won`) in memory and prints a session report.
- **Basic Error Handling:** Uses `try`/`catch` and `std::runtime_error` for invalid player IDs during chip purchases, gameplay, and cash-outs.

## OOP & Code Structure

| Component | Role | Notes |
| :--- | :--- | :--- |
| `Person` | Abstract base class | Stores `id`, `name`, `email`; pure virtual `getInfo()`. |
| `Player` | Derived class (`Person`) | Manages `chips`, `buyChips()`, `bet()`, `addChips()`, `cashOut()`. |
| `Game` | Abstract base class | Pure virtual `play(int bet, string &msg)` and `name()`. |
| `Blackjack` / `Dice` | Concrete games (`Game`) | Implement round logic and payouts using `rand()`. |
| `Txn` | Struct | Stores transaction log entries in a `std::vector`. |

## Getting Started

### Prerequisites

- A C++11 (or newer) compiler such as `g++` or `clang++`.

### Compile & Run

```bash
g++ -std=c++17 -Wall -Wextra -o casino main.cpp
./casino
