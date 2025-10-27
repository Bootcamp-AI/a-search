#include <iostream>
#include <vector>
#include <cmath>

using std::cout;
using std::vector;
using std::abs;

// NOTE: This test file relies on the existence of Heuristic and Compare functions
// being defined in the main compilation unit (main.cpp) before this file is included.

// Forward declarations of functions defined in main.cpp
bool Compare(const vector<int> node1, const vector<int> node2);
int Heuristic(int x1, int y1, int x2, int y2);


/**
 * @brief Executes unit tests on the Compare function.
 * * Verifies that the Compare function correctly sorts nodes based on their f-value (g + h).
 */
void TestCompare() {
    cout << "\n------------------------------------------\n";
    cout << "Ejecutando Prueba de Comparación (Compare)...\n";

    // Node format: {x, y, g, h}
    vector<int> node_a{0, 0, 5, 5}; // f = 10
    vector<int> node_b{0, 0, 3, 6}; // f = 9
    vector<int> node_c{0, 0, 7, 3}; // f = 10

    // Test 1: A (f=10) > B (f=9) -> True
    if (Compare(node_a, node_b) == true) {
        cout << "Prueba 1 Aprobada (A > B: 10 > 9)\n";
    } else {
        cout << "Prueba 1 Fallida (A > B: Esperado True, Obtenido False)\n";
    }

    // Test 2: B (f=9) > A (f=10) -> False
    if (Compare(node_b, node_a) == false) {
        cout << "Prueba 2 Aprobada (B > A: 9 > 10)\n";
    } else {
        cout << "Prueba 2 Fallida (B > A: Esperado False, Obtenido True)\n";
    }

    // Test 3: A (f=10) > C (f=10) -> False (since it must be strictly greater)
    if (Compare(node_a, node_c) == false) {
        cout << "Prueba 3 Aprobada (A > C: 10 > 10)\n";
    } else {
        cout << "Prueba 3 Fallida (A > C: Esperado False, Obtenido True)\n";
    }
    
    cout << "Prueba de Comparación Completada.\n";
    cout << "------------------------------------------\n";
}


/**
 * @brief Executes unit tests on the Heuristic function (Manhattan Distance).
 * * Verifies that the calculation of the Manhattan distance is correct for various
 * pairs of coordinates (x1, y1) and (x2, y2).
 */
void TestHeuristic() {
    cout << "\n------------------------------------------\n";
    cout << "Ejecutando Prueba Heurística (Manhattan Distance)...\n";

    // Case 1: Simple movement on both axes.
    int h1 = Heuristic(1, 2, 3, 4);
    int expected1 = 4; // |3-1| + |4-2| = 4
    if (h1 == expected1) {
        cout << "Prueba 1 Aprobada (Heuristic(1, 2, 3, 4) == 4)\n";
    } else {
        cout << "Prueba 1 Fallida (Esperado: " << expected1 << ", Obtenido: " << h1 << ")\n";
    }

    // Case 2: Greater distance from the origin.
    int h2 = Heuristic(0, 0, 5, 5);
    int expected2 = 10; // |5-0| + |5-0| = 10
    if (h2 == expected2) {
        cout << "Prueba 2 Aprobada (Heuristic(0, 0, 5, 5) == 10)\n";
    } else {
        cout << "Prueba 2 Fallida (Esperado: " << expected2 << ", Obtenido: " << h2 << ")\n";
    }

    // Case 3: Equal coordinates (zero distance).
    int h3 = Heuristic(3, 3, 3, 3);
    int expected3 = 0; // |3-3| + |3-3| = 0
    if (h3 == expected3) {
        cout << "Prueba 3 Aprobada (Heuristic(3, 3, 3, 3) == 0)\n";
    } else {
        cout << "Prueba 3 Fallida (Esperado: " << expected3 << ", Obtenido: " << h3 << ")\n";
    }

    // Case 4: Inverted coordinates to test absolute value.
    int h4 = Heuristic(5, 1, 2, 6);
    int expected4 = 8; // |2-5| + |6-1| = 8
    if (h4 == expected4) {
        cout << "Prueba 4 Aprobada (Heuristic(5, 1, 2, 6) == 8)\n";
    } else {
        cout << "Prueba 4 Fallida (Esperado: " << expected4 << ", Obtenido: " << h4 << ")\n";
    }

    cout << "Prueba Heurística Completada.\n";
    cout << "------------------------------------------\n";
}
