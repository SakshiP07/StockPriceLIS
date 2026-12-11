// lis.h
// Declaration for the Longest Increasing Subsequence (LIS) algorithm.
// The function body is in lis.cpp. This file only says what exists.

#ifndef LIS_H
#define LIS_H

#include <vector>

// The answer for one list of stock prices.
// length       -> how many prices are in the longest increasing run
// subsequence  -> one actual run, in the original left-to-right order
struct LISResult {
    int length;
    std::vector<int> subsequence;
};

// Longest increasing subsequence using binary search on a tails list.
// Time: O(n log n).  Space: O(n).
LISResult lisBinarySearch(const std::vector<int>& prices);

#endif
