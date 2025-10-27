#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath> // Include cmath for abs

using std::cout;
using std::ifstream;
using std::istringstream;
using std::string;
using std::vector;
using std::abs;

// Define the possible states for a cell on the grid.
enum class State {kEmpty, kObstacle, kClosed};


// Parses a single line from the board file into a vector of State enums.
vector<State> ParseLine(string line) {
    istringstream sline(line);
    int n;
    char c;
    vector<State> row;
    while (sline >> n >> c && c == ',') {
      if (n == 0) {
        row.push_back(State::kEmpty);
      } else {
        row.push_back(State::kObstacle);
      }
    }
    return row;
}


// Reads the board file and returns the grid as a vector of vectors of State.
vector<vector<State>> ReadBoardFile(string path) {
    ifstream myfile (path);
    vector<vector<State>> board{};
    if (myfile) {
        string line;
        while (getline(myfile, line)) {
            vector<State> row = ParseLine(line);
            board.push_back(row);
        }
    }
    return board;
}

// Calculates the Manhattan distance heuristic.
int Heuristic(int x1, int y1, int x2, int y2) {
    return abs(x2 - x1) + abs(y2 - y1);
}

/**
 * @brief Compares the f-values of two A* nodes.
 * * Used for sorting the open list in descending order (highest f-value first).
 * The node format is {x, y, g, h}. The f-value is g + h.
 * * @param node1 The first node to compare.
 * @param node2 The second node to compare.
 * @return true if node1's f-value is greater than node2's f-value.
 */
bool Compare(const vector<int> node1, const vector<int> node2) {
    // Indices: 2 is g (cost), 3 is h (heuristic)
    int f1 = node1[2] + node1[3];
    int f2 = node2[2] + node2[3];
    return f1 > f2;
}



/**
 * Adds a new node to the open list and marks its corresponding cell in the grid
 * as kClosed to prevent re-addition.
 *
 * @param x The x-coordinate of the node.
 * @param y The y-coordinate of the node.
 * @param g The cost-so-far (g-value) of the node.
 * @param h The heuristic value (h-value) of the node.
 * @param openlist Reference to the vector storing open nodes {x, y, g, h}.
 * @param grid Reference to the grid to mark the cell as kClosed.
 */
void AddToOpen(int x, int y, int g, int h, vector<vector<int>>& openlist, vector<vector<State>>& grid) {
    // 1. Create a vector<int> node with the form {x, y, g, h} and push to openlist.
    vector<int> node{x, y, g, h};
    openlist.push_back(node);

    // 2. Set the grid value for the x and y coordinates to the enum value kClosed.
    grid[x][y] = State::kClosed;
}


/** * Implementation of A* search algorithm (Currently a stub)
 */
vector<vector<State>> Search(vector<vector<State>> grid, int init[2], int goal[2]) {

    vector<vector<int>> open_list{}; // Initialized the open vector

    int x_start = init[0];
    int y_start = init[1];
    int g_start = 0;
    int h_start = Heuristic(x_start, y_start, goal[0], goal[1]);

    AddToOpen(x_start, y_start, g_start, h_start, open_list, grid);

    cout << "Open list size after adding initial node: " << open_list.size() << "\n";

    cout << "No path found! (Search function is a stub)" << "\n";
    return std::vector<vector<State>> {};
}

// Returns a string representation (emoji) for the cell state.
string CellString(State cell) {
    switch(cell) {
        case State::kObstacle: return "⛰️   ";
        case State::kClosed: return "⚪   "; // Represents a visited/closed node
        default: return "0   "; 
    }
}

// Prints the current state of the board to the console.
void PrintBoard(const vector<vector<State>> board) {
    for (int i = 0; i < board.size(); i++) {
        for (int j = 0; j < board[i].size(); j++) {
            cout << CellString(board[i][j]);
        }
        cout << "\n";
    }
}

#include "test.cpp" // For testing solution

// Simplified main function for demonstration
int main() {
    int init[2]{0, 0};
    int goal[2]{4, 5};
    auto board = ReadBoardFile("1.board");
    
    // Demonstrate Compare function (for testing/reference)
    vector<int> node_a{0, 0, 5, 5}; // f = 10
    vector<int> node_b{0, 0, 3, 6}; // f = 9
    cout << "\nTesting Compare function: \n";
    cout << "A (f=10) > B (f=9)? " << (Compare(node_a, node_b) ? "True" : "False") << "\n";
    
    auto solution = Search(board, init, goal);
    
    cout << "\nBoard after running Search (initial node marked kClosed):\n";
    PrintBoard(board);

    // Tests
    TestHeuristic();
}
