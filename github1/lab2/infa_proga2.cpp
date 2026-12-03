#include <iostream>
#include <cmath>
#include <iomanip>
#include <limits>

namespace {
    const int TASK_ONE = 1;
    const int TASK_TWO = 2;
    const int TASK_THREE = 3;
    const int TASK_FOUR = 4;

    // 1
    const int DIVISOR_FIVE = 5;
    const int MIN_NATURAL = 1;
    const int ZERO_INT = 0;

    // 2
    const double ZERO_DOUBLE = 0.0;
    const double INIT_PRODUCT = 1.0;
    const int EVEN_START = 2;
    const int EVEN_END = 8;
    const int EVEN_STEP = 2;
    const int TRIPLE_START = 3;
    const int TRIPLE_END = 9;
    const int TRIPLE_STEP = 3;
    const int SUBTRACT_TWO = 2;

    // 3
    const double X_START = 0.0;
    const double X_END = 1.0001;
    const double X_STEP = 0.2;
    const double EPSILON = 1e-6;
    const double TWO_DOUBLE = 2.0;
    const double ONE_DOUBLE = 1.0;
    const int COL_WIDTH_X = 10;
    const int COL_WIDTH_VAL = 16;
    const int COL_WIDTH_N = 10;
    const int PREC_X = 2;
    const int PREC_VAL = 6;

    // 4
    const int SECOND_TERM_INDEX = 2;
    const int INDEX_OFFSET = 1;
    const int CHECKPOINT_1 = 3;
    const int CHECKPOINT_2 = 5;
    const int CHECKPOINT_3 = 10;

    void clearInputStream() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    void showMenu() {
        std::cout << "================ Меню лабораторной работы ================\n"
            << "1. Задание 1: Сумма чисел от 1 до n (делятся на 5, но не на m)\n"
            << "2. Задание 2: Расчет разветвляющегося произведения S(a)\n"
            << "3. Задание 3: Таблица значений функции sin(x) и ряда Тейлора\n"
            << "4. Задание 4: Вычисление y по формуле косинуса с промежуточными суммами\n"
            << "==========================================================\n";
    }

    void task1() {
        std::cout << "\n--- Задание 1 ---\n";
        int n = 0;
        int m = 0;
        std::cout << "Введите натуральное число n: ";
        if (!(std::cin >> n)) {
            std::cout << "Ошибка ввода числа n!\n";
            clearInputStream();
            return;
        }
        std::cout << "Введите число m (m < n): ";
        if (!(std::cin >> m)) {
            std::cout << "Ошибка ввода числа m!\n";
            clearInputStream();
            return;
        }
        if (m >= n || n <= ZERO_INT || m <= ZERO_INT) {
            std::cout << "Ошибка: некорректные исходные данные (должно быть m < n и n, m > 0)!\n";
            return;
        }
        long long sum = 0;
        for (int i = MIN_NATURAL; i <= n; ++i) {
            if (i % DIVISOR_FIVE == ZERO_INT && i % m != ZERO_INT) {
                sum += i;
            }
        }
        std::cout << "Сумма чисел на отрезке от 1 до " << n
            << ", делящихся на 5 и не делящихся на " << m << " равна: " << sum << "\n";
    }

    void task2() {
        std::cout << "\n--- Задание 2 ---\n";
        double a = 0.0;
        std::cout << "Введите вещественное число a: ";
        if (!(std::cin >> a)) {
            std::cout << "Ошибка ввода числа a!\n";
            clearInputStream();
            return;
        }
        double product = INIT_PRODUCT;
        if (a >= ZERO_DOUBLE) {
            for (int i = EVEN_START; i <= EVEN_END; i += EVEN_STEP) {
                product *= (static_cast<double>(i * i) - a);
            }
            std::cout << "Вычислено по первой формуле (a >= 0)\n";
        }
        else {
            for (int i = TRIPLE_START; i <= TRIPLE_END; i += TRIPLE_STEP) {
                product *= static_cast<double>(i - SUBTRACT_TWO);
            }
            std::cout << "Вычислено по второй формуле (a < 0)\n";
        }
        std::cout << "Результат S = " << std::fixed << std::setprecision(PREC_VAL) << product << "\n";
    }

