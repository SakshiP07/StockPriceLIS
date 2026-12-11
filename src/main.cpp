// main.cpp
// Stock Price Growth Analyzer
// Reads prices and prints one Longest Increasing Subsequence.

#include "lis.h"

#include <iostream>
#include <limits>
#include <vector>

using namespace std;

// Drop the rest of the current input line after a bad or finished read.
static void clearLine() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static void printTitle() {
    cout << "============================================\n";
    cout << "   Stock Price Growth Analyzer\n";
    cout << "   Longest Increasing Subsequence (LIS)\n";
    cout << "============================================\n\n";
    cout << "Find the longest sequence of prices that keeps rising.\n";
    cout << "The days do not have to be consecutive, but their order stays the same.\n\n";
}

static void printSequence(const vector<int>& values) {
    if (values.empty()) {
        cout << "(none)";
        return;
    }

    for (size_t i = 0; i < values.size(); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << values[i];
    }
}

static void readPrices(vector<int>& prices) {
    int days = 0;

    while (true) {
        cout << "Enter the number of days (0 if the list is empty): ";
        if (!(cin >> days)) {
            // End of input should stop the program instead of asking forever.
            if (cin.eof()) {
                prices.clear();
                return;
            }
            cout << "Invalid input. Please enter a whole number.\n";
            clearLine();
            continue;
        }

        if (days < 0) {
            cout << "Number of days cannot be negative. Try again.\n";
            continue;
        }

        // Keeps a typing mistake from creating a huge list during the demo.
        if (days > 10000) {
            cout << "Please enter 10000 or fewer days for this program.\n";
            continue;
        }

        break;
    }

    prices.clear();

    if (days == 0) {
        clearLine();
        cout << "Empty input accepted. LIS length will be 0.\n";
        return;
    }

    while (true) {
        cout << "Enter " << days << " stock prices (spaces or new lines are both fine):\n";

        prices.assign(days, 0);
        bool valid = true;

        for (int i = 0; i < days; i++) {
            if (!(cin >> prices[i])) {
                if (cin.eof()) {
                    cout << "\nInput ended before all prices were entered.\n";
                    prices.clear();
                    return;
                }
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "Invalid price. Enter integers only (negative prices are allowed).\n";
            clearLine();
            continue;
        }

        clearLine();
        break;
    }

    cout << "Prices stored: ";
    printSequence(prices);
    cout << "\n";
}

int main() {
    printTitle();

    vector<int> prices;
    readPrices(prices);

    // Nothing was read, for example if the input ended immediately.
    if (cin.eof() && prices.empty()) {
        return 0;
    }

    LISResult result = lisBinarySearch(prices);

    cout << "\nLongest Increasing Subsequence Length: " << result.length << "\n";
    cout << "One Longest Increasing Subsequence: ";
    printSequence(result.subsequence);
    cout << "\n";

    return 0;
}
