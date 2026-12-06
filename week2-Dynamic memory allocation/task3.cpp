#include <iostream>
using namespace std;

int main() {
    int M, N;
    
    cout << "Enter dimensions M x N: ";
    cin >> M >> N;
    
    int** original = new int*[M];
    for(int i = 0; i < M; i++) {
        original[i] = new int[N];
    }
    
    cout << "Enter array elements:" << endl;
    for(int i = 0; i < M; i++) {
        for(int j = 0; j < N; j++) {
            cin >> original[i][j];
        }
    }
    
    int topLeft = original[0][0];
    int topRight = original[0][N-1];
    int bottomLeft = original[M-1][0];
    
    int newRows = topLeft + M + bottomLeft;
    int newCols = N + topRight;
    
    int** extended = new int*[newRows];
    for(int i = 0; i < newRows; i++) {
        extended[i] = new int[newCols];
        for(int j = 0; j < newCols; j++) {
            extended[i][j] = 0;
        }
    }
    
    for(int i = 0; i < M; i++) {
        for(int j = 0; j < N; j++) {
            extended[topLeft + i][j] = original[i][j];
        }
    }
    
    cout << "Extended array:" << endl;
    for(int i = 0; i < newRows; i++) {
        for(int j = 0; j < newCols; j++) {
            cout << extended[i][j] << " ";
        }
        cout << endl;
    }
    
    for(int i = 0; i < M; i++) {
        delete[] original[i];
    }
    delete[] original;
    
    for(int i = 0; i < newRows; i++) {
        delete[] extended[i];
    }
    delete[] extended;
    
    return 0;
}