/*
 * Name       : Ali Murtaza
 * Reg No     : L1S26BSCS0113
 * Assignment : 03 - Pointers
 * Question   : Q4 - Price Window
 */

#include <iostream>
#include <fstream>
using namespace std;

int windowSum(const int* start, int len);
const int* highest(const int* first, const int* last);

int main() {
    ifstream inFile("prices.txt");
    if (!inFile) {
        cout << "prices.txt not found!" << endl;
        return 0;
    }

    int w;
    if (!(inFile >> w) || w <= 0) {
        cout << "Invalid window size!" << endl;
        return 0;
    }

    int prices[60];
    int n = 0;

    while (n < 60 && inFile >> prices[n]) {
        n++;
    }
    inFile.close();

    if (n < w) {
        cout << "Not enough prices!" << endl;
        return 0;
    }

    ofstream outFile("windows.txt");
    if (!outFile) {
        return 0;
    }

    int bestTotal = windowSum(prices, w);
    int bestStart = 0;

    for (int k = 0; k <= n - w; k++) {
        int total = windowSum(prices + k, w);
        outFile << "Days " << k + 1 << "-" << k + w << ": " << total << endl;

        if (total > bestTotal) {
            bestTotal = total;
            bestStart = k;
        }
    }
    outFile.close();

    const int* high = highest(prices, prices + n - 1);
    int highDay = (high - prices) + 1;

    cout << "Days read: " << n << endl;
    cout << "Window size: " << w << endl;
    cout << "Best window: days " << bestStart + 1 << "-" << bestStart + w
         << ", total " << bestTotal << endl;
    cout << "Average in best window: " << static_cast<double>(bestTotal) / w << endl;
    cout << "Highest price: " << *high << " on day " << highDay << endl;
    cout << "Output file: windows.txt" << endl;

    return 0;
}

int windowSum(const int* start, int len) {
    int total = 0;
    const int* p = start;
    for (int i = 0; i < len; i++) {
        total += *p;
        p++;
    }
    return total;
}

const int* highest(const int* first, const int* last) {
    const int* best = first;
    for (const int* p = first + 1; p <= last; p++) {
        if (*p > *best) {
            best = p;
        }
    }
    return best;
}
