# Stock Price Growth Analyzer – Longest Increasing Subsequence (LIS)

A small C++ program for Case Study 126. It reads stock prices and finds the longest sequence that keeps increasing.

## Project introduction

An analyst looks at prices from day 1 to the last day. The goal is to pick the longest list of prices that goes up. The chosen days do not have to be next to each other. A price can be used only if it appears after the previous chosen price in the original list.

The program uses the method given in the case study: a list called `tails`, searched with binary search.

## Problem statement

Given `n` stock prices in the order of the days, find the Longest Increasing Subsequence (LIS).

- The subsequence must be strictly increasing. Each price must be greater than the previous chosen price.
- The original order of days must be kept.
- The chosen days do not need to be consecutive.
- Duplicate prices do not extend the sequence.
- Negative prices are valid.

Example from the case study:

```text
Input:
8
10 9 2 5 3 7 101 18

Output:
Longest Increasing Subsequence Length: 4
One Longest Increasing Subsequence: 2 3 7 18
```

## Objective

Find the length of the LIS, and also show one such subsequence, using the four steps from the case study:

1. Start with an empty `tails` list.
2. For each price, use binary search to find the first tail that is greater than or equal to the price.
3. If none is found, add the price at the end. Otherwise, replace that tail with the price.
4. The length of `tails` is the LIS length.

## Features

- Follows the case study steps directly.
- Checks the number of days and each price before running the algorithm.
- Works for negative prices, duplicate prices, and an empty list.
- Prints the LIS length and one increasing subsequence.

## Explanation of LIS

A subsequence is formed by deleting some prices and keeping the rest in the same order.

For the prices:

```text
10, 9, 2, 5, 3, 7, 101, 18
```

one increasing subsequence is:

```text
2, 3, 7, 18
```

- `2` comes before `3`, `3` comes before `7`, and `7` comes before `18`.
- The prices increase: 2 < 3 < 7 < 18.
- Some days are skipped. Skipping is allowed.
- No longer increasing subsequence exists, so the LIS length is 4.

The sequence must be strictly increasing. In `2 2 2 2 2`, no later `2` is greater than an earlier `2`, so the length is 1.

## Explanation of tails and lower_bound()

`tails[k]` is the smallest ending price of any increasing subsequence of length `k + 1` seen so far. A small ending value leaves more room for a later price to continue the streak.

For the example, `tails` changes like this:

```text
10        ->  [10]
9         ->  [9]            9 replaces 10
2         ->  [2]            2 replaces 9
5         ->  [2, 5]         5 is added at the end
3         ->  [2, 3]         3 replaces 5
7         ->  [2, 3, 7]
101       ->  [2, 3, 7, 101]
18        ->  [2, 3, 7, 18]  18 replaces 101
```

The size of `tails` at the end is the LIS length: 4.

`tails` stays sorted, so the program searches it with `lower_bound()` from the C++ STL.

`lower_bound(tails.begin(), tails.end(), price)` returns the first position whose value is greater than or equal to `price`.

- If that position exists, the current price replaces that tail.
- If it does not exist, the current price is larger than every tail, so it is added at the end.

Replacing `5` with `3` leaves a smaller ending price, which makes it possible to place `7` after `3`.

`lower_bound` is used because an equal price must not make the sequence longer. An equal price lands on the existing equal tail and replaces it.

`tails` by itself can lose older values when they are replaced. The program also stores:

- `tailIndex`: the day index of each value currently in `tails`
- `previousIndex`: the day that comes just before each price in its sequence

Starting from the last tail and following `previousIndex` rebuilds `2 3 7 18`.

## Why this method, and what simple DP means

The case study asks for this binary-search method. It mentions simple dynamic programming only as a comparison.

A simple DP solution checks every earlier day for every price, using two nested loops. That takes O(n²) time. This program does not use that method.

For one million prices, O(n²) is about one trillion steps. The `tails` method does one binary search per price, so it is O(n log n): about 20 million steps for one million prices. That is the outcome line of the case study.

## Time and space complexity

`n` is the number of days.

- Time: O(n log n). Each of the `n` prices does one `lower_bound`, and each search costs O(log n).
- Space: O(n), for `tails`, `tailIndex`, and `previousIndex`.

## Example input and output

```text
============================================
   Stock Price Growth Analyzer
   Longest Increasing Subsequence (LIS)
============================================

Enter the number of days (0 if the list is empty): 8
Enter 8 stock prices (spaces or new lines are both fine):
10 9 2 5 3 7 101 18
Prices stored: 10 9 2 5 3 7 101 18

Longest Increasing Subsequence Length: 4
One Longest Increasing Subsequence: 2 3 7 18
```

## Project structure

```text
StockPriceLIS/
├── src/
│   ├── main.cpp      reads input and prints the result
│   ├── lis.h         LISResult and the function declaration
│   └── lis.cpp       tails method using binary search
├── test_cases/
│   └── test_cases.txt
├── README.md
└── .gitignore
```

## How to compile and run in VS Code

1. Install a C++ compiler if it is not already installed.
   - macOS: run `xcode-select --install`
   - Windows: install MinGW or MSYS2 and add `g++` to PATH
2. Open VS Code.
3. Choose **File → Open Folder** and select the `StockPriceLIS` folder.
4. Open the terminal with **Terminal → New Terminal**.
5. Compile with C++17:

```bash
g++ -std=c++17 -Wall -Wextra -o stock_lis src/main.cpp src/lis.cpp
```

6. Run the program:

```bash
./stock_lis
```

On Windows, compile to `stock_lis.exe` and run `stock_lis.exe`.

7. Try the lists in `test_cases/test_cases.txt`.

The program checks the input before it runs:

- The number of days must be a whole number from 0 to 10000.
- Every price must be an integer. Negative prices are accepted.

## Short answers for the viva

**Which algorithm did you implement?**  
The `tails` method with binary search, which is the step-by-step method in Case Study 126.

**Why is the sample answer 4?**  
`2, 3, 7, 18` has four rising prices, and no increasing subsequence has five.

**Why is `2 2 2` not length 3?**  
The sequence must be strictly increasing. Equal values are not greater.

**What does `tails` store?**  
The smallest possible ending price for each subsequence length found so far.

**Where does simple DP come in?**  
Only in the outcome of the case study. Simple DP is O(n²). This method is O(n log n), so one million prices take about 20 million steps.
# StockPriceLIS
