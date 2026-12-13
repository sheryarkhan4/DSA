#include <iostream>
using namespace std;

int rand()
{
    static int seed = 12345;
    seed = (seed * 1103515245 + 12345) & 0x7fffffff;
    return seed;
}

int generateRandom()
{
    return rand() % 100 + 1;
}

void guessingGame(int secretNumber, int player)
{
    cout << "\nPlayer " << player << "'s turn!" << endl;
    cout << "Guess a number between 1 and 100: ";

    int guess;
    cin >> guess;

    if (guess == secretNumber)
    {
        cout << "Congratulations! Player " << player << " wins! The number was " << secretNumber << endl;
        return;
    }

    if (guess < secretNumber)
    {
        cout << "Too low!" << endl;
        guessingGame(secretNumber, (player == 1) ? 2 : 1);
    }
    else
    {
        cout << "Too high!" << endl;
        guessingGame(secretNumber, (player == 1) ? 2 : 1);
    }
}

int main()
{
    cout << endl;
    cout << "23P-0643" << endl;
    cout << "=== Number Guessing Game ===" << endl;

    int secretNumber = generateRandom();

    cout << "\nA random number between 1 and 100 has been generated." << endl;
    cout << "Players will take turns guessing the number." << endl;

    guessingGame(secretNumber, 1);

    return 0;
}