#include <iostream>
#include <vector>
#include <numeric>

// Declaraciones de funciones del archivo principal para que el compilador las conozca.
// En un escenario real, estas estarían en un archivo de encabezado (.h)
extern int Heuristic(int x1, int y1, int x2, int y2);
extern bool Compare(const vector<int> a, const vector<int> b);
extern void CellSort(vector<vector<int>> *v);
extern void AddToOpen(int x, int y, int g, int h, vector<vector<int>> &openlist, vector<vector<State>> &grid);
extern bool CheckValidCell(int x, int y, vector<vector<State>> &grid);
extern void ExpandNeighbors(vector<int> curNode, int goal[2], vector<vector<int>>& openlist, vector<vector<State>>& grid);
extern vector<vector<State>> Search(vector<vector<State>> grid, int init[2], int goal[2]);


// --- Implementación de Pruebas ---

void TestHeuristic() {
    cout << "--------------------------------\n";
    cout << "Test Heuristic:\n";
    if (Heuristic(1, 2, 5, 9) != 11) {
        cout << "FAILED: Heuristic(1, 2, 5, 9) returned " << Heuristic(1, 2, 5, 9) << ", expected 11\n";
    } else {
        cout << "PASSED: Heuristic calculation is correct.\n";
    }
}

void TestCompare() {
    cout << "--------------------------------\n";
    cout << "Test Compare and CellSort:\n";
    vector<int> a{0, 0, 1, 2}; // F = 3
    vector<int> b{0, 0, 2, 1}; // F = 3
    vector<int> c{0, 0, 2, 2}; // F = 4
    vector<int> d{0, 0, 1, 1}; // F = 2

    // Prueba Compare: F1 > F2
    if (!Compare(c, b)) {
        cout << "FAILED: Compare F=4 vs F=3 returned false.\n";
    }
    // Prueba Compare: F1 no es > F2 (debe ser false para F=3 vs F=3)
    if (Compare(a, b)) {
        cout << "FAILED: Compare F=3 vs F=3 returned true.\n";
    }
    cout << "PASSED: Compare appears correct.\n";
    
    // Prueba CellSort
    vector<vector<int>> v{a, c, b, d};
    CellSort(&v);
    
    // Orden esperado: c(4), a(3), b(3), d(2). El orden relativo de 'a' y 'b' no importa para la prueba.
    if (v[0][2] + v[0][3] != 4 || v.back()[2] + v.back()[3] != 2) {
        cout << "FAILED: CellSort. Vector not sorted correctly.\n";
        cout << "Expected F values: 4, 3, 3, 2. Got: "
             << v[0][2] + v[0][3] << ", " 
             << v[1][2] + v[1][3] << ", " 
             << v[2][2] + v[2][3] << ", " 
             << v[3][2] + v[3][3] << "\n";
    } else {
        cout << "PASSED: CellSort appears correct.\n";
    }
}

void TestAddToOpen() {
    cout << "--------------------------------\n";
    cout << "Test AddToOpen:\n";
    vector<vector<int>> openlist {};
    vector<vector<State>> grid{{State::kEmpty}};
    int x = 0;
    int y = 0;
    int g = 1;
    int h = 2;
    
    AddToOpen(x, y, g, h, openlist, grid);
    
    if (openlist.size() != 1 || grid[0][0] != State::kClosed) {
        cout << "FAILED: AddToOpen did not add node or mark cell as kClosed.\n";
    } else if (openlist[0][0] != 0 || openlist[0][1] != 0 || openlist[0][2] != 1 || openlist[0][3] != 2) {
        cout << "FAILED: AddToOpen added incorrect values.\n";
    } else {
        cout << "PASSED: AddToOpen correctly added node and marked cell.\n";
    }
}

void TestCheckValidCell() {
    cout << "--------------------------------\n";
    cout << "Test CheckValidCell:\n";
    vector<vector<State>> grid {
        {State::kEmpty, State::kObstacle},
        {State::kClosed, State::kEmpty}
    };
    
    // 1. Caso de éxito (kEmpty)
    if (!CheckValidCell(0, 0, grid)) {
        cout << "FAILED: CheckValidCell(0, 0) - Should be true (kEmpty).\n";
    } 
    // 2. Obstáculo
    else if (CheckValidCell(0, 1, grid)) {
        cout << "FAILED: CheckValidCell(0, 1) - Should be false (kObstacle).\n";
    }
    // 3. Ya cerrado (kClosed)
    else if (CheckValidCell(1, 0, grid)) {
        cout << "FAILED: CheckValidCell(1, 0) - Should be false (kClosed).\n";
    }
    // 4. Fuera de límites (x)
    else if (CheckValidCell(2, 0, grid)) {
        cout << "FAILED: CheckValidCell(2, 0) - Should be false (Out of bounds X).\n";
    }
    // 5. Fuera de límites (y)
    else if (CheckValidCell(0, 2, grid)) {
        cout << "FAILED: CheckValidCell(0, 2) - Should be false (Out of bounds Y).\n";
    }
    // 6. Caso de éxito (kEmpty)
    else if (!CheckValidCell(1, 1, grid)) {
        cout << "FAILED: CheckValidCell(1, 1) - Should be true (kEmpty).\n";
    }
    else {
        cout << "PASSED: CheckValidCell passed all test cases.\n";
    }
}

