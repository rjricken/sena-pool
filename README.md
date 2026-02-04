# SenaPool - A Lottery Analyzer CLI

A lightweight C++ tool designed to analyze lottery ticket sets for number diversity and mathematical overlap. It helps players balance their number distribution by ensuring they aren't spreading themselves too thin or concentrating too heavily on a few numbers.

### Key Features
- Unique Pool Tracking: Calculates the total count of unique numbers across all games (optimized for 60-number lotteries).
- Diversity Scoring: Applies a penalty factor if the unique number count exceeds a 15-number "buffer zone."
- Overlap Analysis: Calculates a 0.0 to 1.0 index of how much games share numbers (ideal range: 20–40%).
- Frequency Grouping: Displays a descending summary of "hot" numbers grouped by their recurrence across games.
- Fast I/O: Handles .txt files with space-separated numbers and newline-separated games.

### Prerequisites
- C++17 compatible compiler (GCC, Clang, or MSVC)
- CMake 3.10+

### Quick Start

```bash
just configure
just build
just run path/to/games.txt
```

## Data Format

The tool expects a plain text file where each line represents one game:
Plaintext

```plaintext
1 15 22 34 45 59
2 15 23 35 46 60
10 20 30 40 50 55 58
```