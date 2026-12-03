#pragma once

namespace RootSolver {
    enum class MenuOption : int {
        INVALID = -1,
        EXIT = 0,
        ITERATIVE = 1,
        BISECTION = 2,
        NEWTON = 3
    };

    void runApplication();
    [[nodiscard]] bool processMenu();
    [[nodiscard]] MenuOption getMenuChoice();
    void runIterativeMethod();
    void runBisectionMethod();
    void runNewtonMethod();
}
