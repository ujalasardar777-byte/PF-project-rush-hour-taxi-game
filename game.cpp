// Team Members: 1)Ujala Wazir Ayesha Kanwal
// Student ID: 260201046
// Section: A
// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc.
#include<cstdlib>
#include <fstream>   // for reading/writing highscores.txt
using namespace std;
// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================

// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
int carX = 21;
int carY = 819;

// The player's score (increases as the game progresses).
int score = 0;
//taxi direction
int taxiDirection=0;// 0=up 1=down 2=left 3=right
// ---------- Extra game settings and state ----------
const int MAX_CARS = 10;          // most traffic cars allowed
const int MAX_OBSTACLES = 10;
const int MAX_PASSENGERS = 6;     // 5 waiting + 1 inside the taxi
const int GAME_TICKS = 1800;      // 3 minutes (timer ticks every 100 ms)
// 0 menu, 1 leaderboard, 2 choose taxi, 3 enter name, 4 playing, 5 game over
int gameState = 0;
bool isPaused = false;
int taxiType = 1;                 // 0 = red taxi, 1 = yellow taxi
float taxiYellow[3] = {1.0, 0.85, 0.0};
float taxiRed[3] = {0.9, 0.1, 0.1};
float* taxiBody = taxiYellow;     // colour used when drawing the taxi
string playerName = "";
int gameTicks = 0;                // how many timer ticks have passed
int lastTaxiMove = 0;
int lastHit = -10;
int lastHitX = -1;                // cell where the last collision happened
int lastHitY = -1;                // (a collision is counted only once)
int dropped = 0;                  // passengers dropped successfully
int carrying = -1;                // passenger inside the taxi (-1 = none)
int trafficInterval = 7;          // timer ticks between car moves (smaller = faster)
int targetWaiting = 3;            // 3 to 5 passengers waiting
string message = "";
int messageTicks = 0;
bool won = false;
// Dynamic arrays (created with new in allocateArrays)
int* obstacleX;
int* obstacleY;
int* obstacleType;                // 0 = tree, 1 = box
int obstacleCount = 0;
int* passengerX;
int* passengerY;
int* passengerState;              // 0 = free slot, 1 = waiting, 2 = in taxi
int* destX;
int* destY;
int* highScores;                  // top 5 scores
string* highNames;                // top 5 names
int* sideH;                       // used to detect overtaking
int* sideV;
// Colours used by the menus, panel and objects
float cWhite[3] = {1.0, 1.0, 1.0};
float cBlack[3] = {0.05, 0.05, 0.05};
float cGold[3] = {1.0, 0.8, 0.2};
float cGrey[3] = {0.7, 0.7, 0.75};
float cNavy[3] = {0.08, 0.1, 0.2};
float cPanel[3] = {0.1, 0.12, 0.22};
float cGreen[3] = {0.1, 0.8, 0.2};
float cLeaf[3] = {0.1, 0.55, 0.15};
float cBrown[3] = {0.45, 0.25, 0.1};
float cTan[3] = {0.85, 0.65, 0.35};
// Functions that are defined later but used earlier
bool obstacleAt(int x, int y);
bool trafficCarAt(int x, int y, int skip);
int passengerHere(int x, int y);
void setTrafficColor(int i);
bool movingLeft = true;
// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  You do NOT need to change this function.
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
// ============================================================
//  drawCar
void drawCar() {
    if (taxiDirection == 0 || taxiDirection == 1) {
        DrawRoundRect(carX - 12, carY - 17,
                      24, 34, taxiBody, 5);
        DrawRectangle(carX - 16, carY + 9, 5, 9, colors[BLACK]);
        DrawRectangle(carX + 11, carY + 9, 5, 9, colors[BLACK]);
        DrawRectangle(carX - 16, carY - 18, 5, 9, colors[BLACK]);
        DrawRectangle(carX + 11, carY - 18, 5, 9, colors[BLACK]);
        DrawRectangle(carX - 8, carY + 5, 16, 7, colors[BLACK]);
        DrawRectangle(carX - 8, carY - 12, 16, 7, colors[BLACK]); }
    else {
        // Horizontal taxi
        DrawRoundRect(carX - 17, carY - 12,
                      34, 24, taxiBody, 5);
        DrawRectangle(carX - 18, carY - 16, 9, 5, colors[BLACK]);
        DrawRectangle(carX + 9, carY - 16, 9, 5, colors[BLACK]);
        DrawRectangle(carX - 18, carY + 11, 9, 5, colors[BLACK]);
        DrawRectangle(carX + 9, carY + 11, 9, 5, colors[BLACK]);
        DrawRectangle(carX - 12, carY - 8, 7, 16, colors[BLACK]);
        DrawRectangle(carX + 5, carY - 8, 7, 16, colors[BLACK]);
    }
}
void moveDemoCar() {
    if (movingLeft) {
        carX -= 10;             // move left by 10 pixels
        if (carX < 100) {
            movingLeft = false; // reverse direction at the left edge
        }
    } else {
        carX += 10;             // move right by 10 pixels
        if (carX > 900) {
            movingLeft = true;  // reverse direction at the right edge
        }
    }
}
const int SIZE = 20;   // بورڈ 20 قطاریں اور 20 کالم
const int CELL = 42;   // ہر خانہ 40 pixel کا
int** board;           // بورڈ: ہر خانے میں 0 (سڑک) یا 1 (عمارت)

