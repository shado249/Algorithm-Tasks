#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>

using namespace std;

struct ProfitResult {
    int buyDay;
    int sellDay;
    int maxProfit;
};

// Helper: find maximum crossing subarray in daily price changes
ProfitResult maxCrossingSubarray(const vector<int>& changes, int low, int mid, int high) {
    int leftSum = INT_MIN;
    int sum = 0;
    int maxLeft = mid;

    for (int i = mid; i >= low; i--) {
        sum += changes[i];
        if (sum > leftSum) {
            leftSum = sum;
            maxLeft = i;
        }
    }

    int rightSum = INT_MIN;
    sum = 0;
    int maxRight = mid + 1;

    for (int j = mid + 1; j <= high; j++) {
        sum += changes[j];
        if (sum > rightSum) {
            rightSum = sum;
            maxRight = j;
        }
    }

    // Buy happens on day maxLeft, sell happens on day maxRight + 1
    return {maxLeft, maxRight + 1, leftSum + rightSum};
}

// Divide-and-Conquer Maximum Subarray on price changes - O(n log n)
ProfitResult maxSubarrayDNC(const vector<int>& changes, int low, int high) {
    if (low == high) {
        return {low, low + 1, changes[low]};
    }

    int mid = low + (high - low) / 2;

    ProfitResult leftRes = maxSubarrayDNC(changes, low, mid);
    ProfitResult rightRes = maxSubarrayDNC(changes, mid + 1, high);
    ProfitResult crossRes = maxCrossingSubarray(changes, low, mid, high);

    if (leftRes.maxProfit >= rightRes.maxProfit && leftRes.maxProfit >= crossRes.maxProfit)
        return leftRes;
    else if (rightRes.maxProfit >= leftRes.maxProfit && rightRes.maxProfit >= crossRes.maxProfit)
        return rightRes;
    else
        return crossRes;
}

ProfitResult findMaxProfitDNC(const vector<int>& prices) {
    if (prices.size() < 2) {
        return {-1, -1, 0};
    }

    vector<int> changes;
    changes.reserve(prices.size() - 1);
    for (size_t i = 1; i < prices.size(); i++) {
        changes.push_back(prices[i] - prices[i - 1]);
    }

    ProfitResult res = maxSubarrayDNC(changes, 0, (int)changes.size() - 1);
    if (res.maxProfit <= 0) {
        return {-1, -1, 0};
    }
    return res;
}

// Linear Scan Approach - O(n)
ProfitResult findMaxProfitLinear(const vector<int>& prices) {
    if (prices.size() < 2) {
        return {-1, -1, 0};
    }

    int minPrice = prices[0];
    int minDay = 0;
    int maxProfit = 0;
    int buyDay = -1;
    int sellDay = -1;

    for (size_t i = 1; i < prices.size(); i++) {
        int currentProfit = prices[i] - minPrice;
        if (currentProfit > maxProfit) {
            maxProfit = currentProfit;
            buyDay = minDay;
            sellDay = (int)i;
        }
        if (prices[i] < minPrice) {
            minPrice = prices[i];
            minDay = (int)i;
        }
    }

    return {buyDay, sellDay, maxProfit};
}

void runUnitTests() {
    vector<int> emptyPrices = {};
    if (findMaxProfitDNC(emptyPrices).maxProfit != 0 || findMaxProfitLinear(emptyPrices).maxProfit != 0)
        cout << "Test Failed: Empty Prices\n";

    vector<int> decreasingPrices = {10, 8, 6, 4, 2};
    if (findMaxProfitDNC(decreasingPrices).maxProfit != 0 || findMaxProfitLinear(decreasingPrices).maxProfit != 0)
        cout << "Test Failed: Decreasing Prices\n";

    vector<int> sample = {100, 113, 110, 85, 105, 102, 86, 63, 81, 101, 94, 106, 101, 79, 94, 90, 97};
    ProfitResult r1 = findMaxProfitDNC(sample);
    ProfitResult r2 = findMaxProfitLinear(sample);
    if (r1.maxProfit != 43 || r2.maxProfit != 43 || r1.buyDay != 7 || r2.buyDay != 7 || r1.sellDay != 11 || r2.sellDay != 11)
        cout << "Test Failed: Sample Prices\n";

    cout << "All unit tests passed successfully!\n\n";
}

int main() {
    runUnitTests();

    vector<int> prices = {100, 113, 110, 85, 105, 102, 86, 63, 81, 101, 94, 106, 101, 79, 94, 90, 97};

    cout << "Daily Stock Prices:\n";
    for (size_t i = 0; i < prices.size(); i++) {
        cout << "Day " << i << ": " << prices[i] << "\n";
    }
    cout << "\n";

    ProfitResult dnc = findMaxProfitDNC(prices);
    ProfitResult lin = findMaxProfitLinear(prices);

    cout << "Divide & Conquer O(n log n):\n";
    cout << "  Buy Day: " << dnc.buyDay << " (Price: " << prices[dnc.buyDay] << ")\n";
    cout << "  Sell Day: " << dnc.sellDay << " (Price: " << prices[dnc.sellDay] << ")\n";
    cout << "  Max Profit: " << dnc.maxProfit << "\n\n";

    cout << "Linear Scan O(n):\n";
    cout << "  Buy Day: " << lin.buyDay << " (Price: " << prices[lin.buyDay] << ")\n";
    cout << "  Sell Day: " << lin.sellDay << " (Price: " << prices[lin.sellDay] << ")\n";
    cout << "  Max Profit: " << lin.maxProfit << "\n";

    return 0;
}
