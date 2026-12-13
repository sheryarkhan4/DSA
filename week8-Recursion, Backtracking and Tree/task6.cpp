#include <iostream>
using namespace std;

int recursiveArraySum(int **arr, int *sizes, int rows)
{
    if (rows == 0)
        return 0;

    int sum = 0;
    for (int j = 0; j < sizes[0]; j++)
        sum += arr[0][j];

    return sum + recursiveArraySum(arr + 1, sizes + 1, rows - 1);
}

int main()
{
    cout << "\n23P-0643\n";
    int rows;
    cout << "Enter number of rows: ";
    cin >> rows;

    int *cols = new int[rows];
    int **arr = new int *[rows];

    for (int i = 0; i < rows; i++)
    {
        cout << "Enter number of columns in row " << i + 1 << ": ";
        cin >> cols[i];

        arr[i] = new int[cols[i]];

        cout << "Enter " << cols[i] << " elements for row " << i + 1 << ": ";
        for (int j = 0; j < cols[i]; j++)
            cin >> arr[i][j];
    }

    int total = recursiveArraySum(arr, cols, rows);
    cout << "\nSum of all elements = " << total << endl;

    for (int i = 0; i < rows; i++)
        delete[] arr[i];
    delete[] arr;
    delete[] cols;

    return 0;
}