void TestExpandNeighbors() {
    cout << "--------------------------------\n";
    cout << "Test ExpandNeighbors:\n";
    // Crear un grid 3x3 simple
    vector<vector<State>> grid {
        {State::kEmpty, State::kEmpty, State::kEmpty},
        {State::kEmpty, State::kObstacle, State::kEmpty},
        {State::kEmpty, State::kEmpty, State::kEmpty}
    };
    vector<vector<int>> openlist {};
    int goal[2] = {2, 2};
    vector<int> start_node{0, 0, 0, 4}; // g=0, h=4
    
    // Antes de llamar a ExpandNeighbors, marcar el nodo inicial como Closed para simular el proceso de Search
    grid[0][0] = State::kClosed; 

    ExpandNeighbors(start_node, goal, openlist, grid);
    
    // Se espera que solo (1, 0) y (0, 1) sean válidos. (1, 0) -> g=1, h=3. (0, 1) -> g=1, h=3.
    // openlist.size() debe ser 2.
    if (openlist.size() != 2) {
        cout << "FAILED: ExpandNeighbors. Expected 2 neighbors, got " << openlist.size() << ".\n";
    } 
    // Verificar si los vecinos están marcados como Closed en el grid
    else if (grid[1][0] != State::kClosed || grid[0][1] != State::kClosed) {
        cout << "FAILED: ExpandNeighbors. Neighbors not marked as kClosed.\n";
    }
    // Verificar los valores (g y h) del primer vecino (0, 1)
    else if (openlist[0][0] != 0 || openlist[0][1] != 1 || openlist[0][2] != 1 || openlist[0][3] != 3) {
        cout << "FAILED: ExpandNeighbors. First neighbor values incorrect.\n";
        cout << "Expected {0, 1, 1, 3}. Got {" 
             << openlist[0][0] << ", " << openlist[0][1] << ", " 
             << openlist[0][2] << ", " << openlist[0][3] << "}\n";
    } 
    // Verificar los valores (g y h) del segundo vecino (1, 0)
    else if (openlist[1][0] != 1 || openlist[1][1] != 0 || openlist[1][2] != 1 || openlist[1][3] != 3) {
        cout << "FAILED: ExpandNeighbors. Second neighbor values incorrect.\n";
        cout << "Expected {1, 0, 1, 3}. Got {" 
             << openlist[1][0] << ", " << openlist[1][1] << ", " 
             << openlist[1][2] << ", " << openlist[1][3] << "}\n";
    }
    // Verificar que el obstáculo no fue agregado
    else if (CheckValidCell(1, 1, grid)) {
         cout << "FAILED: ExpandNeighbors. Obstacle was not handled correctly.\n";
    }
    else {
        cout << "PASSED: ExpandNeighbors successfully added valid neighbors with correct g/h values.\n";
    }
}

void TestSearch() {
    cout << "--------------------------------\n";
    cout << "Test Search (A*):\n";
    int init[2]{0, 0};
    int goal[2]{0, 4};
    // Tablero simple sin obstáculos para una ruta directa
    vector<vector<State>> board {
        {State::kEmpty, State::kEmpty, State::kEmpty, State::kEmpty, State::kEmpty},
        {State::kEmpty, State::kEmpty, State::kEmpty, State::kEmpty, State::kEmpty}
    };
    
    auto solution = Search(board, init, goal);
    
    // Verificar que el inicio y el objetivo son parte del camino
    if (solution.size() == 0) {
        cout << "FAILED: Search did not find a path or returned an empty grid.\n";
        return;
    }
    if (solution[init[0]][init[1]] != State::kPath || solution[goal[0]][goal[1]] != State::kPath) {
        cout << "FAILED: Search. Start or Goal not marked as kPath.\n";
    } else {
        cout << "PASSED: Search found a path and marked start/goal correctly (basic test).\n";
    }
    
    // Nota: Una prueba completa de A* requeriría verificar la ruta completa y la correcta gestión de obstáculos,
    // pero esta prueba simple verifica la funcionalidad básica y la salida.
}

void TestAll() {
    TestHeuristic();
    TestCompare();
    TestAddToOpen();
    TestCheckValidCell();
    TestExpandNeighbors();
    TestSearch();
    cout << "--------------------------------\n";
    cout << "All tests complete.\n";
}