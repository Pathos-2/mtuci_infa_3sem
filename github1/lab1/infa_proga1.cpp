#include <iostream>
#include <clocale>

namespace {
    const int MIN_HOUR = 0;
    const int MAX_HOUR = 23;
    const int MIN_MINUTE = 0;
    const int MAX_MINUTE = 59;
    const int ZERO_VALUE = 0;

    const int MIDNIGHT_HOUR = 0;
    const int NOON_HOUR = 12;
    const int HALF_DAY_HOURS = 12;

    const int MORNING_START = 5;
    const int DAY_START = 12;
    const int EVENING_START = 18;

    const int TEN = 10;
    const int HUNDRED = 100;
    const int TEEN_MIN = 11;
    const int TEEN_MAX = 14;
    const int DIGIT_ONE = 1;
    const int DIGIT_TWO = 2;
    const int DIGIT_FOUR = 4;

    enum class TimeOfDay {
        NIGHT,
        MORNING,
        DAY,
        EVENING
    };

    void printHourSuffix(const int h) {
        const int lastTwo = h % HUNDRED;
        const int lastOne = h % TEN;
        if (lastTwo >= TEEN_MIN && lastTwo <= TEEN_MAX) {
            std::cout << " часов";
        }
        else if (lastOne == DIGIT_ONE) {
            std::cout << " час";
        }
        else if (lastOne >= DIGIT_TWO && lastOne <= DIGIT_FOUR) {
            std::cout << " часа";
        }
        else {
            std::cout << " часов";
        }
    }

    void printMinuteSuffix(const int m) {
        const int lastTwo = m % HUNDRED;
        const int lastOne = m % TEN;
        if (lastTwo >= TEEN_MIN && lastTwo <= TEEN_MAX) {
            std::cout << " минут";
        }
        else if (lastOne == DIGIT_ONE) {
            std::cout << " минута";
        }
        else if (lastOne >= DIGIT_TWO && lastOne <= DIGIT_FOUR) {
            std::cout << " минуты";
        }
        else {
            std::cout << " минут";
        }
    }

    void printTimeOfDay(const TimeOfDay tod) {
        switch (tod) {
        case TimeOfDay::MORNING:
            std::cout << "утра";
            break;
        case TimeOfDay::DAY:
            std::cout << "дня";
            break;
        case TimeOfDay::EVENING:
            std::cout << "вечера";
            break;
        case TimeOfDay::NIGHT:
            std::cout << "ночи";
            break;
        }
    }
}

int main() {
    std::setlocale(LC_ALL, "Russian");

    int hours = 0;
    int minutes = 0;

    if (!(std::cin >> hours >> minutes) ||
        hours < MIN_HOUR || hours > MAX_HOUR ||
        minutes < MIN_MINUTE || minutes > MAX_MINUTE) {
        std::cout << "введены недопустимые данные" << std::endl;
        return 0;
    }

    if (hours < TEN) {
        std::cout << ZERO_VALUE;
    }
    std::cout << hours << " ";
    if (minutes < TEN) {
        std::cout << ZERO_VALUE;
    }
    std::cout << minutes << " - ";

    if (hours == MIDNIGHT_HOUR && minutes == ZERO_VALUE) {
        std::cout << "полночь" << std::endl;
        return 0;
    }
    if (hours == NOON_HOUR && minutes == ZERO_VALUE) {
        std::cout << "полдень" << std::endl;
        return 0;
    }

    int displayHour = hours;
    if (hours == MIDNIGHT_HOUR) {
        displayHour = HALF_DAY_HOURS;
    }
    else if (hours > HALF_DAY_HOURS) {
        displayHour = hours - HALF_DAY_HOURS;
    }

    TimeOfDay tod = TimeOfDay::NIGHT;
    if (hours >= MORNING_START && hours < DAY_START) {
        tod = TimeOfDay::MORNING;
    }
    else if (hours >= DAY_START && hours < EVENING_START) {
        tod = TimeOfDay::DAY;
    }
    else if (hours >= EVENING_START) {
        tod = TimeOfDay::EVENING;
    }

    std::cout << displayHour;
    printHourSuffix(displayHour);

    if (minutes == ZERO_VALUE) {
        std::cout << " ровно ";
    }
    else {
        std::cout << " " << minutes;
        printMinuteSuffix(minutes);
        std::cout << " ";
    }

    printTimeOfDay(tod);
    std::cout << std::endl;

    return 0;
}
