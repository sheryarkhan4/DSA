#include <iostream>
using namespace std;

int main() {
    cout << "==================== TASK 3 ====================\n";
    cout<<"23P-0643"<<endl;
    cout << "Student Roll Number Tracking System\n\n";
    
    int rollNo = 12345;
    
    int *teacher = &rollNo;
    
    int **classIncharge = &teacher;
    
    int ***principal = &classIncharge;
    
cout << "Roll Number accessed in four different ways:\n\n";
cout << "1. Directly through variable: " << rollNo << "\n";
    cout << "2. Through single pointer (Teacher): " << *teacher << "\n";
    cout << "3. Through double pointer (Class In-charge): " << **classIncharge << "\n";
    cout << "4. Through triple pointer (Principal): " << ***principal << "\n";
    
cout << "\nMemory addresses for verification:\n";
cout << "Address of rollNo: " << &rollNo << "\n";
cout << "Value stored in teacher pointer: " << teacher << "\n";
    cout << "Value stored in classIncharge pointer: " << classIncharge << "\n";
cout << "Value stored in principal pointer: " << principal << "\n";
    
cout << "\nTesting with different roll number:\n";
    rollNo = 67890;
    
cout << "After changing rollNo to 67890:\n";
cout << "1. Direct access: " << rollNo << "\n";
cout << "2. Teacher access: " << *teacher << "\n";
    cout << "3. Class In-charge access: " << **classIncharge << "\n";
    cout << "4. Principal access: " << ***principal << "\n";
    
    return 0;
}