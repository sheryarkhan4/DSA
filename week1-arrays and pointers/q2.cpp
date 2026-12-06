#include <iostream>
using namespace std;

const int MAX_SIZE = 1000;

int getLength(char arr[]){
    int length = 0;
    while (arr[length] != '\0') {
        length++;
    }
    return length;
}

bool isVowel(char ch){
    return (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
            ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U');
}

char toUpper(char ch){
    if(ch >= 'a' && ch <= 'z') {
        return ch - 'a' + 'A';
    }
    return ch;
}

char toLower(char ch){
    if(ch >= 'A' && ch <= 'Z') {
        return ch - 'A' + 'a';
    }
    return ch;
}

bool isLetter(char ch) {
    return(ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

void reverseSentence(char arr[], int length){
    for (int i = 0; i < length / 2; i++) {
    char temp = arr[i];
    arr[i] = arr[length - 1 - i];
    arr[length - 1 - i] = temp;
    }
}

void reverseWords(char arr[], int length) {
    int start = 0;
    for(int i = 0; i <= length; i++) {
        if(i == length || arr[i] == ' ') {
            int end = i - 1;
            
        while(start < end) {
            char temp = arr[start];
            arr[start] = arr[end];
            arr[end] = temp;
            start++;
            end--;
        }
            start = i + 1;
        }
    }
}

void convertCase(char arr[], int length){
    for(int i = 0; i < length; i++) {
        if(isLetter(arr[i])) {
        if(isVowel(arr[i])) {
            arr[i] = toUpper(arr[i]);}
        else {
            arr[i] = toLower(arr[i]);}
            }}
}

int removeSpaces(char arr[], int length) {
    int writeIndex = 0;
    
    for(int readIndex = 0;readIndex < length;readIndex++) {
        if (arr[readIndex] != ' ') {
            arr[writeIndex] = arr[readIndex];
            writeIndex++;
        }
    }
    
    arr[writeIndex] = '\0';
    return writeIndex;
}

void displayFinalArray(char arr[], int length){
cout << "Final Result: ";
for (int i = 0; i < length; i++) {
    cout << arr[i];}
cout << endl;
}

void displayArray(char arr[], int length, const char* label){
cout << label << ": ";
for (int i = 0; i < length; i++) {
    cout << arr[i];}
cout << endl;
}

void copyArray(char source[], char dest[], int length) {
    for(int i = 0; i < length; i++) {
        dest[i] = source[i];
    }
    dest[length] = '\0';
}

int main() {
cout << "==================== TASK 2 ====================\n";
cout<<"23P-0643"<<endl;
char sentence[]= "Hello World";
int length=getLength(sentence);   
cout << "Step-by-step processing:\n\n";
displayArray(sentence, length, "Original sentence");   
char workingCopy[MAX_SIZE];
copyArray(sentence, workingCopy, length);
    
reverseWords(workingCopy, length);
displayArray(workingCopy, length, "Step 1 - Reversed each word");
    
    convertCase(workingCopy, length);
    displayArray(workingCopy, length, "Step 3 - Case converted");
    
int newLength = removeSpaces(workingCopy, length);
displayArray(workingCopy, newLength, "Step 4 - Spaces removed");
    
cout << "\n=== FINAL RESULT ===\n";
    displayFinalArray(workingCopy, newLength);
    
cout << "\n==========================================\n";
    cout << "Testing with custom input:\n";
    
cout << "Enter a sentence (max " << MAX_SIZE-1 << " characters): ";
cin.ignore();
    
char userSentence[MAX_SIZE];
    cin.getline(userSentence, MAX_SIZE);
    int userLength = getLength(userSentence);
    
cout << "\nProcessing your input step by step:\n";
displayArray(userSentence, userLength, "Your input");
    
char userWorking[MAX_SIZE];
copyArray(userSentence, userWorking, userLength);
reverseWords(userWorking, userLength);
displayArray(userWorking, userLength, "Step 1 - Reversed each word");
    
convertCase(userWorking, userLength);
displayArray(userWorking, userLength, "Step 3 - Case converted");
    
int userNewLength = removeSpaces(userWorking, userLength);
displayArray(userWorking, userNewLength, "Step 4 - Spaces removed");
    
cout << "\n=== YOUR FINAL RESULT ===\n";
displayFinalArray(userWorking, userNewLength);
    
return 0;
}