// fills a rectangle of the board with buildings (1)
void addBlock(int r1, int c1, int r2, int c2) {
    for (int r = r1; r <= r2; r++) {
        for (int c = c1; c <= c2; c++) {
            board[r][c] = 1;
        }
    }
}
void createBoard() {
    board = new int*[SIZE];
    for (int r = 0; r < SIZE; r++) {
        board[r] = new int[SIZE];
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = 0;               // everything starts as road
        }
    }

    // buildings: addBlock(top row, left col, bottom row, right col)
    addBlock(1, 2, 1, 4);
    addBlock(1, 9, 1, 17);
    addBlock(2, 17, 5, 17);
    addBlock(3, 7, 5, 7);
    addBlock(5, 5, 5, 6);
    addBlock(4, 2, 4, 3);
    addBlock(5, 3, 6, 3);
    addBlock(3, 13, 7, 13);
    addBlock(4, 14, 4, 16);
    addBlock(6, 9, 6, 9);
    addBlock(7, 6, 7, 8);
    addBlock(9, 5, 13, 5);
    addBlock(11, 2, 13, 3);
    addBlock(11, 7, 11, 10);
    addBlock(9, 10, 11, 10);
    addBlock(10, 12, 13, 12);
    addBlock(10, 13, 10, 16);
    addBlock(15, 8, 17, 8);
    addBlock(16, 16, 16, 17);
}

