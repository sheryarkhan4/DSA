#include <iostream>
using namespace std;

struct Pair
{
    int a, b;
    bool used;
};

class PairFinder
{
    Pair hashTable[5000];

public:
    PairFinder()
    {
        for (int i = 0; i < 5000; i++)
            hashTable[i].used = false;
    }

    void findPairs(int arr[], int n)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                int sum = arr[i] + arr[j];

                if (!hashTable[sum].used)
                {
                    hashTable[sum].a = arr[i];
                    hashTable[sum].b = arr[j];
                    hashTable[sum].used = true;
                }
                else
                {
                    Pair p = hashTable[sum];
                    if (p.a != arr[i] && p.a != arr[j] &&
                        p.b != arr[i] && p.b != arr[j])
                    {
                        cout << "Sum = " << sum << ": ";
                        cout << "(" << p.a << ", " << p.b << ") and ("
                             << arr[i] << ", " << arr[j] << ")";
                        return;
                    }
                }
            }
        }
        cout << "No pairs found";
    }
};

int main()
{
    cout << "\nsheryar khan 23P-0643\n";

    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int *arr = new int[n];

    cout << "Enter " << n << " integers:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    PairFinder pf;
    pf.findPairs(arr, n);

    delete[] arr;
    return 0;
}
