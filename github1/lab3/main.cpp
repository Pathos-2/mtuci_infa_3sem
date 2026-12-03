#include "solver.hpp"
#include <clocale>

int main() {
    std::setlocale(LC_ALL, "Russian");
    RootSolver::runApplication();
    return 0;
}