void drawBoard() {

    // White background of board
    glColor3f(1.0, 1.0, 1.0);

    glBegin(GL_QUADS);
    glVertex2i(0, 0);
    glVertex2i(SIZE * CELL, 0);
    glVertex2i(SIZE * CELL, SIZE * CELL);
    glVertex2i(0, SIZE * CELL);
    glEnd();

    // Draw only vertical lines
    glColor3f(0.65, 0.65, 0.65);
    glLineWidth(1.0);

    glBegin(GL_LINES);

    for (int c = 0; c <= SIZE; c++) {

        int x = c * CELL;

        glVertex2i(x, 0);
        glVertex2i(x, SIZE * CELL);
    }

    glEnd();

    // Draw black building blocks
    glColor3f(0.05, 0.05, 0.05);

    for (int r = 0; r < SIZE; r++) {

        for (int c = 0; c < SIZE; c++) {

            if (board[r][c] == 1) {

                int x = c * CELL;
                int y = (SIZE - 1 - r) * CELL;

                glBegin(GL_QUADS);

                glVertex2i(x, y);
                glVertex2i(x + CELL, y);
                glVertex2i(x + CELL, y + CELL);
                glVertex2i(x, y + CELL);

                glEnd();
            }
        }
    }
}
// Check whether the next position is a road
bool isRoad(int x, int y) {
    // Negative positions are outside the board
    if (x < 0 || y < 0) {
        return false;
    }
    int col = x / CELL;
    int row = SIZE - 1 - (y / CELL);

    if (row < 0 || row >= SIZE ||
        col < 0 || col >= SIZE) {
        return false;
    }

    if (board[row][col] == 1) {
        return false;
    }
    return true;
}
// Other moving cars
// Traffic cars: three parallel arrays (index i = car number i)
int* trafficX;               // x position of each car (dynamic array)
int* trafficY;               // y position of each car (dynamic array)
int* trafficDir;             // direction of each car (0 up, 1 down, 2 left, 3 right)
int trafficCount = 3;
int trafficTick = 0;
// Check whether a traffic car is already at this position
bool trafficCarAt(int x, int y, int skip) {
    for (int i = 0; i < trafficCount; i++) {
        if (i != skip &&
            trafficX[i] == x &&
            trafficY[i] == y) {
            return true;
        }
    }
    return false;
}
// Create three cars on random road cells
void createTrafficCars() {
    for (int i = 0; i < trafficCount; i++) {
        bool placed = false;
        while (!placed) {
            int col = rand() % SIZE;
            int row = rand() % SIZE;

            int x = col * CELL + CELL / 2;
            int y = (SIZE - 1 - row) * CELL + CELL / 2;
            if (isRoad(x, y) &&
                !(x == carX && y == carY) &&
                abs(x - carX) > CELL * 2 &&
                abs(y - carY) > CELL * 2 &&
                !obstacleAt(x, y) &&
                !trafficCarAt(x, y, i)) {
                trafficX[i] = x;
                trafficY[i] = y;
                trafficDir[i] = rand() % 4;
                placed = true;
            }
        }
    }
}
void drawTrafficCars() {
    for (int i = 0; i < trafficCount; i++) {
        int x = trafficX[i];
        int y = trafficY[i];
        // Different colors for traffic cars
        setTrafficColor(i);
        // Rotate car according to its direction
        float angle = 0;
        if (trafficDir[i] == 1)
            angle = 180;
        else if (trafficDir[i] == 2)
            angle = 90;
        else if (trafficDir[i] == 3)
            angle = -90;
        glPushMatrix();
        glTranslatef(x, y, 0);
        glRotatef(angle, 0, 0, 1);
        // Four black tyres
        glColor3f(0.05, 0.05, 0.05);
        glBegin(GL_QUADS);
        glVertex2f(-14, 9);
        glVertex2f(-10, 9);
        glVertex2f(-10, 15);
        glVertex2f(-14, 15);
        glVertex2f(10, 9);
        glVertex2f(14, 9);
        glVertex2f(14, 15);
        glVertex2f(10, 15);
        glVertex2f(-14, -15);
        glVertex2f(-10, -15);
        glVertex2f(-10, -9);
        glVertex2f(-14, -9);
        glVertex2f(10, -15);
        glVertex2f(14, -15);
        glVertex2f(14, -9);
        glVertex2f(10, -9);
        glEnd();
        // Main car body
        setTrafficColor(i);
        glBegin(GL_QUADS);
        glVertex2f(-10, -17);
        glVertex2f(10, -17);
        glVertex2f(10, 17);
        glVertex2f(-10, 17);
        glEnd();
        // Front windshield
        glColor3f(0.65, 0.85, 1.0);
        glBegin(GL_QUADS);
        glVertex2f(-7, 8);
        glVertex2f(7, 8);
        glVertex2f(7, 14);
        glVertex2f(-7, 14);
        glEnd();
        // Rear windshield
        glBegin(GL_QUADS);
        glVertex2f(-7, -14);
        glVertex2f(7, -14);
        glVertex2f(7, -8);
        glVertex2f(-7, -8);
        glEnd();
        // Front lights
        glColor3f(1.0, 1.0, 0.3);
        glBegin(GL_QUADS);
        glVertex2f(-8, 15);
        glVertex2f(-4, 15);
        glVertex2f(-4, 17);
        glVertex2f(-8, 17);
        glVertex2f(4, 15);
        glVertex2f(8, 15);
        glVertex2f(8, 17);
        glVertex2f(4, 17);
        glEnd();
        glPopMatrix();
    }
}
void moveTrafficCars() {
    for (int i = 0; i < trafficCount; i++) {
        if (rand() % 6 == 0) trafficDir[i] = rand() % 4;   // sometimes turn randomly
int dx = 0;
        int dy = 0;
        for (int attempt = 0; attempt < 4; attempt++) {
            int d = (trafficDir[i] + attempt) % 4;
            dx = 0;
            dy = 0;
            if (d == 0)
                dy = CELL;
            else if (d == 1)
                dy = -CELL;
            else if (d == 2)
                dx = -CELL;
            else if (d == 3)
                dx = CELL;
            int newX = trafficX[i] + dx;
            int newY = trafficY[i] + dy;
            if (isRoad(newX, newY) &&
                !obstacleAt(newX, newY) &&
                passengerHere(newX, newY) < 0 &&
                !trafficCarAt(newX, newY, i) &&
                !(newX == carX && newY == carY)) {
                trafficX[i] = newX;
                trafficY[i] = newY;
                trafficDir[i] = d;
                break;
            }
        }
    }
}
//  GAME LOGIC (menu, obstacles, passengers, scoring, timer,
//  leaderboard file). Everything below uses simple arrays,
//  pointers, dynamic memory and file handling.

