#include <iostream>
#include <vector>
#include <string>
#include <unistd.h> // Для getpid

using namespace std;

// Vinograd's method
vector<vector<int>> grape(int m, int n, const vector<vector<int>> &A,
                          int p, const vector<vector<int>> &B)
{
    vector<vector<int>> C(m, vector<int>(p, 0));

    // if ((int)B.size() != n)
        // cout << "Ошибка: неверные размеры матриц.\n";

    vector<int> pre_rows(m, 0);
    for (int i = 0; i < m; i++)
        for (int k = 0; k < n / 2; k++)
            pre_rows[i] += A[i][k * 2] * A[i][k * 2 + 1];

    vector<int> pre_cols(p, 0);
    for (int j = 0; j < p; j++)
        for (int k = 0; k < n / 2; k++)
            pre_cols[j] += B[k * 2][j] * B[k * 2 + 1][j];

    for (int i = 0; i < m; i++)
        for (int j = 0; j < p; j++)
        
            C[i][j] = -pre_rows[i] - pre_cols[j];
            for (int k = 0; k < n / 2; k++)
                C[i][j] += (A[i][k * 2] + B[k * 2 + 1][j]) * (A[i][k * 2 + 1] + B[k * 2][j]);
        }

    // if n is odd, add an extra element
    if (n % 2 != 0)
        for (int i = 0; i < m; i++)
            for (int j = 0; j < p; j++)
                C[i][j] += A[i][n - 1] * B[n - 1][j];

    return C;
}


void print_menu()
{
    cout << "Введите 1 для умножения матриц\n";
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

int run_all()
{
    int m, n, l, p;

    cout << "PID " << getpid() << ": Введите размеры матриц (m, n, l, p): ";
    cin >> m >> n >> l >> p;

    if (n != l)
    {
        cout << "Ошибка: неверные размеры матриц.\n";
        return 1;
    }

    vector<vector<int>> A = input_matrix(m, n);
    vector<vector<int>> B = input_matrix(n, p);

    vector<vector<int>> C = grape(m, n, A, p, B);
    print_result(m, p, C);
    return 0;
}

int main()
{
    int command = 4;

    while (command != 0)
    {
        if (command == 1)
            run_all();
        else if (command == 4)
            print_menu();
        else
            cout << "PID " << getpid() << ": Ошибка: неверная команда\n";

        cout << "PID " << getpid() << ": Введите команду: ";
        if (!(cin >> command))
        {
            cin.clear();
            string tmp;
            getline(cin, tmp);
            cout << "PID " << getpid() << ": Ошибка: неверный ввод\n";
            command = 4;
        }
    }
    return 0;
}
