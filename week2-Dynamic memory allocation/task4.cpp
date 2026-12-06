#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int findTopSellingProduct(int* sales, int size) {
    int maxSales = *sales;
    int maxIndex = 0;
    
    for(int i = 1; i < size; i++) {
        if(*(sales + i) > maxSales) {
            maxSales = *(sales + i);
            maxIndex = i;
        }
    }
    return maxIndex;
}

int findSecondBestSeller(int* sales, int size) {
    if(size < 2) return -1;
    
    int first = 0, second = -1;
    
    for(int i = 1; i < size; i++) {
        if(*(sales + i) > *(sales + first)) {
            first = i;
        }
    }
    
    for(int i = 0; i < size; i++) {
        if(i != first && (second == -1 || *(sales + i) > *(sales + second))) {
            second = i;
        }
    }
    
    return second;
}

void sortByPopularity(int* inventory, int* sales, int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(*(sales + j) < *(sales + j + 1)) {
                int tempSales = *(sales + j);
                *(sales + j) = *(sales + j + 1);
                *(sales + j + 1) = tempSales;
                
                int tempInv = *(inventory + j);
                *(inventory + j) = *(inventory + j + 1);
                *(inventory + j + 1) = tempInv;
            }
        }
    }
}

int main() {
    srand(time(0));
    
    int size;
    cout << "Enter inventory size: ";
    cin >> size;
    
    int* inventory = new int[size];
    int* sales = new int[size];
    
    cout << "\nGenerating random inventory and sales data...\n";
    cout << "Product ID\tStock Level\tSales Volume\n";
    cout << "----------------------------------------\n";
    
    for(int i = 0; i < size; i++) {
        *(inventory + i) = rand() % 100 + 10;
        *(sales + i) = rand() % 50 + 1;
        cout << "P" << i + 1 << "\t\t" << *(inventory + i) << "\t\t" << *(sales + i) << endl;
    }
    
    int totalStock = 0;
    for(int i = 0; i < size; i++) {
        totalStock += *(inventory + i);
    }
    double avgStock = (double)totalStock / size;
    cout << "\n1. Average Stock Level: " << avgStock << endl;
    
    int criticalCount = 0;
    cout << "\n2. Critical Products (below average): ";
    for(int i = 0; i < size; i++) {
        if(*(inventory + i) < avgStock) {
            cout << "P" << i + 1 << " (" << *(inventory + i) << ") ";
            criticalCount++;
        }
    }
    cout << "\n   Total critical products: " << criticalCount << endl;
    
    int topProduct = findTopSellingProduct(sales, size);
    cout << "\n3. Top-Selling Product: P" << topProduct + 1 
         << " (Sales: " << *(sales + topProduct) << ", Stock: " << *(inventory + topProduct) << ")" << endl;
    
    int secondBest = findSecondBestSeller(sales, size);
    if(secondBest != -1) {
        cout << "\n4. Second Best-Selling Product: P" << secondBest + 1 
             << " (Sales: " << *(sales + secondBest) << ", Stock: " << *(inventory + secondBest) << ")" << endl;
    } else {
        cout << "\n4. Second Best-Selling Product: Not available (insufficient data)" << endl;
    }
    
    int* tempInventory = new int[size];
    int* tempSales = new int[size];
    for(int i = 0; i < size; i++) {
        *(tempInventory + i) = *(inventory + i);
        *(tempSales + i) = *(sales + i);
    }
    
    sortByPopularity(tempInventory, tempSales, size);
    
    cout << "\n5. Products Sorted by Popularity (Sales Volume):\n";
    cout << "Rank\tProduct ID\tStock Level\tSales Volume\n";
    cout << "-----------------------------------------------\n";
    for(int i = 0; i < size; i++) {
        int originalIndex = -1;
        for(int j = 0; j < size; j++) {
            if(*(tempSales + i) == *(sales + j) && *(tempInventory + i) == *(inventory + j)) {
                originalIndex = j;
                break;
            }
        }
        cout << i + 1 << "\tP" << originalIndex + 1 << "\t\t" 
             << *(tempInventory + i) << "\t\t" << *(tempSales + i) << endl;
    }
    
    cout << "\n=== INVENTORY MANAGEMENT INSIGHTS ===\n";
    cout << "• Products with low stock need restocking\n";
    cout << "• High-selling products should maintain good stock levels\n";
    cout << "• Consider promotions for slow-moving items\n";
    
    delete[] inventory;
    delete[] sales;
    delete[] tempInventory;
    delete[] tempSales;
    
    return 0;
}