// Allocate all dynamic arrays once, when the program starts
void allocateArrays() {
    obstacleX = new int[MAX_OBSTACLES];
    obstacleY = new int[MAX_OBSTACLES];
    obstacleType = new int[MAX_OBSTACLES];
    passengerX = new int[MAX_PASSENGERS];
    passengerY = new int[MAX_PASSENGERS];
    passengerState = new int[MAX_PASSENGERS];
    destX = new int[MAX_PASSENGERS];
    destY = new int[MAX_PASSENGERS];
    highScores = new int[5];
    highNames = new string[5];
    trafficX = new int[MAX_CARS];
    trafficY = new int[MAX_CARS];
    trafficDir = new int[MAX_CARS];
    sideH = new int[MAX_CARS];
    sideV = new int[MAX_CARS];
}
// Give all dynamic memory back before the program ends
void freeMemory() {
    for (int r = 0; r < SIZE; r++) {
        delete[] board[r];
    }
    delete[] board;
    delete[] obstacleX;
    delete[] obstacleY;
    delete[] obstacleType;
    delete[] passengerX;
    delete[] passengerY;
    delete[] passengerState;
    delete[] destX;
    delete[] destY;
    delete[] highScores;
    delete[] highNames;
    delete[] trafficX;
    delete[] trafficY;
    delete[] trafficDir;
    delete[] sideH;
    delete[] sideV;
}
// ---------- Leaderboard (file handling) ----------
// Read top 5 scores from highscores.txt (empty if file does not exist)
void loadHighScores() {
    for (int i = 0; i < 5; i++) {
        highScores[i] = 0;
        highNames[i] = "";
    }
    ifstream file("highscores.txt");
    if (!file) {         // file does not exist yet, so the leaderboard stays empty
        return;
    }
    for (int i = 0; i < 5; i++) {
        string name;
        int s;
        if (file >> name >> s) {
            highNames[i] = name;
            highScores[i] = s;
        }
        else {
            break;
        }
    }
    file.close();
}
// Write the 5 scores back to highscores.txt (overwrites the file)
void saveHighScores() {
    ofstream file("highscores.txt");
    if (!file) {
        cout << "Could not open highscores.txt" << endl;
        return;
    }
    for (int i = 0; i < 5; i++) {
        if (highScores[i] > 0) {
            file << highNames[i] << " " << highScores[i] << endl;
        }
    }
    file.close();
}
// If the score is high enough, remove the lowest and insert the new one
void updateLeaderboard() {
    for (int pos = 0; pos < 5; pos++) {
        if (score > highScores[pos]) {
            for (int j = 4; j > pos; j--) {        // shift lower scores down
                highScores[j] = highScores[j - 1];
                highNames[j] = highNames[j - 1];
            }
            highScores[pos] = score;
            highNames[pos] = playerName;
            saveHighScores();
            return;
        }
    }
}
// ---------- Helpers: what is on a cell? ----------
bool obstacleAt(int x, int y) {
    for (int i = 0; i < obstacleCount; i++) {
        if (obstacleX[i] == x && obstacleY[i] == y) {
            return true;
        }
    }
    return false;
}
// Returns the index of the waiting passenger at (x, y), or -1
int passengerHere(int x, int y) {
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (passengerState[i] == 1 && passengerX[i] == x && passengerY[i] == y) {
            return i;
        }
    }
    return -1;
}
int waitingCount() {
    int count = 0;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (passengerState[i] == 1) {
            count++;
        }
    }
    return count;
}
// Pick a random road cell. The result is stored through the pointers.
void randomRoadCell(int* px, int* py) {
    bool found = false;
    while (!found) {
        int col = rand() % SIZE;
        int row = rand() % SIZE;
        int x = col * CELL + CELL / 2;
        int y = (SIZE - 1 - row) * CELL + CELL / 2;
        if (isRoad(x, y)) {
            *px = x;
            *py = y;
            found = true;
        }
    }
}
// A free cell: road, with no obstacle, car, passenger or taxi on it
bool cellIsFree(int x, int y) {
    return isRoad(x, y) &&
           !obstacleAt(x, y) &&
           !trafficCarAt(x, y, -1) &&
           passengerHere(x, y) < 0 &&
           !(x == carX && y == carY);
}
// Different colours for the other cars (never red or yellow)
void setTrafficColor(int i) {
    int k = i % 6;
    if (k == 0)      glColor3f(0.0, 0.3, 1.0);    // blue
    else if (k == 1) glColor3f(0.0, 0.7, 0.2);    // green
    else if (k == 2) glColor3f(0.7, 0.2, 0.8);    // purple
    else if (k == 3) glColor3f(0.0, 0.75, 0.85);  // cyan
    else if (k == 4) glColor3f(0.45, 0.25, 0.1);  // brown
    else             glColor3f(0.45, 0.45, 0.5);  // grey
}
// ---------- Creating things on the board ----------
void createObstacles() {
    obstacleCount = 8;
    for (int i = 0; i < obstacleCount; i++) {
        bool placed = false;
        while (!placed) {
            int x, y;
            randomRoadCell(&x, &y);
            if (cellIsFree(x, y) &&
                (abs(x - carX) > CELL * 2 || abs(y - carY) > CELL * 2)) {
                obstacleX[i] = x;
                obstacleY[i] = y;
                obstacleType[i] = i % 2;      // 0 = tree, 1 = box
                placed = true;
            }
        }
    }
}
// Put one new passenger in a free slot
void spawnPassenger() {
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (passengerState[i] == 0) {
            int x, y;
            do {
                randomRoadCell(&x, &y);
            } while (!cellIsFree(x, y));
            passengerX[i] = x;
            passengerY[i] = y;
            passengerState[i] = 1;
            return;
        }
    }
}
// Keep the number of waiting passengers equal to targetWaiting (3 to 5)
void fillPassengers() {
    while (waitingCount() < targetWaiting) {
        spawnPassenger();
    }
}
// Add one more traffic car (called after every 2 drops)
void addTrafficCar() {
    if (trafficCount >= MAX_CARS) {
        return;
    }
    int x, y;
    do {
        randomRoadCell(&x, &y);
    } while (!cellIsFree(x, y) ||
             (abs(x - carX) <= CELL * 2 && abs(y - carY) <= CELL * 2));
    trafficX[trafficCount] = x;
    trafficY[trafficCount] = y;
    trafficDir[trafficCount] = rand() % 4;
    sideH[trafficCount] = 0;
    sideV[trafficCount] = 0;
    trafficCount++;
}
// Reset everything for a new game
void newGame() {
    isPaused = false;
    score = 0;
    gameTicks = 0;
    lastTaxiMove = 0;
    lastHit = -10;
    lastHitX = -1;
    lastHitY = -1;
    dropped = 0;
    carrying = -1;
    carX = 21;
    carY = 819;
    taxiDirection = 0;
    trafficInterval = 7;
    trafficTick = 0;
    message = "";
    messageTicks = 0;
    won = false;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengerState[i] = 0;
    }
    trafficCount = 0;                       // no cars yet, so obstacles can be placed
    createObstacles();
    trafficCount = 3;
    createTrafficCars();
    for (int i = 0; i < trafficCount; i++) {
        sideH[i] = 0;
        sideV[i] = 0;
    }
    targetWaiting = 3 + rand() % 3;          // 3, 4 or 5 passengers waiting
    fillPassengers();
    gameState = 4;
}
void endGame() {
    won = (score >= 100);
    updateLeaderboard();
    gameState = 5;
}
// ---------- Rules of the game ----------
void showMessage(string text) {
    message = text;
    messageTicks = 15;
}
// Lose points and show a message
void applyPenalty(int points, string text) {
    score = score - points;
    showMessage(text);
}
// Overtaking: the taxi passes a car (same lane or next to it)
void updateOvertake(bool giveScore) {
    for (int i = 0; i < trafficCount; i++) {
        int dx = carX - trafficX[i];
        int dy = carY - trafficY[i];

        // passing left/right
        if (abs(dy) <= CELL && abs(dx) <= CELL * 2) {
            if (dx != 0) {
                int side = (dx > 0) ? 1 : -1;
                if (giveScore && sideH[i] != 0 && side != sideH[i]) {
                    score++;
                    showMessage("Overtake +1");
                }
                sideH[i] = side;
            }
        }
        else {
            sideH[i] = 0;
        }
        // passing up/down
        if (abs(dx) <= CELL && abs(dy) <= CELL * 2) {
            if (dy != 0) {
                int side = (dy > 0) ? 1 : -1;
                if (giveScore && sideV[i] != 0 && side != sideV[i]) {
                    score++;
                    showMessage("Overtake +1");
                }
                sideV[i] = side;
            }
        }
        else {
            sideV[i] = 0;
        }
    }
}
// Move taxi only when the next cell is a road (and handle hits)
void moveTaxi(int dx, int dy, int direction) {
    if (gameState != 4 || isPaused) return;
    int delay = (taxiType == 1) ? 1 : 2;        // yellow is faster than red
    if (gameTicks - lastTaxiMove < delay) return;
    int newX = carX + dx;
    int newY = carY + dy;
    if (!isRoad(newX, newY)) {
        return;                                  // building: just blocked
    }
    // Is the next cell the same one we already hit? (then no new penalty)
    bool newHit = !(newX == lastHitX && newY == lastHitY);
    if (obstacleAt(newX, newY)) {
        if (newHit) {
            lastHitX = newX;
            lastHitY = newY;
            if (taxiType == 0) applyPenalty(2, "Hit obstacle -2");
            else               applyPenalty(4, "Hit obstacle -4");
        }
        return;
    }
    if (passengerHere(newX, newY) >= 0) {
        if (newHit) {
            lastHitX = newX;
            lastHitY = newY;
            applyPenalty(5, "Hit person -5");
        }
        return;
    }
    if (trafficCarAt(newX, newY, -1)) {
        if (newHit) {
            lastHitX = newX;
            lastHitY = newY;
            if (taxiType == 0) applyPenalty(3, "Hit car -3");
            else               applyPenalty(2, "Hit car -2");
        }
        return;
    }
    lastHitX = -1;                               // moved freely: forget old collision
    lastHitY = -1;
    carX = newX;
    carY = newY;
    taxiDirection = direction;
    lastTaxiMove = gameTicks;
    updateOvertake(true);
}
// Spacebar: pick up a passenger next to the taxi, or drop at the destination
void spacePressed() {
    if (gameState != 4 || isPaused) return;
    if (carrying < 0) {
        // look for a waiting passenger in a neighbouring cell
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (passengerState[i] == 1 &&
                abs(passengerX[i] - carX) + abs(passengerY[i] - carY) == CELL) {

                passengerState[i] = 2;           // now inside the taxi
                carrying = i;

                // random destination: road, no obstacle, not the pickup cell
                int x, y;
                do {
                    randomRoadCell(&x, &y);
                } while (obstacleAt(x, y) ||
                         passengerHere(x, y) >= 0 ||
                         (x == passengerX[i] && y == passengerY[i]));
                destX[i] = x;
                destY[i] = y;

                showMessage("Go to green");
                fillPassengers();                // keep 3 to 5 waiting
                return;
            }
        }
        showMessage("No one near");
    }
    else {
        if (carX == destX[carrying] && carY == destY[carrying]) {
            passengerState[carrying] = 0;
            carrying = -1;
            score = score + 10;
            dropped++;
            showMessage("Dropped! +10");

            if (dropped % 2 == 0) {              // every 2 drops: more cars, faster
                addTrafficCar();
                if (trafficInterval > 2) trafficInterval--;
            }
            fillPassengers();
        }
        else {
            showMessage("Wrong place");
        }
    }
}

