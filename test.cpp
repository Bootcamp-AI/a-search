#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm> 

using std::cout;
using std::vector;
using std::abs;
using std::sort;

// Forward declarations of types and functions defined in main.cpp.
// We rely on main.cpp defining the enum class State before including this file.
// Since State::kPath is used in tests, we rely on its full definition being available.
enum class State; // Forward declaration is enough if only pointers/references are used, but here we assume the full definition exists in main.cpp before the #include.
bool Compare(const vector<int> node1, const vector<int> node2);
int Heuristic(int x1, int y1, int x2, int y2);
void AddToOpen(int x, int y, int g, int h, vector<vector<int>> &openlist, vector<vector<State>> &grid);
void CellSort(vector<vector<int>> *v);
vector<vector<State>> Search(vector<vector<State>> grid, int init[2], int goal[2]);


/**
 * @brief Executes unit tests on the Heuristic function (Manhattan Distance).
 */
void TestHeuristic() {
    cout << "\n------------------------------------------\n";
    cout << "Running Heuristic Test (Manhattan Distance)...\n";

    // Case 1: Simple movement on both axes.
    int h1 = Heuristic(1, 2, 3, 4);
    int expected1 = 4; // |3-1| + |4-2| = 4
    if (h1 == expected1) {
        cout << "Test 1 Passed (Heuristic(1, 2, 3, 4) == 4)\n";
    } else {
        cout << "Test 1 Failed (Expected: " << expected1 << ", Obtained: " << h1 << ")\n";
    }

    // Case 4: Inverted coordinates to test absolute value.
    int h4 = Heuristic(5, 1, 2, 6);
    int expected4 = 8; // |2-5| + |6-1| = 8
    if (h4 == expected4) {
        cout << "Test 2 Passed (Heuristic(5, 1, 2, 6) == 8)\n";
    } else {
        cout << "Test 1 Failed (Expected: " << expected4 << ", Obtained: " << h4 << ")\n";
    }

    cout << "Test Heuristic Completed.\n";
    cout << "------------------------------------------\n";
}


/**
 * @brief Executes unit tests on the Compare function and the CellSort function.
 */
void TestCompare() {
    cout << "\n------------------------------------------\n";
    cout << "Running Test Compare (Compare) and Sort (CellSort)...\n";

    // Node format: {x, y, g, h}
    vector<int> node_a{0, 0, 5, 5}; // f = 10
    vector<int> node_b{0, 0, 3, 6}; // f = 9
    vector<int> node_c{0, 0, 7, 3}; // f = 10

    // Test 1: Compare A (f=10) > B (f=9) -> True
    if (Compare(node_a, node_b) == true) {
        cout << "Test 1 Passed (Compare: A > B: 10 > 9)\n";
    } else {
        cout << "Test 1 Failed (Compare: A > B: Expected True, Obtained False)\n";
    }

    // Test 2: Compare A (f=10) > C (f=10) -> False (since it must be strictly greater)
    if (Compare(node_a, node_c) == false) {
        cout << "Test 2 Passed (Compare: A > C: 10 > 10)\n";
    } else {
        cout << "Test 2 Failed (Compare: A > C: Expected False, Obtained True)\n";
    }
    
    // Test 3: CellSort - Test sorting order
    vector<vector<int>> list_to_sort {node_b, node_a, node_c}; // Initial f: 9, 10, 10
    CellSort(&list_to_sort);

    // After sort (descending f-value), the node with the lowest f-value (node_b, f=9) should be at the back.
    if (list_to_sort.back()[2] + list_to_sort.back()[3] == 9) {
        cout << "Test 3 Passed (CellSort: The node with the lowest f-valor (f=9) is at the end)\n";
    } else {
        cout << "Test 3 Failed (CellSort: Incorrect sorting)\n";
    }

    cout << "Comparison and Ordering Test Completed.\n";
    cout << "------------------------------------------\n";
}


