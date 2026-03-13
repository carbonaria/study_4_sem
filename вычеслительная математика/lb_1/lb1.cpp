#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// Задание 2: Поиск машинного эпсилон
void task2_epsilon() {
    float eps = 1.0f;
    while (1.0f + eps > 1.0f) {
        eps /= 2.0f;
    }
    cout << "Machine Epsilon (float): " << eps * 2.0f << endl;
}

// Задание 3: Сумма 1/N
void task3_sum(int N) {
    float sum = 0.0f;
    for (int i = 0; i < N; i++) {
        sum += 1.0f / N;
    }
    cout << "Sum of " << N << " elements (1/N): " << fixed << setprecision(10) << sum << endl;
}

// Задание 4: Экспонента
void task4_exp(double x) {
    // Способ 1: Ряд Тейлора (наивный)
    double res1 = 1.0, term = 1.0;
    for (int i = 1; i <= 20; i++) {
        term *= x / i;
        res1 += term;
    }
    // Способ 2: Через exp() из библиотеки
    double res2 = exp(x);
    
    cout << "Exp(" << x << ") by series: " << res1 << endl;
    cout << "Exp(" << x << ") library: " << res2 << endl;
}

int main() {
    cout << "--- Task 2 ---" << endl;
    task2_epsilon();
    
    cout << "\n--- Task 3 ---" << endl;
    task3_sum(10000);
    
    cout << "\n--- Task 4 ---" << endl;
    task4_exp(10.0);
    
    return 0;
}