// ---------- Drawing ----------

void drawObstacles() {
    for (int i = 0; i < obstacleCount; i++) {
        int x = obstacleX[i];
        int y = obstacleY[i];
        if (obstacleType[i] == 0) {                       // tree
            DrawRectangle(x - 3, y - 15, 6, 14, cBrown);
            DrawCircle(x, y + 4, 12, cLeaf);
        }
        else {                                            // box
            DrawRectangle(x - 14, y - 14, 28, 28, cTan);
            DrawLine(x - 14, y, x + 14, y, 2, cBrown);
            DrawLine(x, y - 14, x, y + 14, 2, cBrown);
        }
    }
}

void drawPassengers() {
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (passengerState[i] != 1) continue;       // only waiting passengers
        int x = passengerX[i];
        int y = passengerY[i];
        DrawCircle(x, y + 12, 5, cBlack);                    // head
        DrawLine(x, y + 7, x, y - 6, 3, cBlack);             // body
        DrawLine(x - 8, y + 2, x + 8, y + 2, 3, cBlack);     // arms
        DrawLine(x, y - 6, x - 7, y - 16, 3, cBlack);        // left leg
        DrawLine(x, y - 6, x + 7, y - 16, 3, cBlack);        // right leg
    }
}

// Highlight the destination in GREEN while a passenger is in the taxi
void drawDestination() {
    if (carrying >= 0) {
        DrawSquare(destX[carrying] - CELL / 2 + 2, destY[carrying] - CELL / 2 + 2,
                   CELL - 4, cGreen);
    }
}

