#include <iostream>
using namespace std;

int maze[5][5] = {
    {1, 0, 0, 0, 0},
    {1, 1, 0, 1, 1},
    {0, 1, 0, 0, 1},
    {1, 1, 1, 1, 0},
    {0, 0, 0, 1, 1}};

int sol[5][5] = {0};

int n = sizeof(maze) / sizeof(maze[0]);

bool isSafe(int x, int y)
{
    return (x >= 0 && x < n && y >= 0 && y < n && maze[x][y] == 1);
}

bool solveMaze(int x, int y)
{
    if (x == n - 1 && y == n - 1 && maze[x][y] == 1)
    {
        sol[x][y] = 1;
        return true;
    }
    if (isSafe(x, y))
    {
        sol[x][y] = 1;
        if (solveMaze(x + 1, y))
            return true;
        if (solveMaze(x, y + 1))
            return true;
        if (solveMaze(x - 1, y))
            return true;
        if (solveMaze(x, y - 1))
            return true;
        sol[x][y] = 0;
        return false;
    }
    return false;
}

void printSolution()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << sol[i][j] << " ";
        cout << endl;
    }
}

int main()
{

    cout << endl;
    cout << "23P-0643" << endl;
    if (solveMaze(0, 0))
        printSolution();
    else
        cout << "No path found!" << endl;
    return 0;
}
