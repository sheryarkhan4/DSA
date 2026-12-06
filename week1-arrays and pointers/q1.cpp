#include <iostream>
using namespace std;

const int MAX_SIZE = 1000;
int removeDuplicates(int arr[], int size, int result[]){
int resultSize = 0;
for(int i=0;i<size;i++) {
    bool found= false;
    for (int j=0;j < resultSize;j++) {
        if(result[j] == arr[i]) {
        found = true;
    break;
    }
        }
if(!found){
    result[resultSize]=arr[i];
    resultSize++;}
}
return resultSize;
}

void countFrequency(int arr[], int size, int uniqueElements[], int frequencies[],int uniqueSize){
for (int i=0;i<uniqueSize;i++) {
frequencies[i]= 0;
}

for(int i=0; i < uniqueSize; i++){
    for(int j = 0;j< size;j++){
        if(uniqueElements[i]== arr[j]){
            frequencies[i]++;
        }}
    }
}

void rearrangeByFrequency(int uniqueElements[], int frequencies[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            bool shouldSwap = false;

            if(frequencies[j] < frequencies[j + 1]) {
                shouldSwap = true;
            }
            else if(frequencies[j] == frequencies[j + 1] && uniqueElements[j] > uniqueElements[j + 1]) {
                shouldSwap= true;
        }
if(shouldSwap){
        int tempElement = uniqueElements[j];
        uniqueElements[j] = uniqueElements[j + 1];
        uniqueElements[j + 1] = tempElement;
                
        int tempFreq = frequencies[j];
            frequencies[j] = frequencies[j + 1];
            frequencies[j + 1] = tempFreq;
            }
        }
    }
}

void displayArrayWithFrequency(int rearranged[], int frequencies[], int size) {
    cout << "Rearranged Array: [";
    for (int i = 0; i < size; i++) {
        cout << rearranged[i];
        if (i < size - 1) cout << ", ";
    }
    cout << "]\n";
    
    cout << "Frequencies:\n";
    for (int i = 0; i < size; i++) {
        cout << rearranged[i] << " -> " << frequencies[i] << "\n";
    }
}

// Helper function to display array
void displayArray(int arr[], int size, const char* label) {
    cout << label << ": [";
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) cout << ", ";
    }
    cout << "]\n";
}

int main() {
    cout << "==================== TASK 1 ====================\n";
    cout<<"23P-0643"<<endl;
    // input
    int originalArray[] = {4, 5, 6, 5, 4, 3, 4, 6, 7, 3, 5};
    int originalSize = 11;
    
    cout << "Step-by-step processing:\n\n";
    
    //Display original
    displayArray(originalArray, originalSize, "Original Array");
    
    //Remove duplicates
    int uniqueArray[MAX_SIZE];
    int uniqueSize = removeDuplicates(originalArray, originalSize, uniqueArray);
    displayArray(uniqueArray, uniqueSize, "After removing duplicates");
    
    //Count frequencies
    int frequencies[MAX_SIZE];
    countFrequency(originalArray, originalSize, uniqueArray, frequencies, uniqueSize);
    
    cout << "\nFrequency count from original array:\n";
    for (int i = 0; i < uniqueSize; i++) {
        cout << uniqueArray[i] << " -> " << frequencies[i] << "\n";
    }
    
    // Rearrange by frequency
    rearrangeByFrequency(uniqueArray, frequencies, uniqueSize);
    
    //Display final result
    cout << "\n=== FINAL RESULT ===\n";
    displayArrayWithFrequency(uniqueArray, frequencies, uniqueSize);
    
    cout << "\n==========================================\n";
    cout << "Testing with custom input:\n";
    //user input
    int n;
    cout << "Enter the number of elements (max " << MAX_SIZE << "): ";
    cin >> n;
    
    if (n > MAX_SIZE || n <= 0) {
        cout << "Invalid size! Please enter a number between 1 and " << MAX_SIZE << "\n";
        return 1;
    }
    
    int userArray[MAX_SIZE];
    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; i++) {
        cin >> userArray[i];
    }
    
    cout << "\nProcessing your input:\n";
    displayArray(userArray, n, "Your Array");
    
    int userUnique[MAX_SIZE];
    int userUniqueSize = removeDuplicates(userArray, n, userUnique);
    
    int userFrequencies[MAX_SIZE];
    countFrequency(userArray, n, userUnique, userFrequencies, userUniqueSize);
    
    rearrangeByFrequency(userUnique, userFrequencies, userUniqueSize);
    
    cout << "\n=== YOUR RESULT ===\n";
    displayArrayWithFrequency(userUnique, userFrequencies, userUniqueSize);
    
    return 0;
}