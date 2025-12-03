#include <iostream>
#include <vector>
#include <utility>
#include <string>
using namespace std;

const int MAX_COLS = 50;

bool isValid(int x, int y, int rows, int cols){
    return (x >= 0 && x < rows && y >= 0 && y < cols);
}

bool solveMaze(
    char maze[][MAX_COLS], int rows, int cols,
    int x, int y, vector<pair<int, int>> &path, int &deadEnds){
        if (!isValid(x, y, rows, cols))
        return false;
    if (maze[x][y] == 'E'){
        path.push_back({x, y});
        return true;
    }

    if (maze[x][y] == '#' || maze[x][y] == '*')
        return false;
    char original = maze[x][y];
    if (maze[x][y] != 'S')
        maze[x][y] = '*';
    path.push_back({x, y});
    int drow[4] = {-1, 1, 0, 0};
    int dcol[4] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++){
        int nextrow = x + drow[i];
        int nextcol = y + dcol[i];
        if (solveMaze(maze, rows, cols, nextrow, nextcol, path, deadEnds))
            return true;
    }

    deadEnds++;
    path.pop_back();

    if (original == '.')
        maze[x][y] = '.';
    return false; 
}

void printMaze(char maze[][MAX_COLS], int rows, int cols){
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++)
            cout << maze[i][j];
        cout << endl;
    }
}

int main(){
    int rows, cols;
    cout << "Enter maze dimensions (rows cols): ";

    if (!(cin >> rows >> cols)){
        cout << "invalid input! dimensions must be numbers." << endl;
        return 0;
    }

    if (rows <= 0 || cols <= 0 || rows > 50 || cols > 50){
        cout << "invalid maze size. must be between 1 and 50." << endl;
        return 0;
    }

    cin.ignore();

    char maze[50][MAX_COLS];
    int startrow = -1, startcol = -1;
    int exitrow = -1, exitcol = -1;

    int startCount = 0, exitCount = 0;
    cout << "Enter maze row by row (# for walls, . for path, S for start, E for exit):" << endl;

    for (int i = 0; i < rows; i++){
        string row;
        while (true){
            cout << "Row " << i + 1 << ": ";
            getline(cin, row);
            if (row.size() != (size_t)cols){
                cout << "error: row must contain exactly " << cols << " characters." << endl;
                continue;
            }
            bool valid = true;

            for (char c : row){
                if (c != '#' && c != '.' && c != 'S' && c != 'E'){
                    cout << "invalid character detected! use only # . S E" << endl;
                    valid = false;
                    break;
                }
            }
            if (!valid)
                continue;
            break;
        }

        for (int j = 0; j < cols; j++){
            maze[i][j] = row[j];

            if (row[j] == 'S'){
                startCount++;
                startrow = i;
                startcol = j;
            }
            if (row[j] == 'E'){
                exitCount++;
                exitrow = i;
                exitcol = j;
            }
        }
    }

    if (startCount == 0){
        cout << "error: no start 'S' found." << endl;
        return 0;
    }
    if (startCount > 1){
        cout << "error: multiple start positions detected." << endl;
        return 0;
    }
    if (exitCount == 0){
        cout << "error: no exit 'E' found." << endl;
        return 0;
    }
    if (exitCount > 1){
        cout << "error: multiple exit positions detected." << endl;
        return 0;
    }

    cout << endl
         << "solving maze ..." << endl;

    vector<pair<int, int>> path;
    int deadEnds = 0;
    bool solved = solveMaze(maze, rows, cols, startrow, startcol, path, deadEnds);

    if (solved){
        cout << "solution found!" << endl;
        cout << "path length: " << path.size() << endl
             << endl;
        maze[startrow][startcol] = 'S';
        maze[exitrow][exitcol] = 'E';
        cout << "final maze with solution path:" << endl;
        printMaze(maze, rows, cols);
        cout << endl;
        cout << "path coordinates:" << endl;

        for (int i = 0; i < path.size(); i++){
            cout << "(" << path[i].first << "," << path[i].second << ")";
            if (i != path.size() - 1)
                cout << " -> ";
        }
        cout << endl;
    }

    else{
        cout << "no solution exists." << endl;
        cout << "explored maze:" << endl;
        maze[startrow][startcol] = 'S';
        maze[exitrow][exitcol] = 'E';
        printMaze(maze, rows, cols);
        cout << "dead ends encountered: " << deadEnds << endl;
    }

    return 0;
}
