// lis.cpp
// Longest Increasing Subsequence of stock prices.
//
// This is the tails method from Case Study 126.
// "Increasing" means strictly increasing:
// each chosen price must be greater than the one before it.
// Equal prices do not count as growth. Negative prices are allowed.

#include "lis.h"

#include <algorithm>  // reverse, lower_bound

using namespace std;

// Walk backward through previousIndex, then reverse the collected prices
// so they are shown from the earliest day to the latest day.
static vector<int> rebuildSubsequence(const vector<int>& prices,
                                      const vector<int>& previousIndex,
                                      int endIndex) {
    vector<int> sequence;

    int current = endIndex;
    while (current != -1) {
        sequence.push_back(prices[current]);
        current = previousIndex[current];
    }

    // The loop collected the sequence from the end back to the start.
    reverse(sequence.begin(), sequence.end());
    return sequence;
}

// ---------------------------------------------------------------------------
// Case Study 126: tails + binary search
//
// tails[len] stores the smallest possible LAST price of any increasing
// subsequence of length (len + 1) seen so far.
// A smaller ending price leaves more room for later prices to extend it.
// tails stays sorted, so lower_bound can search it in O(log n).
//
// For each price, lower_bound finds the first tail >= that price:
//   - If one exists, replace it.
//   - If none exists, the streak got longer, so add the price at the end.
//
// The length of tails is the LIS length.
//
// tailIndex[len]   -> index in prices of the value stored in tails[len]
// previousIndex[i] -> index of the price chosen just before prices[i]
// These two arrays rebuild one real subsequence. The case study example
// needs this, because it shows 2 3 7 18 and not only the length 4.
// ---------------------------------------------------------------------------
LISResult lisBinarySearch(const vector<int>& prices) {
    LISResult result;
    result.length = 0;

    int n = static_cast<int>(prices.size());
    if (n == 0) {
        return result;  // empty price list -> length 0
    }

    vector<int> tails;                  // smallest tail for each length; stays sorted
    vector<int> tailIndex;              // prices-index of each value in tails
    vector<int> previousIndex(n, -1);   // previous day used in the sequence ending at i

    for (int i = 0; i < n; i++) {
        // Step 2 of the case study: first tail that is >= the current price.
        // An equal price lands here too, so duplicates do not extend the streak.
        auto position = lower_bound(tails.begin(), tails.end(), prices[i]);
        int lengthIndex = static_cast<int>(position - tails.begin());

        // Remember the previous price before tails is changed.
        // Later replacements must not break this link.
        if (lengthIndex > 0) {
            previousIndex[i] = tailIndex[lengthIndex - 1];
        }

        if (position == tails.end()) {
            // Step 3: no tail is >= this price, so the streak grows by one.
            tails.push_back(prices[i]);
            tailIndex.push_back(i);
        } else {
            // Step 3: replace that tail with the current price.
            *position = prices[i];
            tailIndex[lengthIndex] = i;
        }
    }

    // Step 4: length of tails is the LIS length.
    // The last tail is the end of one longest increasing subsequence.
    int bestEnd = tailIndex.back();
    result.length = static_cast<int>(tails.size());
    result.subsequence = rebuildSubsequence(prices, previousIndex, bestEnd);
    return result;
}
