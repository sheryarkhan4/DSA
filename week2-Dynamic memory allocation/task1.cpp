#include <iostream>
using namespace std;

int main() {
    int rows, cols;
    
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;
    
    int** arr = new int*[rows];
    
    for(int i = 0; i < rows; i++) {
        *(arr + i) = new int[cols];
    }
    
    cout << "\nEnter values for the " << rows << "x" << cols << " array:\n";
    for(int i = 0; i < rows; i++) {
        cout << "Row " << (i + 1) << ": ";
        for(int j = 0; j < cols; j++) {
            cin >> *(*(arr + i) + j);
        }
    }
    
    cout << "\nEntered array:\n";
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            cout << *(*(arr + i) + j) << " ";
        }
        cout << endl;
    }
    
    cout << "\n--- ROW SUMS ---\n";
    for(int i = 0; i < rows; i++) {
        int rowSum = 0;
        for(int j = 0; j < cols; j++) {
            rowSum += *(*(arr + i) + j);
        }
        cout << "Row " << (i + 1) << " sum: " << rowSum << endl;
    }
    
    cout << "\n--- COLUMN SUMS ---\n";
    for(int j = 0; j < cols; j++) {
        int colSum = 0;
        for(int i = 0; i < rows; i++) {
            colSum += *(*(arr + i) + j);
        }
        cout << "Column " << (j + 1) << " sum: " << colSum << endl;
    }
    
    int totalSum = 0;
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            totalSum += *(*(arr + i) + j);
        }
    }
    cout << "\nTotal sum of all elements: " << totalSum << endl;
    
    for(int i = 0; i < rows; i++) {
        delete[] *(arr + i);
    }
    delete[] arr;
    
    return 0;
}