// Лабораторна робота № 5.4 - Варіант 18
#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm> // Для використання std::max
using namespace std;

// --- Глобальні змінні для відстеження рекурсії ---
// global_max_depth: Максимальна глибина рекурсії, досягнута під час виклику
int global_max_depth = 0;
// global_current_level: Поточний рівень вкладеності викликів
int global_current_level = 0;
// --- Кінець глобальних змінних ---

// Функція для обчислення члена ряду: a_i = cos(i) / (1 + sin^2(i))
double a(const int i) {
    return cos(1.0 * i) / (1.0 + pow(sin(1.0 * i), 2));
}

// Функція для скидання лічильників перед кожним новим рекурсивним викликом
void reset_recursion_counters() {
    global_max_depth = 0;
    global_current_level = 0;
}

// 1. Ітераційний метод (S0)
double S0(const int K, const int N)
{
    double s = 0;
    for (int i = K; i <= N; i++) {
        s += a(i);
    }
    return s;
}

// 2. Рекурсивний метод "вгору" (++): Спуск, параметр i зростає (Класична рекурсія)
double S1(const int K, const int N, const int i)
{
    // Облік глибини при вході
    global_current_level++;
    global_max_depth = max(global_max_depth, global_current_level);

    if (i > N) {
        global_current_level--; // Облік при виході
        return 0;
    }
    else {
        double result = a(i) + S1(K, N, i + 1);
        global_current_level--; // Облік при виході
        return result;
    }
}

// 3. Рекурсивний метод "вгору" (--): Спуск, параметр i спадає (Класична рекурсія)
double S2(const int K, const int N, const int i)
{
    // Облік глибини при вході
    global_current_level++;
    global_max_depth = max(global_max_depth, global_current_level);

    if (i < K) {
        global_current_level--; // Облік при виході
        return 0;
    }
    else {
        double result = a(i) + S2(K, N, i - 1);
        global_current_level--; // Облік при виході
        return result;
    }
}

// 4. Рекурсивний метод "вниз" (++): Підйом (хвостова рекурсія), параметр i зростає
double S3(const int K, const int N, const int i, double t)
{
    // Облік глибини при вході
    global_current_level++;
    global_max_depth = max(global_max_depth, global_current_level);

    t = t + a(i); // Обчислення відбувається на спуску

    if (i >= N) {
        global_current_level--; // Облік при виході
        return t; // Повертаємо акумульовану суму
    }
    else {
        double result = S3(K, N, i + 1, t);
        global_current_level--; // Облік при виході
        return result;
    }
}

// 5. Рекурсивний метод "вниз" (--): Підйом (хвостова рекурсія), параметр i спадає
double S4(const int K, const int N, const int i, double t)
{
    // Облік глибини при вході
    global_current_level++;
    global_max_depth = max(global_max_depth, global_current_level);

    t = t + a(i); // Обчислення відбувається на спуску

    if (i <= K) {
        global_current_level--; // Облік при виході
        return t; // Повертаємо акумульовану суму
    }
    else {
        double result = S4(K, N, i - 1, t);
        global_current_level--; // Облік при виході
        return result;
    }
}

int main()
{
    int K;
    const int N = 15; // Верхня межа фіксована

    // Введення даних (англійською)
    cout << "Enter K (lower bound, K <= 15): ";
    if (!(cin >> K)) {
        cout << "Invalid input." << endl;
        return 1;
    }

    if (K > N || K < 1) {
        cout << "Error: K must be between 1 and " << N << "." << endl;
        return 1;
    }

    cout << fixed << setprecision(10);
    cout << "N is fixed to 15." << endl;

    // --- Виведення таблиці (англійською) ---
    cout << "\n-----------------------------------------------------------------" << endl;
    cout << "| Method                | Sum Result         | Depth   | Level  |" << endl;
    cout << "-----------------------------------------------------------------" << endl;

    // 1. Iterative method (S0)
    double S0_res = S0(K, N);
    cout << "| (iter) S0             | " << setw(18) << S0_res << " | " << setw(7) << "N/A" << " | " << setw(6) << "N/A" << " |" << endl;

    // 2. Recursive method S1 (rec up ++)
    reset_recursion_counters();
    double S1_res = S1(K, N, K);
    cout << "| (rec up ++) S1        | " << setw(18) << S1_res << " | " << setw(7) << global_max_depth << " | " << setw(6) << global_current_level << " |" << endl;

    // 3. Recursive method S2 (rec up --)
    reset_recursion_counters();
    double S2_res = S2(K, N, N);
    cout << "| (rec up --) S2        | " << setw(18) << S2_res << " | " << setw(7) << global_max_depth << " | " << setw(6) << global_current_level << " |" << endl;

    // 4. Recursive method S3 (rec down ++)
    reset_recursion_counters();
    double S3_res = S3(K, N, K, 0.0);
    cout << "| (rec down ++) S3      | " << setw(18) << S3_res << " | " << setw(7) << global_max_depth << " | " << setw(6) << global_current_level << " |" << endl;

    // 5. Recursive method S4 (rec down --)
    reset_recursion_counters();
    double S4_res = S4(K, N, N, 0.0);
    cout << "| (rec down --) S4      | " << setw(18) << S4_res << " | " << setw(7) << global_max_depth << " | " << setw(6) << global_current_level << " |" << endl;

    cout << "-----------------------------------------------------------------" << endl;

    return 0;
}