#include <iostream>
#include <queue>
#include <cstring>

using namespace std;

const int ROWS = 5, COLS = 8;

int shortestEscape(const char maze[ROWS][COLS + 1],
    int sr, int sc, int er, int ec,
    int dist[ROWS][COLS],
    int parentR[ROWS][COLS], int parentC[ROWS][COLS]) 
{

    for (int r = 0; r < ROWS; ++r) 
    {
        for (int c = 0; c < COLS; ++c)
        {
            dist[r][c] = -1;
            parentR[r][c] = -1;
            parentC[r][c] = -1;
        }
    }

    queue<int> qR, qC;

    dist[sr][sc] = 0;
    qR.push(sr);
    qC.push(sc);

    int dR[4] = { -1, 1, 0, 0 };
    int dC[4] = { 0, 0, -1, 1 };

    while (!qR.empty())
    {
        int r = qR.front(); qR.pop();
        int c = qC.front(); qC.pop();

        for (int i = 0; i < 4; ++i) 
        {
            int nr = r + dR[i];
            int nc = c + dC[i];

            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) 
            {
                continue;
            }

            if (maze[nr][nc] == '#' || dist[nr][nc] != -1) 
            {
                continue;
            }

            dist[nr][nc] = dist[r][c] + 1;
            parentR[nr][nc] = r;
            parentC[nr][nc] = c;
            qR.push(nr);
            qC.push(nc);
        }
    }

    return dist[er][ec];
}

void markRoute(char maze[ROWS][COLS + 1],
    int sr, int sc, int er, int ec,
    const int parentR[ROWS][COLS], const int parentC[ROWS][COLS]) 
{
    int currR = parentR[er][ec];
    int currC = parentC[er][ec];

    while (currR != -1 && currC != -1 && !(currR == sr && currC == sc)) 
    {
        maze[currR][currC] = '*';
        int nextR = parentR[currR][currC];
        int nextC = parentC[currR][currC];
        currR = nextR;
        currC = nextC;
    }

    for (int r = 0; r < ROWS; ++r) 
    {
        cout << maze[r] << endl;
    }
}

int main()
{
    const char initialMaze[ROWS][COLS + 1] = 
    {
        "S..#....",
        ".#.#.##.",
        ".#..#...",
        ".##...#E",
        "....#..."
    };

    char maze[ROWS][COLS + 1];
    int dist[ROWS][COLS];
    int parentR[ROWS][COLS];
    int parentC[ROWS][COLS];

    int sr = 0, sc = 0;
    int er = 3, ec = 7;

    memcpy(maze, initialMaze, sizeof(initialMaze));
    int moves = shortestEscape(maze, sr, sc, er, ec, dist, parentR, parentC);
    cout << moves << endl;
    if (moves == -1) 
    {
        cout << "No way out" << endl;
    }
    else 
    {
        markRoute(maze, sr, sc, er, ec, parentR, parentC);
    }
    cout << endl;

    memcpy(maze, initialMaze, sizeof(initialMaze));
    maze[2][4] = '.';
    moves = shortestEscape(maze, sr, sc, er, ec, dist, parentR, parentC);
    cout << moves << endl;
    if (moves == -1)
    {
        cout << "No way out" << endl;
    }
    else 
    {
        markRoute(maze, sr, sc, er, ec, parentR, parentC);
    }
    cout << endl;

    memcpy(maze, initialMaze, sizeof(initialMaze));
    maze[2][1] = '#';
    moves = shortestEscape(maze, sr, sc, er, ec, dist, parentR, parentC);
    cout << moves << endl;
    if (moves == -1) 
    {
        cout << "No way out" << endl;
    }
    else
    {
        markRoute(maze, sr, sc, er, ec, parentR, parentC);
    }

    return 0;
}
