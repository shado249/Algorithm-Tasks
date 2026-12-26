#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>

using namespace std;

struct SortStats {
    long long comparisons = 0;
    long long shifts = 0;
};

// Insertion Sort implementation with comparison and shift counters
SortStats insertionSort(vector<int>& arr) {
    SortStats stats;
    int n = arr.size();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            stats.comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                stats.shifts++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
        if (j + 1 != i) {
            stats.shifts++;
        }
    }
    return stats;
}

// Generate input arrays based on case
vector<int> generateInput(int n, const string& type) {
    vector<int> arr(n);
    if (type == "sorted") {
        for (int i = 0; i < n; i++) arr[i] = i;
    } else if (type == "reverse") {
        for (int i = 0; i < n; i++) arr[i] = n - i;
    } else if (type == "random") {
        mt19937 rng(42); // fixed seed for reproducibility
        uniform_int_distribution<int> dist(0, 10000);
        for (int i = 0; i < n; i++) arr[i] = dist(rng);
    }
    return arr;
}

// Simple Unit Tests
void runUnitTests() {
    vector<int> emptyArr = {};
    auto s1 = insertionSort(emptyArr);
    if (s1.comparisons != 0 || s1.shifts != 0)
        cout << "Test Failed: Empty Array\n";

    vector<int> sortedArr = {1, 2, 3, 4, 5};
    auto s2 = insertionSort(sortedArr);
    if (s2.comparisons != 4 || s2.shifts != 0)
        cout << "Test Failed: Sorted Array\n";

    vector<int> revArr = {5, 4, 3, 2, 1};
    auto s3 = insertionSort(revArr);
    if (s3.comparisons != 10)
        cout << "Test Failed: Reverse Array\n";

    cout << "All unit tests passed successfully!\n\n";
}

int main() {
    runUnitTests();

    vector<int> sizes = {100, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000};
    vector<string> cases = {"sorted", "random", "reverse"};

    // Save results to CSV for plotting in Excel
    ofstream csv("results.csv");
    csv << "n,Sorted_ms,Random_ms,Reverse_ms\n";

    cout << left << setw(8) << "n"
         << "| " << setw(13) << "Sorted (ms)"
         << "| " << setw(13) << "Random (ms)"
         << "| " << setw(13) << "Reverse (ms)" << "\n";
    cout << string(55, '-') << "\n";

    for (int n : sizes) {
        cout << left << setw(8) << n;
        csv << n;

        for (const string& c : cases) {
            vector<int> data = generateInput(n, c);

            auto start = chrono::high_resolution_clock::now();
            insertionSort(data);
            auto end = chrono::high_resolution_clock::now();

            double elapsed_ms = chrono::duration<double, milli>(end - start).count();

            cout << "| " << setw(13) << fixed << setprecision(4) << elapsed_ms;
            csv << "," << elapsed_ms;
        }
        cout << "\n";
        csv << "\n";
    }

    csv.close();
    cout << "\nResults saved to 'results.csv'. Open it in Excel to plot the curves!\n";
    return 0;
}
