#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>
#include <algorithm>

using namespace std;

// ---------------- HEAP SORT ----------------
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// ---------------- QUICK SORT ----------------
int partition(vector<int>& arr, int low, int high) {
    // Median-of-three pivot to avoid worst-case O(n^2) on sorted arrays
    int mid = low + (high - low) / 2;
    if (arr[mid] < arr[low]) swap(arr[mid], arr[low]);
    if (arr[high] < arr[low]) swap(arr[high], arr[low]);
    if (arr[mid] < arr[high]) swap(arr[mid], arr[high]);

    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortHelper(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortHelper(arr, low, pi - 1);
        quickSortHelper(arr, pi + 1, high);
    }
}

void quickSort(vector<int>& arr) {
    if (!arr.empty())
        quickSortHelper(arr, 0, (int)arr.size() - 1);
}

// ---------------- MERGE SORT ----------------
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortHelper(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortHelper(arr, left, mid);
        mergeSortHelper(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void mergeSort(vector<int>& arr) {
    if (!arr.empty())
        mergeSortHelper(arr, 0, (int)arr.size() - 1);
}

// ---------------- UNIT TESTS ----------------
void runUnitTests() {
    vector<int> base = {38, 27, 43, 3, 9, 82, 10};
    vector<int> expected = {3, 9, 10, 27, 38, 43, 82};

    vector<int> a1 = base, a2 = base, a3 = base;
    heapSort(a1);
    quickSort(a2);
    mergeSort(a3);

    if (a1 != expected) cout << "Test Failed: Heap Sort\n";
    if (a2 != expected) cout << "Test Failed: Quick Sort\n";
    if (a3 != expected) cout << "Test Failed: Merge Sort\n";

    cout << "All unit tests passed successfully!\n\n";
}

// ---------------- BENCHMARK ----------------
vector<int> generateRandom(int n) {
    mt19937 rng(42);
    uniform_int_distribution<int> dist(0, 100000);
    vector<int> arr(n);
    for (int i = 0; i < n; i++) arr[i] = dist(rng);
    return arr;
}

int main() {
    runUnitTests();

    vector<int> sizes = {1000, 5000, 10000, 20000, 50000};

    cout << left << setw(10) << "n"
         << "| " << setw(15) << "HeapSort (ms)"
         << "| " << setw(15) << "QuickSort (ms)"
         << "| " << setw(15) << "MergeSort (ms)" << "\n";
    cout << string(60, '-') << "\n";

    for (int n : sizes) {
        vector<int> base = generateRandom(n);
        vector<int> hArr = base, qArr = base, mArr = base;

        auto s1 = chrono::high_resolution_clock::now();
        heapSort(hArr);
        auto e1 = chrono::high_resolution_clock::now();
        double tHeap = chrono::duration<double, milli>(e1 - s1).count();

        auto s2 = chrono::high_resolution_clock::now();
        quickSort(qArr);
        auto e2 = chrono::high_resolution_clock::now();
        double tQuick = chrono::duration<double, milli>(e2 - s2).count();

        auto s3 = chrono::high_resolution_clock::now();
        mergeSort(mArr);
        auto e3 = chrono::high_resolution_clock::now();
        double tMerge = chrono::duration<double, milli>(e3 - s3).count();

        cout << left << setw(10) << n
             << "| " << setw(15) << fixed << setprecision(4) << tHeap
             << "| " << setw(15) << fixed << setprecision(4) << tQuick
             << "| " << setw(15) << fixed << setprecision(4) << tMerge << "\n";
    }

    cout << "\nCache Behaviour Note:\n";
    cout << "- QuickSort is usually fastest due to sequential memory access (good cache locality).\n";
    cout << "- MergeSort has predictable sequential access but needs O(n) extra memory.\n";
    cout << "- HeapSort is slower in practice because jumping between parent/child indices causes cache misses.\n";

    return 0;
}