void drawMenu() {
    DrawRectangle(0, 0, 1020, 840, cNavy);
    DrawString(430, 650, "RUSH HOUR", cGold);
    DrawString(380, 560, "1.  Play game", cWhite);
    DrawString(380, 510, "2.  View leaderboard", cWhite);
    DrawString(380, 460, "3.  Exit", cWhite);
    DrawString(380, 380, "Press the number of your choice", cGrey);
}

void drawLeaderboard() {
    DrawRectangle(0, 0, 1020, 840, cNavy);
    DrawString(400, 700, "TOP 5 SCORES", cGold);
    for (int i = 0; i < 5; i++) {
        string line = Num2Str(i + 1) + ".  ";
        if (highScores[i] > 0) {
            line = line + highNames[i] + "   " + Num2Str(highScores[i]);
        }
        else {
            line = line + "---";
        }
        DrawString(380, 620 - i * 50, line, cWhite);
    }
    DrawString(380, 300, "Press B to go back", cGrey);
}

void drawTaxiChoice() {
    DrawRectangle(0, 0, 1020, 840, cNavy);
    DrawString(380, 650, "CHOOSE YOUR TAXI", cGold);
    DrawString(380, 570, "R.  Red taxi (slower, car hit -3)", cWhite);
    DrawString(380, 520, "Y.  Yellow taxi (faster, obstacle hit -4)", cWhite);
    DrawString(380, 470, "A.  Choose randomly", cWhite);
}

