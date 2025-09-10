#include <iostream>

bool isValid(int day, int month, int year, const int ordYear[], const int leapYear[]);
int dayOfWeek(int day, int month, int year);
int countLine(const char* input);
int countRows(int month, int year, bool isLeapYear, int& ptr, const int leapYear[], const int ordYear[]);
void weeksCalendar(int firstDay, int month, int year, bool space, const int ordYear[], const int leapYear[]);
void monthCalendar(int month, int year, const int ordYear[], const int leapYear[], const char nameMonth[][10], const char weekDays[]);
void yearCalendar(int year, const int ordYear[], const int leapYear[], const char nameMonth[][10], const char weekDays[]);

int main(int argc, char** argv) {
    const int ordYear[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const int leapYear[12] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const char nameMonth[12][10] = {"January", "February", "March", "April",
                                    "May", "June", "July", "August",
                                    "September", "October", "November", "December"};
    const char header[] = "Su Mo Tu We Th Fr Sa";

    if (argc == 3) {
        int month = std::stoi(argv[1]);
        int year = std::stoi(argv[2]);
        monthCalendar(month, year, ordYear, leapYear, nameMonth, header);
    } else if (argc == 2) {
        int year = std::stoi(argv[1]);
        yearCalendar(year, ordYear, leapYear, nameMonth, header);
    } else {
        std::cout << "Unknown\n";
    }
    return 0;
}

bool isValid(int day, int month, int year, const int ordYear[], const int leapYear[]) {
    if (day < 1 || month < 1 || month > 12 || year < 1) {
        return false;
    }

    bool isLeapYear = ((year % 100 != 0) && (year % 4 == 0)) || (year % 400 == 0);
    const int* yearDay = isLeapYear ? leapYear : ordYear;
    return day <= yearDay[month - 1];
}

int dayOfWeek(int day, int month, int year) {
    int a = (14 - month) / 12;
    int m = month + 12 * a - 2;
    int y = year - a;
    return (day + y + (y / 4) - (y / 100) + (y / 400) + (31 * m) / 12) % 7;
}

int countLine(const char* input) {
    int idx = 0;
    while (input[idx] != '\0') {
        idx += 1;
    }
    return idx;
}

int countRows(int month, int year, bool isLeapYear, int& ptr, const int leapYear[], const int ordYear[]) {
    ptr = 2 * 1 + (6 - dayOfWeek(1, month + 1, year));
    int idx = ptr;
    int result = 1;
    int max_day = isLeapYear ? leapYear[month] : ordYear[month];
    while (idx <= max_day) {
        idx += 7;
        result += 1;
    }
    return result;
}

void weeksCalendar(int firstDay, int month, int year, bool space, const int ordYear[], const int leapYear[]) {
    char matrix[7][3] = {"  ", "  ", "  ", "  ", "  ", "  ", "  "};
    int dow = dayOfWeek(firstDay, month, year);
    int maxCountDay = ((year % 100 != 0) && (year % 4 == 0)) || (year % 400 == 0) ? leapYear[month - 1] : ordYear[month - 1];
    int maxWeekDay = -1;

    for (int i = dow; (i < 7) && (firstDay <= maxCountDay); ++i) {
        char secDigit = static_cast<char>('0' + (firstDay) % 10);
        char firstDigit = (firstDay / 10 % 10) == 0 ? ' ' : static_cast<char>('0' + (firstDay / 10 % 10));
        matrix[i][0] = firstDigit;
        matrix[i][1] = secDigit;
        ++firstDay;
        maxWeekDay = i;
    }

    if (space) {
        maxWeekDay = 6;
    }

    if (maxWeekDay > -1) {
        for (int i = 0; i <= maxWeekDay; ++i) {
            std::cout << matrix[i];
            if (i != maxWeekDay) {
                std::cout << " ";
            }
        }
    }
}

void monthCalendar(int month, int year, const int ordYear[], const int leapYear[], const char nameMonth[][10], const char weekDays[]) {
    int firstDay = 1;
    int firstDayPlus = firstDay + (6 - dayOfWeek(firstDay, month, year));
    int maxCountDay = ((year % 100 != 0) && (year % 4 == 0)) || (year % 400 == 0) ? leapYear[month - 1] : ordYear[month - 1];

    std::cout << year << std::endl;
    std::cout << nameMonth[month - 1] << std::endl;
    std::cout << weekDays << std::endl;
    weeksCalendar(1, month, year, false, ordYear, leapYear);
    std::cout << std::endl;

    int nextWeek = firstDay + firstDayPlus;
    while (nextWeek <= maxCountDay) {
        weeksCalendar(nextWeek, month, year, false, ordYear, leapYear);
        if (nextWeek + 7 <= maxCountDay) {
            std::cout << std::endl;
        }
        nextWeek += 7;
    }
    std::cout << "\n";
}

void yearCalendar(int year, const int ordYear[], const int leapYear[], const char nameMonth[][10], const char weekDays[]) {
    std::cout << year << std::endl;
    for (int i = 0; i < 4; ++i) {
        int idx1 = i * 3;
        int idx2 = i * 3 + 1;
        int idx3 = i * 3 + 2;

        int l1 = countLine(nameMonth[idx1]);
        int l2 = countLine(nameMonth[idx2]);

        std::cout << nameMonth[idx1];
        for (int j = 0; j < 22 - l1; ++j) {
            std::cout << " ";
        }
        std::cout << nameMonth[idx2];
        for (int k = 0; k < 22 - l2; ++k) {
            std::cout << " ";
        }
        std::cout << nameMonth[idx3] << std::endl;

        std::cout << weekDays << "  " << weekDays << "  " << weekDays << std::endl;
        weeksCalendar(1, idx1 + 1, year, true, ordYear, leapYear);
        std::cout << "  ";
        weeksCalendar(1, idx2 + 1, year, true, ordYear, leapYear);
        std::cout << "  ";
        weeksCalendar(1, idx3 + 1, year, false, ordYear, leapYear);
        std::cout << std::endl;

        int nextWeek1 = 0;
        int nextWeek2 = 2 * 1 + (6 - dayOfWeek(1, idx2 + 1, year));
        int nextWeek3 = 2 * 1 + (6 - dayOfWeek(1, idx3 + 1, year));

        int countRows1 = countRows(idx1, year, ((year % 100 != 0) && (year % 4 == 0)) || (year % 400 == 0), nextWeek1, leapYear, ordYear);
        int countRows2 = countRows(idx2, year, ((year % 100 != 0) && (year % 4 == 0)) || (year % 400 == 0), nextWeek2, leapYear, ordYear);
        int countRows3 = countRows(idx3, year, ((year % 100 != 0) && (year % 4 == 0)) || (year % 400 == 0), nextWeek3, leapYear, ordYear);

        int stopper = ((countRows1 > countRows2 ? countRows1 : countRows2) > countRows3)
                ? (countRows1 > countRows2 ? countRows1 : countRows2)
                : countRows3;

        for (int t = 0; t < stopper - 1; ++t) {
            if (t < stopper - 2) {
                weeksCalendar(nextWeek1, idx1 + 1, year, true, ordYear, leapYear);
                std::cout << "  ";
                weeksCalendar(nextWeek2, idx2 + 1, year, true, ordYear, leapYear);
                std::cout << "  ";
                weeksCalendar(nextWeek3, idx3 + 1, year, false, ordYear, leapYear);
                std::cout << std::endl;
                nextWeek1 += 7;
                nextWeek2 += 7;
                nextWeek3 += 7;
            } else {
                bool isSpace1 = countRows1 <= countRows2 || countRows1 <= countRows3;
                bool isSpace2 = (countRows2 <= countRows3) && isSpace1;

                weeksCalendar(nextWeek1, idx1 + 1, year, isSpace1, ordYear, leapYear);
                if (isSpace1) {
                    std::cout << "  ";
                }
                weeksCalendar(nextWeek2, idx2 + 1, year, isSpace2, ordYear, leapYear);
                if (isSpace2) {
                    std::cout << "  ";
                }
                weeksCalendar(nextWeek3, idx3 + 1, year, false, ordYear, leapYear);
                std::cout << std::endl;
            }
        }
        if (i < 3) {
            std::cout << std::endl;
        }
    }
}
