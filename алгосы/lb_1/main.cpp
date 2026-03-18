#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Item {
    int r, c, w;
};

int total_n, min_count;
vector<Item> final_solution;
vector<Item> current_stack;
vector<vector<int>> board;

// Проверка: можно ли вставить квадрат в данную позицию
bool check_fit(int r, int c, int size) {
    if (r + size > total_n || c + size > total_n) return false;
    for (int i = r; i < r + size; ++i) {
        for (int j = c; j < c + size; ++j) {
            if (board[i][j]) return false;
        }
    }
    return true;
}

// Заполнение или очистка области на доске
void toggle_area(int r, int c, int size, int val) {
    for (int i = r; i < r + size; ++i) {
        for (int j = c; j < c + size; ++j) {
            board[i][j] = val;
        }
    }
}

void solve(int filled_count) {
    // Если текущее количество уже хуже или равно лучшему — выходим
    if (filled_count >= min_count) return;

    int r = -1, c = -1;
    // Поиск первой свободной ячейки (сверху вниз, слева направо)
    for (int i = 0; i < total_n; ++i) {
        for (int j = 0; j < total_n; ++j) {
            if (!board[i][j]) {
                r = i; c = j;
                break;
            }
        }
        if (r != -1) break;
    }

    // Если свободных ячеек нет — мы нашли решение лучше предыдущего
    if (r == -1) {
        min_count = filled_count;
        final_solution = current_stack;
        return;
    }

    // Пробуем ставить квадраты разного размера (от больших к меньшим)
    for (int s = total_n - 1; s >= 1; --s) {
        if (check_fit(r, c, s)) {
            toggle_area(r, c, s, 1);
            current_stack.push_back({r + 1, c + 1, s});
            solve(filled_count + 1);
            current_stack.pop_back();
            toggle_area(r, c, s, 0);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    // Оптимизация для четных чисел: 4 квадрата N/2
    if (n % 2 == 0) {
        cout << 4 << "\n";
        int s = n / 2;
        cout << "1 1 " << s << "\n";
        cout << "1 " << s + 1 << " " << s << "\n";
        cout << s + 1 << " 1 " << s << "\n";
        cout << s + 1 << " " << s + 1 << " " << s << "\n";
        return 0;
    }

    // Ищем минимальный простой делитель для масштабирования задачи
    int p = n;
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            p = i;
            break;
        }
    }

    total_n = p;
    min_count = p * p;
    board.assign(p, vector<int>(p, 0));

    // Начальное ускорение: фиксируем 3 больших квадрата для нечетного N
    int mid = (p + 1) / 2;
    toggle_area(0, 0, mid, 1);
    current_stack.push_back({1, 1, mid});
    
    toggle_area(0, mid, p / 2, 1);
    current_stack.push_back({1, mid + 1, p / 2});
    
    toggle_area(mid, 0, p / 2, 1);
    current_stack.push_back({mid + 1, 1, p / 2});

    solve(3);

    // Вывод результата с учетом масштабирования (scale)
    int scale = n / p;
    cout << final_solution.size() << "\n";
    for (const auto& box : final_solution) {
        cout << (box.r - 1) * scale + 1 << " " 
             << (box.c - 1) * scale + 1 << " " 
             << box.w * scale << "\n";
    }

    return 0;
}