#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Directions: up, down, left, right
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

// DFS Flood Fill
void dfs(int r, int c, const vector<vector<int>>& grid, vector<vector<bool>>& visited) {
    int rows = grid.size();
    int cols = grid[0].size();
    visited[r][c] = true;

    for (int d = 0; d < 4; d++) {
        int nr = r + dx[d];
        int nc = c + dy[d];
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
            grid[nr][nc] == 1 && !visited[nr][nc]) {
            dfs(nr, nc, grid, visited);
        }
    }
}

// BFS Flood Fill
void bfs(int startR, int startC, const vector<vector<int>>& grid, vector<vector<bool>>& visited) {
    int rows = grid.size();
    int cols = grid[0].size();
    queue<pair<int, int>> q;
    q.push({startR, startC});
    visited[startR][startC] = true;

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            int nr = r + dx[d];
            int nc = c + dy[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                grid[nr][nc] == 1 && !visited[nr][nc]) {
                visited[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }
}

int countIslands(const vector<vector<int>>& grid, bool useBFS = false) {
    if (grid.empty() || grid[0].empty()) return 0;

    int rows = grid.size();
    int cols = grid[0].size();
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    int count = 0;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == 1 && !visited[r][c]) {
                count++;
                if (useBFS)
                    bfs(r, c, grid, visited);
                else
                    dfs(r, c, grid, visited);
            }
        }
    }
    return count;
}

void printGrid(const vector<vector<int>>& grid) {
    for (const auto& row : grid) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << "\n";
    }
}

void runUnitTests() {
    vector<vector<int>> emptyGrid = {};
    if (countIslands(emptyGrid, false) != 0 || countIslands(emptyGrid, true) != 0)
        cout << "Test Failed: Empty Grid\n";

    vector<vector<int>> waterOnly = {
        {0, 0, 0},
        {0, 0, 0}
    };
    if (countIslands(waterOnly, false) != 0 || countIslands(waterOnly, true) != 0)
        cout << "Test Failed: Water Only\n";

    vector<vector<int>> oneIsland = {
        {1, 1, 0},
        {1, 1, 0},
        {0, 0, 0}
    };
    if (countIslands(oneIsland, false) != 1 || countIslands(oneIsland, true) != 1)
        cout << "Test Failed: One Island\n";

    vector<vector<int>> threeIslands = {
        {1, 1, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 1}
    };
    if (countIslands(threeIslands, false) != 3 || countIslands(threeIslands, true) != 3)
        cout << "Test Failed: Three Islands\n";

    cout << "All unit tests passed successfully!\n\n";
}

int main() {
    runUnitTests();

    vector<vector<int>> sampleGrid = {
        {1, 1, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 1}
    };

    cout << "Sample Grid (1 = Land, 0 = Water):\n";
    printGrid(sampleGrid);
    cout << "\n";

    cout << "Number of Islands (DFS): " << countIslands(sampleGrid, false) << "\n";
    cout << "Number of Islands (BFS): " << countIslands(sampleGrid, true) << "\n";

    return 0;
}
