#include <iostream>
#include <vector>
using namespace std;

bool isPrime(int n) {
    if(n < 2) return false;
    if(n == 2) return true;
    if(n % 2 == 0) return false;
    
    for(int i = 3; i * i <= n; i += 2) {
        if(n % i == 0) return false;
    }
    return true;
}

int** goldbach_pairs(int* even_numbers, int n) {
    vector<pair<int, int>> allPairs;
    
    for(int i = 0; i < n; i++) {
        int num = *(even_numbers + i);
        for(int p = 2; p <= num/2; p++) {
            if(isPrime(p) && isPrime(num - p)) {
                allPairs.push_back(make_pair(p, num - p));
            }
        }
    }
    
    int totalPairs = allPairs.size() + 1;
    
    int** pairs = new int*[totalPairs];
    for(int i = 0; i < totalPairs; i++) {
        *(pairs + i) = new int[2];
    }
    
    for(int i = 0; i < allPairs.size(); i++) {
        *(*(pairs + i) + 0) = allPairs[i].first;
        *(*(pairs + i) + 1) = allPairs[i].second;
    }
    
    *(*(pairs + allPairs.size()) + 0) = -1;
    *(*(pairs + allPairs.size()) + 1) = -1;
    
    return pairs;
}

int main() {
    vector<int> evenNums;
    int num;
    
    cout << "Enter even numbers (enter -1 to stop): ";
    while(cin >> num && num != -1) {
        if(num > 2 && num % 2 == 0) {
            evenNums.push_back(num);
        } else if(num <= 2 || num % 2 != 0) {
            cout << "Please enter even numbers greater than 2. ";
        }
    }
    
    if(evenNums.empty()) {
        cout << "No valid even numbers entered." << endl;
        return 0;
    }
    
    int* evenArray = new int[evenNums.size()];
    for(int i = 0; i < evenNums.size(); i++) {
        *(evenArray + i) = evenNums[i];
    }
    
    int** pairs = goldbach_pairs(evenArray, evenNums.size());
    
    cout << "Goldbach pairs: ";
    int i = 0;
    while(*(*(pairs + i) + 0) != -1) {
        cout << "(" << *(*(pairs + i) + 0) << ", " 
             << *(*(pairs + i) + 1) << ") ";
        i++;
    }
    cout << "(-1, -1)" << endl;
    
    i = 0;
    while(*(*(pairs + i) + 0) != -1) {
        delete[] *(pairs + i);
        i++;
    }
    delete[] *(pairs + i);
    delete[] pairs;
    delete[] evenArray;
    
    return 0;
}