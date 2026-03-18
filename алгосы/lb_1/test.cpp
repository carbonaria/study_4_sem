#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>

using namespace std;

struct Square { int r, c, w; };

// Функция проверки (ваша логика)
bool check_validity(int n, int k, const vector<Square>& squares) {
    if (k <= 0) return false;
    vector<vector<bool>> board(n, vector<bool>(n, false));
    for (const auto& s : squares) {
        if (s.r < 1 || s.c < 1 || s.r + s.w - 1 > n || s.c + s.w - 1 > n) return false;
        for (int i = s.r - 1; i < s.r + s.w - 1; ++i)
            for (int j = s.c - 1; j < s.c + s.w - 1; ++j) {
                if (board[i][j]) return false;
                board[i][j] = true;
            }
    }
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (!board[i][j]) return false;
    return true;
}

int main() {
    ofstream csv("results.csv");
    csv << "N;Count K;Status\n"; // Заголовок таблицы

    for (int n = 2; n <= 20; ++n) {
        ofstream in("test.in");
        in << n;
        in.close();

        system("main.exe < test.in > test.out");

        ifstream out("test.out");
        int k;
        if (!(out >> k)) {
            csv << n << ";ERR;FAIL\n";
            continue;
        }
        
        vector<Square> squares(k);
        for (int i = 0; i < k; ++i) out >> squares[i].r >> squares[i].c >> squares[i].w;
        out.close();

        bool is_valid = check_validity(n, k, squares);
        csv << n << ";" << k << ";" << (is_valid ? "OK" : "FAIL") << "\n";
    }
    csv.close();
    cout << "Таблица 'results.csv' успешно создана!" << endl;
    return 0;
}