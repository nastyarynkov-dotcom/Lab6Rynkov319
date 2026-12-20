#include <iostream>
#include <string>
#include <sstream>
#include <limits>
#include <cstdlib>

using namespace std;

const int N = 50;          // максимальний розмір вхідного масиву
const int N_MAX = 3 * N;   // максимальний розмір після потроєння (завдання 111)

// ---------------------------------------------------------------
// Введення з перевіркою коректності
// ---------------------------------------------------------------

// Введення цілого числа в межах [lo; hi].
// Читаємо весь рядок і вимагаємо, щоб у ньому було лише одне ціле число:
// "12abc" або "3.5" відхиляються.
int input_int(const string& prompt,
              int lo = numeric_limits<int>::min(),
              int hi = numeric_limits<int>::max()) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {       // кінець введення - завершуємо програму
            cout << endl;
            exit(0);
        }
        stringstream ss(line);
        int value;
        char extra;
        if ((ss >> value) && !(ss >> extra) && value >= lo && value <= hi) {
            return value;
        }
        cout << "Помилка! Введіть ціле число";
        if (lo != numeric_limits<int>::min() || hi != numeric_limits<int>::max())
            cout << " від " << lo << " до " << hi;
        cout << "!" << endl;
    }
}

// Введення масиву: спочатку розмір (2..N), потім елементи
void input_array(int arr[], int& n) {
    n = input_int("Кількість елементів (2.." + to_string(N) + "): ", 2, N);
    for (int i = 0; i < n; i++) {
        arr[i] = input_int("Елемент " + to_string(i + 1) + ": ");
    }
}

// Виведення масиву в рядок у порядку зростання індексів
void output_array(const string& title, const int arr[], int n) {
    cout << title << endl;
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// ---------------------------------------------------------------
// Завдання Array50
// ---------------------------------------------------------------

// Чи є масив перестановкою: усі числа від 1 до n, без повторів
bool is_perm(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        if (arr[i] < 1 || arr[i] > n) return false;
        for (int j = i + 1; j < n; j++) {
            if (arr[i] == arr[j]) return false;
        }
    }
    return true;
}

// Введення перестановки (повторюємо, доки ввід не коректний)
void input_permutation(int arr[], int& n) {
    while (true) {
        input_array(arr, n);
        if (is_perm(arr, n)) return;
        cout << "Помилка! Масив має містити всі числа від 1 до " << n
             << " по одному разу. Спробуйте ще раз." << endl;
    }
}

// Кількість інверсій: пар (i, j), i < j, де arr[i] > arr[j]
int count_inversions(const int arr[], int n) {
    int k = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) k++;
        }
    }
    return k;
}

// Array50. Дан цілочисельний масив A розміру N, який є перестановкою.
// Знайти кількість інверсій у даній перестановці.
void task_array_50() {
    int a[N];
    int n;
    cout << "\n--- Array50: кількість інверсій у перестановці ---" << endl;
    input_permutation(a, n);
    output_array("Заданий масив:", a, n);
    cout << "Кількість інверсій: " << count_inversions(a, n) << endl;
}

// ---------------------------------------------------------------
// Завдання Array111
// ---------------------------------------------------------------

// Потроєння входжень непарних чисел на місці (без допоміжного масиву).
// Рахуємо непарні, обчислюємо новий розмір і заповнюємо масив з кінця,
// щоб не затерти ще не оброблені елементи.
void triple_odd(int arr[], int& n) {
    int odd_count = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] % 2 != 0) odd_count++;   // коректно і для від'ємних
    }
    int dst = n + 2 * odd_count - 1;        // останній індекс результату
    for (int src = n - 1; src >= 0; src--) {
        int times = (arr[src] % 2 != 0) ? 3 : 1;
        for (int t = 0; t < times; t++) {
            arr[dst--] = arr[src];
        }
    }
    n += 2 * odd_count;
}

// Array111. Дан цілочисельний масив розміру N.
// Потроїти в ньому входження всіх непарних чисел.
void task_array_111() {
    int a[N_MAX];
    int n;
    cout << "\n--- Array111: потроєння непарних чисел ---" << endl;
    input_array(a, n);
    output_array("Заданий масив:", a, n);
    triple_odd(a, n);
    output_array("Змінений масив (розмір " + to_string(n) + "):", a, n);
}

// ---------------------------------------------------------------
// Головна функція: багаторазовий вибір завдання
// ---------------------------------------------------------------
int main() {
    int choice;
    do {
        cout << "\n===== МЕНЮ =====" << endl;
        cout << "1 - Array50 (кількість інверсій)" << endl;
        cout << "2 - Array111 (потроїти непарні)" << endl;
        cout << "0 - Вихід" << endl;
        choice = input_int("Ваш вибір: ", 0, 2);
        if (choice == 1) task_array_50();
        else if (choice == 2) task_array_111();
    } while (choice != 0);
    cout << "Роботу завершено." << endl;
    return 0;
}