void drawNameEntry() {
    DrawRectangle(0, 0, 1020, 840, cNavy);
    DrawString(380, 650, "ENTER YOUR NAME", cGold);
    DrawString(380, 570, playerName + "_", cWhite);
    DrawString(380, 480, "Type your name and press Enter", cGrey);
}

void drawPanel() {
    DrawRectangle(840, 0, 180, 840, cPanel);
    DrawString(850, 800, "RUSH HOUR", cGold);
    DrawString(850, 760, playerName, cWhite);
    if (taxiType == 0) DrawString(850, 730, "Red taxi", cWhite);
    else               DrawString(850, 730, "Yellow taxi", cWhite);

    DrawString(850, 670, "Score: " + Num2Str(score), cWhite);

    int secondsLeft = (GAME_TICKS - gameTicks) / 10;
    if (secondsLeft < 0) secondsLeft = 0;
    int minutes = secondsLeft / 60;
    int seconds = secondsLeft % 60;
    string secText = Num2Str(seconds);
    if (seconds < 10) secText = "0" + secText;
    DrawString(850, 630, "Time: " + Num2Str(minutes) + ":" + secText, cWhite);

    DrawString(850, 590, "Drops: " + Num2Str(dropped), cWhite);
    DrawString(850, 550, "Cars: " + Num2Str(trafficCount), cWhite);
    DrawString(850, 510, "Waiting: " + Num2Str(waitingCount()), cWhite);
    if (carrying >= 0) DrawString(850, 470, "On board", cGreen);

    if (messageTicks > 0) DrawString(850, 400, message, cGold);

    DrawString(850, 120, "Arrows: move", cGrey);
    DrawString(850, 90, "Space: pick/drop", cGrey);
    DrawString(850, 60, "Esc: quit", cGrey);
}

void drawGameOver() {
    DrawRectangle(190, 300, 460, 240, cPanel);
    if (won) DrawString(330, 490, "YOU WIN!", cGreen);
    else     DrawString(320, 490, "YOU LOSE", cGold);
    DrawString(280, 440, "Time is up", cWhite);
    DrawString(280, 400, "Final score: " + Num2Str(score), cWhite);
    DrawString(280, 350, "Press M for the menu", cGrey);
}