    void task3() {
        std::cout << "\n--- Задание 3 ---\n";
        std::cout << std::setw(COL_WIDTH_X) << "x"
            << std::setw(COL_WIDTH_VAL) << "Y(x) [sin(x)]"
            << std::setw(COL_WIDTH_VAL) << "S(x) [Taylor]"
            << std::setw(COL_WIDTH_N) << "N" << "\n";
        for (double x = X_START; x <= X_END; x += X_STEP) {
            const double exactY = std::sin(x);
            double sumS = x;
            double term = x;
            int n = 0;
            while (std::abs(term) >= EPSILON) {
                ++n;
                const double k = -x * x / (TWO_DOUBLE * n * (TWO_DOUBLE * n + ONE_DOUBLE));
                term *= k;
                sumS += term;
            }
            std::cout << std::fixed << std::setprecision(PREC_X) << std::setw(COL_WIDTH_X) << x
                << std::setprecision(PREC_VAL) << std::setw(COL_WIDTH_VAL) << exactY
                << std::setw(COL_WIDTH_VAL) << sumS
                << std::setw(COL_WIDTH_N) << n << "\n";
        }
    }

    void task4() {
        std::cout << "\n--- Задание 4 ---\n";
        double x = 0.0;
        std::cout << "Введите вещественное значение x: ";
        if (!(std::cin >> x)) {
            std::cout << "Ошибка ввода значения x!\n";
            clearInputStream();
            return;
        }
        char repeatN = 'n';
        do {
            int termsCount = 0;
            std::cout << "Введите количество слагаемых (натуральное число >= 1): ";
            if (!(std::cin >> termsCount)) {
                std::cout << "Ошибка ввода количества слагаемых!\n";
                clearInputStream();
            }
            else if (termsCount <= ZERO_INT) {
                std::cout << "Ошибка: количество слагаемых должно быть натуральным числом!\n";
            }
            else {
                double y = ONE_DOUBLE;
                double term = ONE_DOUBLE;
                std::cout << "\nРасчет частичных сумм:\n";
                for (int count = SECOND_TERM_INDEX; count <= termsCount; ++count) {
                    const int i = count - INDEX_OFFSET;
                    const double k = -x * x / ((TWO_DOUBLE * i - ONE_DOUBLE) * (TWO_DOUBLE * i));
                    term *= k;
                    y += term;
                    if (count == CHECKPOINT_1 || count == CHECKPOINT_2 || count == CHECKPOINT_3) {
                        std::cout << "Частичная сумма для " << count << " слагаемых: "
                            << std::fixed << std::setprecision(PREC_VAL) << y << "\n";
                    }
                }
                std::cout << "Итоговое значение y при " << termsCount << " слагаемых равно: "
                    << std::fixed << std::setprecision(PREC_VAL) << y << "\n";
            }
            std::cout << "Вычислить y для другого количества слагаемых при том же x? (y/n): ";
            std::cin >> repeatN;
            clearInputStream();
        } while (repeatN == 'y' || repeatN == 'Y');
    }
}

int main() {
    std::setlocale(LC_ALL, "Russian");
    char choiceRepeat = 'n';
    do {
        showMenu();
        int taskChoice = 0;
        std::cout << "Выберите номер задания (1-4): ";
        if (!(std::cin >> taskChoice)) {
            std::cout << "Ошибка ввода! Введите число от 1 до 4.\n";
            clearInputStream();
            choiceRepeat = 'y';
            continue;
        }
        switch (taskChoice) {
        case TASK_ONE:
            task1();
            break;
        case TASK_TWO:
            task2();
            break;
        case TASK_THREE:
            task3();
            break;
        case TASK_FOUR:
            task4();
            break;
        default:
            std::cout << "Неверный номер задания! Пожалуйста, выберите от 1 до 4.\n";
            break;
        }
        std::cout << "\nПродолжить работу? (y/n): ";
        std::cin >> choiceRepeat;
        clearInputStream();
        std::cout << std::endl;
    } while (choiceRepeat == 'y' || choiceRepeat == 'Y');
    std::cout << "Программа успешно завершена." << std::endl;
    return 0;
}
