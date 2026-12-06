#include <iostream>
using namespace std;

// 1. Find the second largest element using pointers (no limits used)
int findSecondLargest(int *arr, int n) {
    if (n < 2) {
        cout << "Array must have at least 2 elements.\n";
        return -1;
    }

    // Step 1: Find the largest element
    int *p = arr;
    int largest = *p;
    for (int i = 1; i < n; i++) {
        p++;
        if (*p > largest)
            largest = *p;
    }

    // Step 2: Find the largest element smaller than 'largest'
    int secondLargest;
    bool found = false;

    p = arr; // reset pointer
    for (int i = 0; i < n; i++, p++) {
        if (*p < largest) {
            if (!found || *p > secondLargest) {
                secondLargest = *p;
                found = true;
            }
        }
    }

    if (!found) {
        cout << "No second largest element (all elements may be same).\n";
        return -1;
    }

    return secondLargest;
}

// 2. Count even and odd numbers using pointers
void countEvenOdd(int *arr, int n, int *evenCount, int *oddCount) {
    *evenCount = *oddCount = 0;
    int *p = arr;

    for (int i = 0; i < n; i++, p++) {
        if (*p % 2 == 0)
            (*evenCount)++;
        else
            (*oddCount)++;
    }
}

// 3. Rotate array k positions to the left using pointers
void rotateArray(int *arr, int n, int k) {
    k = k % n;  // handle k > n
    if (k == 0) return;

    int *temp = new int[k];

    // Copy first k elements
    for (int i = 0; i < k; i++)
        *(temp + i) = *(arr + i);

    // Shift remaining elements to left
    for (int i = 0; i < n - k; i++)
        *(arr + i) = *(arr + i + k);

    // Copy temp elements back to end
    for (int i = 0; i < k; i++)
        *(arr + n - k + i) = *(temp + i);

    delete[] temp;
}

// Helper: check if number is prime (no <cmath>)
bool isPrime(int num) {
    if (num < 2) return false;
    for (int i = 2; i * i <= num; i++) {  // check up to sqrt(num) logic
        if (num % i == 0) return false;
    }
    return true;
}

// 4. Sum of prime numbers using pointer arithmetic
int sumOfPrimes(int *arr, int n) {
    int sum = 0;
    int *p = arr;

    for (int i = 0; i < n; i++, p++) {
        if (isPrime(*p))
            sum += *p;
    }
    return sum;
}

// 5. Main function
int main() {
    int n, k;
    cout << "Enter size of array: ";
    cin >> n;

    int *arr = new int[n];
    cout << "Enter " << n << " integers:\n";
    for (int i = 0; i < n; i++)
        cin >> *(arr + i);

    // Call functions
    int secLargest = findSecondLargest(arr, n);
    if (secLargest != -1)
        cout << "Second Largest Element: " << secLargest << endl;

    int evenCount, oddCount;
    countEvenOdd(arr, n, &evenCount, &oddCount);
    cout << "Even Count: " << evenCount << ", Odd Count: " << oddCount << endl;

    cout << "Enter k (for rotation): ";
    cin >> k;
    rotateArray(arr, n, k);
    cout << "Array after rotation: ";
    for (int i = 0; i < n; i++)
        cout << *(arr + i) << " ";
    cout << endl;

    int primeSum = sumOfPrimes(arr, n);
    cout << "Sum of Prime Numbers: " << primeSum << endl;

    delete[] arr;
    return 0;
}
