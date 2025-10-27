#include <iostream>
#include <vector>
#include <cmath>

using std::cout;
using std::vector;
using std::abs;

/**
 * @brief Ejecuta pruebas unitarias en la función Heuristic (Distancia Manhattan).
 * * Verifica que el cálculo de la distancia Manhattan sea correcto para varios
 * pares de coordenadas (x1, y1) y (x2, y2).
 */
void TestHeuristic() {
    cout << "------------------------------------------\n";
    cout << "Ejecutando Prueba Heurística (Manhattan Distance)...\n";

    // Caso de Prueba 1: Movimiento simple en ambos ejes.
    int h1 = Heuristic(1, 2, 3, 4);
    int expected1 = 4; // |3-1| + |4-2| = 2 + 2 = 4
    if (h1 == expected1) {
        cout << "Prueba 1 Aprobada (Heuristic(1, 2, 3, 4) == 4)\n";
    } else {
        cout << "Prueba 1 Fallida (Esperado: " << expected1 << ", Obtenido: " << h1 << ")\n";
    }

    // Caso de Prueba 2: Mayor distancia desde el origen.
    int h2 = Heuristic(0, 0, 5, 5);
    int expected2 = 10; // |5-0| + |5-0| = 5 + 5 = 10
    if (h2 == expected2) {
        cout << "Prueba 2 Aprobada (Heuristic(0, 0, 5, 5) == 10)\n";
    } else {
        cout << "Prueba 2 Fallida (Esperado: " << expected2 << ", Obtenido: " << h2 << ")\n";
    }

    // Caso de Prueba 3: Coordenadas iguales (distancia cero).
    int h3 = Heuristic(3, 3, 3, 3);
    int expected3 = 0; // |3-3| + |3-3| = 0
    if (h3 == expected3) {
        cout << "Prueba 3 Aprobada (Heuristic(3, 3, 3, 3) == 0)\n";
    } else {
        cout << "Prueba 3 Fallida (Esperado: " << expected3 << ", Obtenido: " << h3 << ")\n";
    }

    // Caso de Prueba 4: Coordenadas invertidas para probar el valor absoluto.
    int h4 = Heuristic(5, 1, 2, 6);
    int expected4 = 8; // |2-5| + |6-1| = 3 + 5 = 8
    if (h4 == expected4) {
        cout << "Prueba 4 Aprobada (Heuristic(5, 1, 2, 6) == 8)\n";
    } else {
        cout << "Prueba 4 Fallida (Esperado: " << expected4 << ", Obtenido: " << h4 << ")\n";
    }

    cout << "Prueba Heurística Completada.\n";
    cout << "------------------------------------------\n";
}
