#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <string>
#include <sstream>

using Clock = std::chrono::high_resolution_clock;
using Ms = std::chrono::duration<double, std::milli>;

// volatile-приёмник, чтобы компилятор не выкинул операции как «бесполезные»
volatile long long g_sink = 0;

// ---------- O(1): доступ к элементу массива ----------
double measure_constant(int n) {
    std::vector<int> v(n, 42);
    int reps = 1000000;
    auto start = Clock::now();
    for (int r = 0; r < reps; ++r) {
        g_sink += v[n / 2];
    }
    auto end = Clock::now();
    return Ms(end - start).count() / reps;
}

// ---------- O(log n): бинарный поиск ----------
double measure_log(int n) {
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = i;
    int reps = 100000;
    auto start = Clock::now();
    for (int r = 0; r < reps; ++r) {
        int target = n - 1;
        int left = 0, right = n - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (v[mid] == target) { g_sink += mid; break; }
            if (v[mid] < target) left = mid + 1;
            else right = mid - 1;
        }
    }
    auto end = Clock::now();
    return Ms(end - start).count() / reps;
}

// ---------- O(n): линейный поиск ----------
double measure_linear(int n) {
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = i;
    int reps = 1000;
    auto start = Clock::now();
    for (int r = 0; r < reps; ++r) {
        int target = n - 1;
        for (int i = 0; i < n; ++i) {
            if (v[i] == target) { g_sink += i; break; }
        }
    }
    auto end = Clock::now();
    return Ms(end - start).count() / reps;
}

// ---------- O(n log n): имитация n * log2(n) операций ----------
double measure_nlogn(int n) {
    int reps = 100;
    auto start = Clock::now();
    for (int r = 0; r < reps; ++r) {
        for (int i = 0; i < n; ++i) {
            int j = 1;
            while (j < n) { j *= 2; g_sink++; }
        }
    }
    auto end = Clock::now();
    return Ms(end - start).count() / reps;
}

// ---------- O(n²): пузырьковая сортировка ----------
double measure_quadratic(int n) {
    int reps = (n <= 1000) ? 100 : (n <= 5000) ? 10 : 1;
    auto start = Clock::now();
    for (int r = 0; r < reps; ++r) {
        std::vector<int> v(n);
        for (int i = 0; i < n; ++i) v[i] = n - i;   // обратный порядок — худший случай
        for (int i = 0; i < n - 1; ++i) {
            for (int j = 0; j < n - i - 1; ++j) {
                if (v[j] > v[j + 1]) {
                    std::swap(v[j], v[j + 1]);
                    g_sink++;
                }
            }
        }
    }
    auto end = Clock::now();
    return Ms(end - start).count() / reps;
}

// ---------- форматирование времени ----------
std::string fmt_time(double ms) {
    std::ostringstream oss;
    if (ms < 0.001) {
        oss << std::fixed << std::setprecision(3) << ms * 1000 << " us";
    } else if (ms < 1) {
        oss << std::fixed << std::setprecision(3) << ms << " ms";
    } else if (ms < 1000) {
        oss << std::fixed << std::setprecision(2) << ms << " ms";
    } else {
        oss << std::fixed << std::setprecision(3) << ms / 1000 << " s";
    }
    return oss.str();
}

// ---------- визуальный столбик ----------
void print_bar(double value, double max_value, int max_width = 50) {
    if (max_value <= 0) return;
    int w = static_cast<int>(value / max_value * max_width);
    if (w < 1 && value > 0) w = 1;
    std::cout << std::string(w, '#');
}

int main() {
    std::vector<int> sizes = {100, 1000, 10000};

    std::cout << "Замеряем алгоритмы... Это займёт несколько секунд.\n\n";

    struct Row {
        std::string name;
        std::string big_o;
        std::vector<double> times;
    };

    std::vector<Row> rows = {
        {"Доступ к массиву",    "O(1)",       {}},
        {"Бинарный поиск",      "O(log n)",   {}},
        {"Линейный поиск",      "O(n)",       {}},
        {"n log n (имитация)",  "O(n log n)", {}},
        {"Сортировка пузырьком", "O(n²)",      {}},
    };

    for (int n : sizes) {
        rows[0].times.push_back(measure_constant(n));
        rows[1].times.push_back(measure_log(n));
        rows[2].times.push_back(measure_linear(n));
        rows[3].times.push_back(measure_nlogn(n));
        rows[4].times.push_back(measure_quadratic(n));
    }

    // ============ Таблица ============
    std::cout << "=================================================================\n";
    std::cout << "  Время выполнения алгоритмов разной сложности\n";
    std::cout << "=================================================================\n\n";

    std::cout << std::left << std::setw(26) << "Алгоритм" << std::setw(12) << "Сложность";
    for (int n : sizes) {
        std::cout << std::setw(14) << ("N=" + std::to_string(n));
    }
    std::cout << "\n" << std::string(80, '-') << "\n";

    for (auto& r : rows) {
        std::cout << std::left << std::setw(26) << r.name << std::setw(12) << r.big_o;
        for (double t : r.times) {
            std::cout << std::setw(14) << fmt_time(t);
        }
        std::cout << "\n";
    }

    // ============ Диаграмма ============
    std::cout << "\n=================================================================\n";
    std::cout << "  Визуальное сравнение (N = " << sizes.back() << ")\n";
    std::cout << "=================================================================\n\n";

    double max_t = 0;
    for (auto& r : rows) {
        if (r.times.back() > max_t) max_t = r.times.back();
    }

    for (auto& r : rows) {
        std::cout << std::left << std::setw(26) << r.name;
        std::cout << std::setw(14) << fmt_time(r.times.back());
        std::cout << "  ";
        print_bar(r.times.back(), max_t);
        std::cout << "\n";
    }

    // ============ Коэффициенты роста ============
    std::cout << "\n=================================================================\n";
    std::cout << "  Как растёт время при увеличении N в 10 раз\n";
    std::cout << "=================================================================\n\n";

    std::cout << std::left
              << std::setw(26) << "Алгоритм"
              << std::setw(14) << "N=100→1000"
              << std::setw(14) << "N=1000→10000"
              << "Теория\n";
    std::cout << std::string(80, '-') << "\n";

    for (auto& r : rows) {
        double r1 = (r.times[0] > 0) ? r.times[1] / r.times[0] : 0;
        double r2 = (r.times[1] > 0) ? r.times[2] / r.times[1] : 0;

        std::string theory;
        if      (r.big_o == "O(1)")       theory = "×1";
        else if (r.big_o == "O(log n)")   theory = "×1.3";
        else if (r.big_o == "O(n)")       theory = "×10";
        else if (r.big_o == "O(n log n)") theory = "×10–13";
        else if (r.big_o == "O(n²)")      theory = "×100";

        std::ostringstream s1, s2;
        s1 << "×" << std::fixed << std::setprecision(1) << r1;
        s2 << "×" << std::fixed << std::setprecision(1) << r2;

        std::cout << std::left
                  << std::setw(26) << r.name
                  << std::setw(14) << s1.str()
                  << std::setw(14) << s2.str()
                  << theory << "\n";
    }

    std::cout << "\n";
    std::cout << "Главный вывод: O(n²) замедляется в ~100 раз при каждом\n";
    std::cout << "увеличении N в 10 раз. Это и есть разница между хорошим\n";
    std::cout << "и плохим решением: на маленьких данных разница незаметна,\n";
    std::cout << "а на больших — становится катастрофической.\n";

    return 0;
}