/**
 * @brief Executes unit tests on the AddToOpen function.
 */
void TestAddToOpen() {
    cout << "\n------------------------------------------\n";
    cout << "Running AddToOpen Test()...\n";

    int x = 1;
    int y = 2;
    int g = 5;
    int h = 3;
    vector<vector<int>> openlist {};
    // Create a mock 3x3 grid
    vector<vector<State>> grid {
        {State::kEmpty, State::kEmpty, State::kEmpty},
        {State::kEmpty, State::kEmpty, State::kEmpty},
        {State::kEmpty, State::kEmpty, State::kEmpty}
    };

    AddToOpen(x, y, g, h, openlist, grid);

    // Test 1: Check openlist size
    if (openlist.size() == 1) {
        cout << "Test 1 Passed (Openlist size is 1)\n";
    } else {
        cout << "Test 1 Failed (Openlist Size. Expected 1, Obtained " << openlist.size() << ")\n";
    }

    // Test 2: Check node content {x, y, g, h}
    if (openlist[0][0] == x && openlist[0][1] == y && openlist[0][2] == g && openlist[0][3] == h) {
        cout << "Test 2 Passed (Node content is correct): {1, 2, 5, 3})\n";
    } else {
        cout << "Test 2 Failed (Incorrect node content. Expected {1, 2, 5, 3}, Obtained {" << openlist[0][0] << ", " << openlist[0][1] << ", " << openlist[0][2] << ", " << openlist[0][3] << "})\n";
    }

    // Test 3: Check grid state. Since State::kClosed is a numeric value, 
    // we assume it is correctly defined in main.cpp.
    // If the grid definition in main.cpp is loaded, this comparison should work.
    if (grid[x][y] == State::kClosed) {
        cout << "Test 3 Passed (Cell marked as kClosed)\n";
    } else {
        // Outputting the integer cast is a good debugging technique
        cout << "Test 3 Failed (Cell not marked as kClosed. Obtained " << static_cast<int>(grid[x][y]) << ")\n";
    }
    
    cout << "AddToOpen() Test Completed.\n";
    cout << "------------------------------------------\n";
}


/**
 * @brief Executes unit tests on the current Search function stub.
 */
void TestSearch() {
    cout << "\n------------------------------------------\n";
    cout << "Running Test Search()...\n";

    // Test 1: Check edge case where init == goal (Search should succeed immediately)
    vector<vector<State>> grid_success {
        {State::kEmpty, State::kEmpty},
        {State::kEmpty, State::kEmpty}
    };
    int init_success[2] = {1, 1};
    int goal_success[2] = {1, 1};
    
    auto solution_success = Search(grid_success, init_success, goal_success);
    
    // If successful, the returned grid should not be empty and the goal cell should be kPath.
    if (!solution_success.empty() && solution_success[1][1] == State::kPath) {
         cout << "Test 1 Passed (Init == Goal: Found the goal immediately and marked it as kPath)\n";
    } else {
         cout << "Test 1 Failed (Init == Goal: Did not mark goal as kPath. State: " << (solution_success.empty() ? -1 : static_cast<int>(solution_success[1][1])) << ")\n";
    }

    // Test 2: Search should fail when path is not immediately found (because ExpandNeighbors is a stub)
    vector<vector<State>> grid_fail {
        {State::kEmpty, State::kEmpty},
        {State::kEmpty, State::kEmpty}
    };
    int init_fail[2] = {0, 0};
    int goal_fail[2] = {1, 1};
    
    auto solution_fail = Search(grid_fail, init_fail, goal_fail);
    
    if (solution_fail.empty()) {
        cout << "Test 2 Passed (Init != Goal: Returns empty grid)\n";
    } else {
        cout << "Test 2 Failed (Init != Goal: Expected empty grid, Obtained grid with size " << solution_fail.size() << ")\n";
    }

    cout << "Search() Test Completed.\n";
    cout << "------------------------------------------\n";
}
