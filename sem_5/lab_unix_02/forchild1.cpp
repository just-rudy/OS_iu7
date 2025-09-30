#include <iostream>
#include <vector>
#include <string>
#include <limits>   // для numeric_limits
#include <unistd.h> // для getpid()

using namespace std;

// Vinograd's method
vector<vector<int>> grape(int m, int n, const vector<vector<int>> &A,
                          int p, const vector<vector<int>> &B)
{
    vector<vector<int>> C(m, vector<int>(p, 0));

    vector<int> pre_rows(m, 0);
    for (int i = 0; i < m; i++)
        for (int k = 0; k < n / 2; k++)
            pre_rows[i] += A[i][k * 2] * A[i][k * 2 + 1];

    vector<int> pre_cols(p, 0);
    for (int j = 0; j < p; j++)
        for (int k = 0; k < n / 2; k++)
            pre_cols[j] += B[k * 2][j] * B[k * 2 + 1][j];

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < p; j++) {
            C[i][j] = -pre_rows[i] - pre_cols[j];
            for (int k = 0; k < n / 2; k++)
                C[i][j] += (A[i][k * 2] + B[k * 2 + 1][j]) * (A[i][k * 2 + 1] + B[k * 2][j]);
        }
    }

    // if n is odd, add an extra element
    if (n % 2 != 0) {
        for (int i = 0; i < m; i++)
            for (int j = 0; j < p; j++)
                C[i][j] += A[i][n - 1] * B[n - 1][j];
    }

    return C;
}

vector<vector<int>> input_matrix(int m, int n)
{
    vector<vector<int>> matrix(m, vector<int>(n));
    cout << "PID " << getpid() << ": Введите элементы матрицы " << m << " x " << n << " построчно, разделяя числа пробелами: \n";

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            cin >> matrix[i][j];

    return matrix;
}

void print_result(int m, int p, const vector<vector<int>> &C)
{
    cout << "PID " << getpid() << ": Результат умножения матриц:\n";
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < p; j++)
            cout << C[i][j] << " ";
        cout << "\n";
    }
}

int get_int_input() {
    int value;
    cin >> value;

    if (cin.fail()) {
        cout << "PID " << getpid() << ": Ошибка: введите целое число." << endl;
        return -1;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

int main()
{
    int m, n, l, p;

    cout << "PID " << getpid() << ": Введите m: ";
    m = get_int_input();
    if (m == -1) return 1;

    cout << "PID " << getpid() << ": Введите n: ";
    n = get_int_input();
    if (n == -1) return 1;

    cout << "PID " << getpid() << ": Введите p: ";
    p = get_int_input();
    if (p == -1) return 1;

    if (m < 1 || n < 1 || p < 1) {
        cout << "PID " << getpid() << ": Ошибка: размер матрицы должен быть больше 0.\n";
        return 1;
    }

    vector<vector<int>> A = input_matrix(m, n);
    vector<vector<int>> B = input_matrix(n, p);

    vector<vector<int>> C = grape(m, n, A, p, B);
    print_result(m, p, C);
    return 0;
}
