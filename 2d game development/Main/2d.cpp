// NOVA STRIKE - Terminal Edition
// Developed by: Vidushi Tripathi, Shubhi Singh, Yana Singh
// Under the guidance of: Prof. Satyam Kumar
// -----------------------------------------------------------
// Description:
// A classic ASCII-based arcade shooter built entirely in C++.
// Player controls a spaceship (^), shoots enemies (V), and
// avoids collision. Built for cross-platform console play.
// -----------------------------------------------------------

#include <iostream>
#include <vector>
#include <thread>      // ✅ REQUIRED for std::this_thread
#include <chrono>      // ✅ REQUIRED for std::chrono::milliseconds
#include <cstdlib>
#include <ctime>
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#endif

using namespace std;

// ---------------- CONSTANTS -----------------
const int WIDTH = 40;
const int HEIGHT = 20;
const int MAX_BULLETS = 10;
const int MAX_ENEMIES = 5;
const int FRAME_DELAY_MS = 100;  // 10 FPS
const int ENEMY_SPAWN_INTERVAL = 30; // every 3 sec

// ---------------- INPUT HANDLING -----------------
#ifdef _WIN32
bool kbhit_noblock() { return _kbhit(); }
char getch_noblock() { return _getch(); }
void clear_screen() { system("cls"); }
#else
int kbhit_noblock() {
    timeval tv = {0L, 0L};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
}
char getch_noblock() {
    char c;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    read(STDIN_FILENO, &c, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
}
void clear_screen() { system("clear"); }
#endif

// ---------------- STRUCTURES -----------------
struct Entity {
    int x, y;
    bool active;
    char icon;
};

struct Player {
    int x, y;
    char icon;
};

// ---------------- GAME CLASS -----------------
class NovaStrike {
private:
    Player player;
    vector<Entity> bullets;
    vector<Entity> enemies;
    int frameCount;
    int score;
    bool gameOver;

public:
    NovaStrike() {
        srand(time(0));
        player = { WIDTH / 2, HEIGHT - 2, '^' };
        bullets.resize(MAX_BULLETS, {0, 0, false, '|'});
        enemies.resize(MAX_ENEMIES, {0, 0, false, 'V'});
        frameCount = 0;
        score = 0;
        gameOver = false;
    }

   void run() {
    while (!gameOver) {
        handleInput();
        update();
        render();
       #ifdef _WIN32
    Sleep(FRAME_DELAY_MS);
#else
    usleep(FRAME_DELAY_MS * 1000);
#endif


    }
    renderGameOver();
}


private:
    void handleInput() {
        if (kbhit_noblock()) {
            char ch = getch_noblock();
            if (ch == 'a' || ch == 'A' || ch == 75) moveLeft();
            else if (ch == 'd' || ch == 'D' || ch == 77) moveRight();
            else if (ch == ' ') shoot();
            else if (ch == 'q' || ch == 'Q') gameOver = true;
        }
    }

    void moveLeft() {
        if (player.x > 1) player.x--;
    }

    void moveRight() {
        if (player.x < WIDTH - 2) player.x++;
    }

    void shoot() {
        for (auto &b : bullets) {
            if (!b.active) {
                b.x = player.x;
                b.y = player.y - 1;
                b.active = true;
                break;
            }
        }
    }

    void spawnEnemy() {
        for (auto &e : enemies) {
            if (!e.active) {
                e.x = rand() % (WIDTH - 2) + 1;
                e.y = 1;
                e.active = true;
                break;
            }
        }
    }

    void update() {
        // Bullet movement
        for (auto &b : bullets) {
            if (b.active) {
                b.y--;
                if (b.y <= 0) b.active = false;
            }
        }

        // Enemy movement
        for (auto &e : enemies) {
            if (e.active) {
                e.y++;
                if (e.y >= HEIGHT - 1) e.active = false;
            }
        }

        // Collision detection
        for (auto &b : bullets) {
            if (!b.active) continue;
            for (auto &e : enemies) {
                if (e.active && b.x == e.x && b.y == e.y) {
                    b.active = false;
                    e.active = false;
                    score += 10;
                }
            }
        }

        // Enemy-player collision
        for (auto &e : enemies) {
            if (e.active && e.y == player.y && abs(e.x - player.x) <= 1) {
                gameOver = true;
                return;
            }
        }

        // Spawn new enemy every few frames
        frameCount++;
        if (frameCount % ENEMY_SPAWN_INTERVAL == 0) spawnEnemy();
    }

    void render() {
        vector<string> grid(HEIGHT, string(WIDTH, ' '));

        // Draw borders
        for (int i = 0; i < WIDTH; i++) {
            grid[0][i] = '-';
            grid[HEIGHT - 1][i] = '-';
        }
        for (int i = 0; i < HEIGHT; i++) {
            grid[i][0] = '|';
            grid[i][WIDTH - 1] = '|';
        }
        grid[0][0] = grid[0][WIDTH - 1] = grid[HEIGHT - 1][0] = grid[HEIGHT - 1][WIDTH - 1] = '+';

        // Draw entities
        grid[player.y][player.x] = player.icon;
        for (auto &b : bullets) if (b.active) grid[b.y][b.x] = b.icon;
        for (auto &e : enemies) if (e.active) grid[e.y][e.x] = e.icon;

        // Render to screen
        clear_screen();
        for (auto &row : grid) cout << row << "\n";
        cout << "\nScore: " << score << "   |   Press Q to Quit" << endl;
    }

    void renderGameOver() {
        clear_screen();
        cout << "\n\n********** GAME OVER **********\n";
        cout << "Final Score: " << score << "\n";
        cout << "Thanks for playing NOVA STRIKE!\n";
        cout << "*\n";
    }
};

// ---------------- MAIN FUNCTION -----------------
int main() {
    cout << "========================================\n";
    cout << "        NOVA STRIKE (C++ TERMINAL)       \n";
    cout << "========================================\n";
    cout << "Controls: A/D or ←/→ to Move | SPACE to Shoot | Q to Quit\n";
    cout << "Press any key to start...\n";
#ifdef _WIN32
    _getch();
#else
    getchar();
#endif
    NovaStrike game;
    game.run();
    return 0;
}