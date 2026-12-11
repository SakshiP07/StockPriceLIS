# Stock Price Growth Analyzer

**A C++ implementation of the Longest Increasing Subsequence (LIS) algorithm**

Stock Price Growth Analyzer reads daily stock prices and finds the longest sequence of strictly increasing prices. The selected prices keep their original order, but they do not have to be consecutive.

## Example

```text
Input:  10 9 2 5 3 7 101 18
Output: 2 3 7 18
Length: 4
```

The result `2 3 7 18` is strictly increasing and is a longest subsequence for the given prices.

## Problem

Given `n` stock prices:

- A subsequence may skip any number of prices.
- The remaining prices must stay in their original order.
- Each selected price must be greater than the one before it.
- Duplicate prices do not extend the subsequence.
- The program returns both the LIS length and one valid LIS.

## How It Works

The program uses the `tails` and binary-search approach:

1. Maintain a sorted `tails` array.
2. `tails[i]` stores the smallest ending price for an increasing subsequence of length `i + 1`.
3. For each price, use `std::lower_bound` to find the first tail greater than or equal to it.
4. Replace that tail if it exists; otherwise, append the price to `tails`.
5. The final size of `tails` is the LIS length.

### Example Walkthrough

For `10 9 2 5 3 7 101 18`:

```text
10  -> [10]
9   -> [9]
2   -> [2]
5   -> [2, 5]
3   -> [2, 3]
7   -> [2, 3, 7]
101 -> [2, 3, 7, 101]
18  -> [2, 3, 7, 18]
```

At the end, `tails` contains four values, so the LIS length is 4.

The program also stores:

- `tailIndex`: the original position of each tail value
- `previousIndex`: the position of the previous price in the subsequence

These arrays allow the program to rebuild the actual subsequence as well as report its length.

## Features

- Strictly increasing subsequence calculation
- Binary-search-based LIS implementation
- Reconstruction of one longest subsequence
- Support for negative prices
- Support for duplicate prices
- Empty-list handling
- Input validation

## Complexity

Let `n` be the number of stock prices.

| Operation | Complexity |
|---|---:|
| Time | **O(n log n)** |
| Space | **O(n)** |

Each price requires one binary search. The reconstruction arrays use linear additional space.

## Project Structure

```text
StockPriceLIS/
├── src/
│   ├── lis.cpp      LIS algorithm implementation
│   ├── lis.h        LISResult type and function declaration
│   └── main.cpp     User input and output
├── test_cases/
│   └── test_cases.txt
├── .gitignore
└── README.md
```

## Requirements

- A C++ compiler with C++17 support
- A terminal or VS Code terminal

Recommended compilers:

- macOS: Clang or GCC
- Linux: GCC or Clang
- Windows: MinGW or MSYS2

## Compile and Run

### macOS or Linux

```bash
g++ -std=c++17 -Wall -Wextra -o stock_lis src/main.cpp src/lis.cpp
./stock_lis
```

### Windows

```bash
g++ -std=c++17 -Wall -Wextra -o stock_lis.exe src/main.cpp src/lis.cpp
./stock_lis.exe
```

## Program Input

Run the program, enter the number of days, and then enter the stock prices:

```text
Enter the number of days (0 if the list is empty): 8
Enter 8 stock prices (spaces or new lines are both fine):
10 9 2 5 3 7 101 18
```

### Complete Example

```text
============================================
   Stock Price Growth Analyzer
   Longest Increasing Subsequence (LIS)
============================================

Find the longest sequence of prices that keeps rising.
The days do not have to be consecutive, but their order stays the same.

Enter the number of days (0 if the list is empty): 8
Enter 8 stock prices (spaces or new lines are both fine):
10 9 2 5 3 7 101 18
Prices stored: 10 9 2 5 3 7 101 18

Longest Increasing Subsequence Length: 4
One Longest Increasing Subsequence: 2 3 7 18
```

## Input Rules

- Number of days: a whole number from `0` to `10000`
- Prices: whole numbers
- Negative prices are accepted
- Enter `0` for an empty price list
- Duplicate prices are allowed but do not count as growth

More examples are available in [test_cases/test_cases.txt](test_cases/test_cases.txt).

## Why Not Simple Dynamic Programming?

A basic dynamic-programming LIS solution compares every price with every earlier price and takes `O(n²)` time.

This implementation uses the sorted `tails` technique and binary search instead, reducing the time complexity to `O(n log n)`.

## Conclusion

This project demonstrates how an LIS problem can be solved without nested loops. By maintaining sorted tails and using binary search, it finds the LIS length efficiently and reconstructs one valid increasing subsequence from the original prices.
