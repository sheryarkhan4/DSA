#include <iostream>
using namespace std;

int* findIntersection(int* arr1, int size1, int* arr2, int size2, int* resultSize) {
    *resultSize = 0;
    
    int* temp = new int[size1 < size2 ? size1 : size2];
    
    for(int i = 0; i < size1; i++) {
        for(int j = 0; j < size2; j++) {
            if(arr1[i] == arr2[j]) {
                bool isUnique = true;
                for(int k = 0; k < *resultSize; k++) {
                    if(temp[k] == arr1[i]) {
                        isUnique = false;
                        break;
                    }
                }
                if(isUnique) {
                    temp[*resultSize] = arr1[i];
                    (*resultSize)++;
                }
                break;
            }
        }
    }
    
    if(*resultSize == 0) {
        delete[] temp;
        return NULL;
    }
    
    int* result = new int[*resultSize];
    for(int i = 0; i < *resultSize; i++) {
        result[i] = temp[i];
    }
    
    delete[] temp;
    return result;
}

int main() {
    int size1, size2;
    
    cout << "Enter size of first array: ";
    cin >> size1;
    int* arr1 = new int[size1];
    cout << "Enter elements of first array: ";
    for(int i = 0; i < size1; i++) {
        cin >> arr1[i];
    }
    
    cout << "Enter size of second array: ";
    cin >> size2;
    int* arr2 = new int[size2];
    cout << "Enter elements of second array: ";
    for(int i = 0; i < size2; i++) {
        cin >> arr2[i];
    }
    
    int resultSize;
    int* intersection = findIntersection(arr1, size1, arr2, size2, &resultSize);
    
    if(intersection == NULL) {
        cout << "No intersection found." << endl;
    } else {
        cout << "Intersection elements: ";
        for(int i = 0; i < resultSize; i++) {
            cout << intersection[i] << " ";
        }
        cout << endl;
        cout << "Size of intersection: " << resultSize << endl;
        delete[] intersection;
    }
    
    delete[] arr1;
    delete[] arr2;
    
    return 0;
}