void GameDisplay() {

    // --- Set background color (Red, Green, Blue, Alpha) ---
    // All values are between 0.0 (dark) and 1.0 (bright).
    glClearColor(0.75, 0.75, 0.75, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    // Which screen are we on?
    if (gameState == 0)      drawMenu();
    else if (gameState == 1) drawLeaderboard();
    else if (gameState == 2) drawTaxiChoice();
    else if (gameState == 3) drawNameEntry();
    else {
        drawBoard();
        drawObstacles();
        drawDestination();
        drawPassengers();
        drawTrafficCars();
        drawCar();
        drawPanel();
        if (isPaused && gameState == 4) {
            DrawRectangle(330, 365, 300, 100, cPanel);
            DrawString(435, 410, "PAUSED", cGold);
            DrawString(365, 380, "Press P to resume", cWhite);
        }
        if (gameState == 5) drawGameOver();
    }

    // Show everything on screen (do not remove this line)
    glutSwapBuffers();
}

// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void NonPrintableKeys(int key, int x, int y) {

    if (key == GLUT_KEY_LEFT) {
        moveTaxi(-CELL, 0, 2);
    }
    else if (key == GLUT_KEY_RIGHT) {
        moveTaxi(CELL, 0, 3);
    }
    else if (key == GLUT_KEY_UP) {
        moveTaxi(0, CELL, 0);
    }
    else if (key == GLUT_KEY_DOWN) {
        moveTaxi(0, -CELL, 1);
    }

    glutPostRedisplay();    // redraw the screen after the key press
}

// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {

    // Press Escape (ASCII 27) to close the game
    if (key == 27) {
        freeMemory();
        exit(0);
    }

    if (gameState == 0) {                          // main menu
        if (key == '1') gameState = 2;
        else if (key == '2') gameState = 1;
        else if (key == '3') { freeMemory(); exit(0); }
    }
    else if (gameState == 1) {                     // leaderboard
        if (key == 'b' || key == 'B') gameState = 0;
    }
    else if (gameState == 2) {                     // choose taxi colour
        bool chosen = false;
        if (key == 'r' || key == 'R') { taxiType = 0; chosen = true; }
        else if (key == 'y' || key == 'Y') { taxiType = 1; chosen = true; }
        else if (key == 'a' || key == 'A') { taxiType = rand() % 2; chosen = true; }
        if (chosen) {
            if (taxiType == 0) taxiBody = taxiRed;
            else               taxiBody = taxiYellow;
            playerName = "";
            gameState = 3;
        }
    }
    else if (gameState == 3) {                     // type the name
        if (key == 13 && playerName.length() > 0) {        // Enter
            newGame();
        }
        else if (key == 8 && playerName.length() > 0) {    // Backspace
            playerName.erase(playerName.length() - 1);
        }
        else if (key == ' ' && playerName.length() > 0 && playerName.length() < 12) {
            playerName = playerName + "_";                 // no spaces in the file
        }
        else if (((key >= 'a' && key <= 'z') || (key >= 'A' && key <= 'Z') ||
                  (key >= '0' && key <= '9')) && playerName.length() < 12) {
            playerName = playerName + (char)key;
        }
    }
    else if (gameState == 4) {                     // playing
        if (key == 'p' || key == 'P') {
            isPaused = !isPaused;
        }
        else if (key == ' ' && !isPaused) {
            spacePressed();
        }
    }
    else if (gameState == 5) {                     // game over
        if (key == 'm' || key == 'M') gameState = 0;
    }

    glutPostRedisplay();    // redraw the screen after the key press
}

// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) {

    if (gameState == 4 && !isPaused) {
        gameTicks++;                       // one tick = 0.1 second

        trafficTick++;
        if (trafficTick >= trafficInterval) {
            moveTrafficCars();
            updateOvertake(false);
            trafficTick = 0;
        }

        if (messageTicks > 0) messageTicks--;

        if (gameTicks >= GAME_TICKS) {     // 3 minutes are over
            endGame();
        }
    }

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick
}

// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}
// ============================================================
//  main
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {
    int windowWidth  = 1020;
    int windowHeight = 840;
    InitRandomizer();                              // seed the random number generator
createBoard();
allocateArrays();
loadHighScores();
    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system
    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);            // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)
    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    glutMainLoop();
    return 0;
}
