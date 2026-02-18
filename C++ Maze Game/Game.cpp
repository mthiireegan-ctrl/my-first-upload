#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>      // For _getch() - Windows
#include <windows.h>    // For Sleep() and cursor hiding - Windows
#include <algorithm>    // for std::shuffle
#include <random>       // for std::mt19937 + random_device

using namespace std;

// Good random engine - created once, reused for better randomness
static mt19937 rng{random_device{}()};

const int HEIGHT = 15;
const int WIDTH = 25;

enum Cell { WALL = '#', PATH = ' ', PLAYER = '☺', END = 'E' };

void hideCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void clearScreen() {
    system("cls");  // Windows only
    // For Linux/Mac → system("clear");
}

void printMaze(const vector<vector<char>>& maze, int px, int py) {
    clearScreen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == px && y == py) {
                cout << PLAYER;
            } else {
                cout << maze[y][x];
            }
        }
        cout << '\n';
    }
    cout << "\n  Use WASD or arrow keys to move   (Q to quit)\n";
}

// Recursive backtracking maze generation
void generateMaze(vector<vector<char>>& maze, int x, int y) {
    maze[y][x] = PATH;

    // Directions: up, right, down, left (step of 2 to keep walls)
    vector<pair<int, int>> dirs = {{-2,0}, {0,2}, {2,0}, {0,-2}};
    
    // Modern, high-quality shuffle
    shuffle(dirs.begin(), dirs.end(), rng);

    for (auto [dx, dy] : dirs) {
        int nx = x + dx;
        int ny = y + dy;

        if (nx >= 1 && nx < WIDTH-1 && ny >= 1 && ny < HEIGHT-1 && maze[ny][nx] == WALL) {
            // Carve path between cells
            maze[y + dy/2][x + dx/2] = PATH;
            generateMaze(maze, nx, ny);
        }
    }
}

int main() {
    hideCursor();

    vector<vector<char>> maze(HEIGHT, vector<char>(WIDTH, WALL));

    // Create solid border
    for (int y = 0; y < HEIGHT; y++) {
        maze[y][0] = maze[y][WIDTH-1] = WALL;
    }
    for (int x = 0; x < WIDTH; x++) {
        maze[0][x] = maze[HEIGHT-1][x] = WALL;
    }

    // Start generation from a random odd position inside the maze
    int startX = 1 + (rand() % ((WIDTH-2)/2)) * 2;
    int startY = 1 + (rand() % ((HEIGHT-2)/2)) * 2;
    generateMaze(maze, startX, startY);

    // Place end point in bottom-right corner
    int endX = WIDTH - 2;
    int endY = HEIGHT - 2;
    maze[endY][endX] = END;

    // Ensure there's at least one path to the end (simple fix)
    if (maze[endY][endX-1] == WALL && maze[endY-1][endX] == WALL) {
        maze[endY][endX-1] = PATH;
    }

    // Player starting position (top-left-ish)
    int px = 1, py = 1;
    maze[py][px] = PATH;  // Make sure start is path

    char input;
    bool playing = true;

    while (playing) {
        printMaze(maze, px, py);

        // Win condition
        if (px == endX && py == endY) {
            clearScreen();
            cout << "\n\n";
            cout << "  ╔════════════════════════════╗\n";
            cout << "  ║     CONGRATULATIONS!       ║\n";
            cout << "  ║       YOU ESCAPED!         ║\n";
            cout << "  ╚════════════════════════════╝\n\n";
            cout << "  Press any key to exit...\n";
            _getch();
            break;
        }

        input = _getch();

        int newX = px, newY = py;

        // Handle both WASD and arrow keys
        switch (input) {
            case 'w': case 'W': case 72: newY--; break;   // Up
            case 's': case 'S': case 80: newY++; break;   // Down
            case 'a': case 'A': case 75: newX--; break;   // Left
            case 'd': case 'D': case 77: newX++; break;   // Right
            case 'q': case 'Q': playing = false; break;
        }

        // Check if new position is valid (inside bounds + not wall)
        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
            if (maze[newY][newX] != WALL) {
                px = newX;
                py = newY;
            }
        }
    }

    cout << "\nThanks for playing!\n";
    return 0;
}