#include <iostream>
#include <vector>
#include <random>
#include <omp.h>


#define N 1000
#define chunk 100

int main() {
    std::vector<int> A(N), B(N), C(N);

    // Generador de números aleatorios
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 100);

    // Llenar A y B con valores aleatorios
    for (int i = 0; i < N; i++) {
        A[i] = dist(gen);
        B[i] = dist(gen);
    }
    int pedazos = chunk;
    int i;

    // For loop paralelo
    #pragma omp parallel for \
        shared(A, B, C, pedazos) private(i) \
        schedule(static, pedazos)
        for (i = 0; i < N; i++)
            C[i] = A[i] + B[i];

    // Imprimir una parte para verificar
    std::cout << "Mostrando primeros 10 elementos:\n";
    for (int i = 0; i < 10; i++) {
        std::cout << "i=" << i
            << "  A=" << A[i]
            << "  B=" << B[i]
            << "  C=" << C[i]
            << "  (A+B=" << (A[i] + B[i]) << ")\n";
    }

    // Info adicional: cuántos threads se usaron (aprox)
    int maxThreads = omp_get_max_threads();
    std::cout << "\nOpenMP max threads disponibles: " << maxThreads << "\n";


    return 0;
}

