# Heap Sort vs Quick Sort vs Merge Sort (C++)

A mini-project for **CS314: Heap Sort (2026)** that benchmarks **Heap Sort**, **Quick Sort**, and **Merge Sort** on random arrays from `n = 1,000` to `50,000` and explains the performance gaps in terms of **cache behaviour**.

## Why Quick Sort is Usually Fastest
Even though all three algorithms have $O(n \log n)$ average time complexity:
- **Quick Sort:** Best cache locality (scans elements sequentially in-place).
- **Merge Sort:** Good sequential access, but allocates $O(n)$ extra memory during merging.
- **Heap Sort:** Worst cache locality because jumping between index `i` and `2*i + 1` causes frequent cache misses.

## How to Run
- **Visual Studio:** Create an Empty Project (C++), add `main.cpp` to Source Files, and press `Ctrl + F5`.
- **OnlineGDB:** Paste `main.cpp` into an online C++ compiler and click **Run**.
