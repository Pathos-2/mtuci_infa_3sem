#include "solver.hpp"
#include <iostream>
#include <cmath>
#include <limits>
#include <optional>
#include <iomanip>
#include <type_traits>
namespace {
    const int MAX_ITERATIONS = 100000;
    const double INITIAL_GUESS = 0.5;
    const double DERIVATIVE_EPS = 1e-15;
    const double ZERO_DOUBLE = 0.0;
    const double ONE_DOUBLE = 1.0;
    const double TWO_DOUBLE = 2.0;
    const int OUTPUT_PRECISION = 8;

    struct SolverResult {
        double root;
        int iterations;
    };

    [[nodiscard]] double f(const double x, const double k) {
        return x - k * std::cos(x);
    }

    [[nodiscard]] double df(const double x, const double k) {
        return ONE_DOUBLE + k * std::sin(x);
    }

    [[nodiscard]] double phi(const double x, const double k) {
        return k * std::cos(x);
    }

    [[nodiscard]] bool haveOppositeSigns(const double val1, const double val2) {
        return (val1 < ZERO_DOUBLE && val2 > ZERO_DOUBLE) ||
            (val1 > ZERO_DOUBLE && val2 < ZERO_DOUBLE);
    }

    [[nodiscard]] std::optional<SolverResult> solveIterative(const double k, const double eps) {
        double x = INITIAL_GUESS;
        for (int i = 1; i <= MAX_ITERATIONS; ++i) {
            const double nextX = phi(x, k);
            if (std::abs(nextX - x) < eps) {
                return SolverResult{ nextX, i };
            }
            x = nextX;
        }
        return std::nullopt;
    }

    [[nodiscard]] std::optional<SolverResult> solveBisection(
        const double k,
        double left,
        double right,
        const double eps) {
        if (left > right) {
            const double temp = left;
            left = right;
            right = temp;
        }

        double fLeft = f(left, k);
        const double fRight = f(right, k);

        if (std::abs(fLeft) < eps) {
            return SolverResult{ left, 0 };
        }
        if (std::abs(fRight) < eps) {
            return SolverResult{ right, 0 };
        }
        if (!haveOppositeSigns(fLeft, fRight)) {
            return std::nullopt;
        }

        for (int i = 1; i <= MAX_ITERATIONS; ++i) {
            const double mid = (left + right) / TWO_DOUBLE;
            const double fMid = f(mid, k);

            if (std::abs(fMid) < eps || (right - left) / TWO_DOUBLE < eps) {
                return SolverResult{ mid, i };
            }

            if (haveOppositeSigns(fLeft, fMid)) {
                right = mid;
            }
            else {
                left = mid;
                fLeft = fMid;
            }
        }
        return std::nullopt;
    }
    [[nodiscard]] std::optional<SolverResult> solveNewton(const double k, const double eps) {
        double x = INITIAL_GUESS;
        for (int i = 1; i <= MAX_ITERATIONS; ++i) {
            const double fVal = f(x, k);
            const double dfVal = df(x, k);
            if (std::abs(dfVal) < DERIVATIVE_EPS) {
                return std::nullopt;
            }
            const double nextX = x - fVal / dfVal;
            if (std::abs(nextX - x) < eps) {
                return SolverResult{ nextX, i };
            }
            x = nextX;
        }
        return std::nullopt;
    }
    [[nodiscard]] double readDouble() {
        double val = 0.0;
        while (true) {
            if (std::cin >> val) {
                return val;
            }
            std::cout << "Ошибка ввода. Пожалуйста, введите число: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    [[nodiscard]] double readPositiveDouble() {
        while (true) {
            const double val = readDouble();
            if (val > ZERO_DOUBLE) {
                return val;
            }
            std::cout << "Значение должно быть строго больше 0. Повторите ввод: ";
        }
    }
    void printResult(const std::optional<SolverResult>& result) {
        if (result.has_value()) {
            std::cout << std::fixed << std::setprecision(OUTPUT_PRECISION)
                << "Корень: " << result->root << "\n"
                << "Итераций (N): " << result->iterations << "\n";
        }
        else {
            std::cout << "Не удалось найти корень (превышено N_max, неверный отрезок или расходимость).\n";
        }
    }
}
namespace RootSolver {
    MenuOption getMenuChoice() {
        std::cout << "\n--- МЕНЮ ---\n"
            << "1. Метод простой итерации\n"
            << "2. Метод половинного деления\n"
            << "3. Метод Ньютона\n"
            << "0. Выход\n"
            << "Выберите пункт: ";
        std::underlying_type_t<MenuOption> rawChoice = 0;
        if (!(std::cin >> rawChoice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка ввода пункта меню.\n";
            return MenuOption::INVALID;
        }
        const MenuOption option = static_cast<MenuOption>(rawChoice);
        if (option != MenuOption::ITERATIVE &&
            option != MenuOption::BISECTION &&
            option != MenuOption::NEWTON &&
            option != MenuOption::EXIT) {
            std::cout << "Неверный пункт меню.\n";
            return MenuOption::INVALID;
        }
        return option;
    }
    void runIterativeMethod() {
        std::cout << "Введите коэффициент k (для x - k*cos(x) = 0): ";
        const double k = readDouble();
        std::cout << "Введите точность (например, 1e-6): ";
        const double eps = readPositiveDouble();

        const std::optional<SolverResult> result = solveIterative(k, eps);
        std::cout << "Метод: Простая итерация\n";
        printResult(result);
    }

    void runBisectionMethod() {
        std::cout << "Введите коэффициент k (для x - k*cos(x) = 0): ";
        const double k = readDouble();
        std::cout << "Введите точность (например, 1e-6): ";
        const double eps = readPositiveDouble();
        std::cout << "Введите левую границу отрезка a: ";
        const double a = readDouble();
        std::cout << "Введите правую границу отрезка b: ";
        const double b = readDouble();

        const std::optional<SolverResult> result = solveBisection(k, a, b, eps);
        std::cout << "Метод: Половинное деление\n";
        printResult(result);
    }

    void runNewtonMethod() {
        std::cout << "Введите коэффициент k (для x - k*cos(x) = 0): ";
        const double k = readDouble();
        std::cout << "Введите точность (например, 1e-6): ";
        const double eps = readPositiveDouble();

        const std::optional<SolverResult> result = solveNewton(k, eps);
        std::cout << "Метод: Ньютон\n";
        printResult(result);
    }

    bool processMenu() {
        const MenuOption choice = getMenuChoice();
        switch (choice) {
        case MenuOption::ITERATIVE:
            runIterativeMethod();
            return true;
        case MenuOption::BISECTION:
            runBisectionMethod();
            return true;
        case MenuOption::NEWTON:
            runNewtonMethod();
            return true;
        case MenuOption::EXIT:
            std::cout << "Выход из программы.\n";
            return false;
        case MenuOption::INVALID:
            return true;
        }
        return false;
    }
    void runApplication() {
        while (processMenu()) {
        }
    }
}
