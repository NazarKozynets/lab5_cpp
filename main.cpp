#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <omp.h>

using namespace std;

// заповнення двовимірного масиву випадковими числами
// vector<vector<int>> - двомірний динамічний масив
// & - матриця передається за посиланням
void fillMatrix(vector<vector<int>>& matrix, int rows, int cols)
{
    srand(time(nullptr)); // задає початкове значення генератора випадкових чисел.

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            matrix[i][j] = rand() % 100;
        }
    }
}

// виведення матриці на екран
void printMatrix(const vector<vector<int>>& matrix, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << matrix[i][j] << "\t";
        }

        cout << endl;
    }
}

// функція для знаходження суми всіх елементів матриці
long long calculateTotalSum(const vector<vector<int>>& matrix, int rows, int cols)
{
    long long totalSum = 0;

    // кожен потік створює свою копію totalSum
    // потім кожен потік рахує свою суму
    // в кінці всі локальні суми потоків сумуються
    #pragma omp parallel for reduction(+:totalSum)
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            totalSum += matrix[i][j];
        }
    }

    return totalSum;
}

// функція для знаходження рядка з мінімальною сумою елементів
void findRowWithMinSum(
    const vector<vector<int>>& matrix,
    int rows,
    int cols,
    int& minRowIndex,
    long long& minRowSum
)
{
    minRowSum = LLONG_MAX;
    minRowIndex = -1;

    #pragma omp parallel // створює паралельну область. код усередині {} виконується кількома потоками одночасно
    {
        long long localMinSum = LLONG_MAX;
        int localMinRowIndex = -1;

        #pragma omp for // розділяє цикл між потоками
        for (int i = 0; i < rows; i++)
        {
            long long rowSum = 0;

            for (int j = 0; j < cols; j++)
            {
                rowSum += matrix[i][j];
            }

            if (rowSum < localMinSum)
            {
                localMinSum = rowSum;
                localMinRowIndex = i;
            }
        }

        #pragma omp critical // критична секція виконує тільки один потік в один момент часу
        {
            if (localMinSum < minRowSum)
            {
                minRowSum = localMinSum;
                minRowIndex = localMinRowIndex;
            }
        }
    }
}

int main()
{
    int rows;
    int cols;
    int threadsCount;

    cout << "Enter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    cout << "Enter number of threads: ";
    cin >> threadsCount;

    omp_set_num_threads(threadsCount); // скільки потоків openmp буде використовувати

    vector<vector<int>> matrix(rows, vector<int>(cols)); // створення двовимірного динамічного масиву

    fillMatrix(matrix, rows, cols);

    if (rows <= 20 && cols <= 20)
    {
        cout << "\nMatrix:" << endl;
        printMatrix(matrix, rows, cols);
    }

    long long totalSum = 0;
    long long minRowSum = 0;
    int minRowIndex = -1;

    double startTime = omp_get_wtime();

    #pragma omp parallel sections // створення секцій , які виконуються паралельно
    {
        #pragma omp section // перша секція - обчислення загальної суми
        {
            double sectionStart = omp_get_wtime();

            totalSum = calculateTotalSum(matrix, rows, cols);

            double sectionEnd = omp_get_wtime();

            #pragma omp critical
            {
                cout << "\nTotal sum calculation time: "
                     << sectionEnd - sectionStart
                     << " seconds" << endl;
            }
        }

        #pragma omp section // друга секція - знайти рядок з мін сумою
        {
            double sectionStart = omp_get_wtime();

            findRowWithMinSum(matrix, rows, cols, minRowIndex, minRowSum);

            double sectionEnd = omp_get_wtime();

            #pragma omp critical
            {
                cout << "Minimum row calculation time: "
                     << sectionEnd - sectionStart
                     << " seconds" << endl;
            }
        }
    }

    double endTime = omp_get_wtime();

    cout << "\nResult:" << endl;
    cout << "Total sum of all matrix elements: " << totalSum << endl;
    cout << "Row with minimum sum: " << minRowIndex + 1 << endl;
    cout << "Minimum row sum: " << minRowSum << endl;
    cout << "Total program calculation time: "
         << endTime - startTime
         << " seconds" << endl;

    return 0;
}