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
int taxiDirection=0;
//0=up
//1=down
//2=left
//3=right

// Controls which direction the demo car is moving.
// true  -> moving left
// false -> moving right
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
//
//  Draws the player's car as a white square at (carX, carY).
//  To change the car's appearance, modify what's inside here.
// ============================================================
void drawCar() {

    if (taxiDirection == 0 || taxiDirection == 1) {

        // Vertical taxi
        DrawRoundRect(carX - 12, carY - 17,
                      24, 34, colors[YELLOW], 5);

        DrawRectangle(carX - 16, carY + 9, 5, 9, colors[BLACK]);
        DrawRectangle(carX + 11, carY + 9, 5, 9, colors[BLACK]);
        DrawRectangle(carX - 16, carY - 18, 5, 9, colors[BLACK]);
        DrawRectangle(carX + 11, carY - 18, 5, 9, colors[BLACK]);

        DrawRectangle(carX - 8, carY + 5, 16, 7, colors[BLACK]);
        DrawRectangle(carX - 8, carY - 12, 16, 7, colors[BLACK]);
    }
    else {

        // Horizontal taxi
        DrawRoundRect(carX - 17, carY - 12,
                      34, 24, colors[YELLOW], 5);

        DrawRectangle(carX - 18, carY - 16, 9, 5, colors[BLACK]);
        DrawRectangle(carX + 9, carY - 16, 9, 5, colors[BLACK]);
        DrawRectangle(carX - 18, carY + 11, 9, 5, colors[BLACK]);
        DrawRectangle(carX + 9, carY + 11, 9, 5, colors[BLACK]);

        DrawRectangle(carX - 12, carY - 8, 7, 16, colors[BLACK]);
        DrawRectangle(carX + 5, carY - 8, 7, 16, colors[BLACK]);
    }
}

// ============================================================
//  moveDemoCar
//
//  Automatically bounces the car left and right across the
//  screen to demonstrate the Timer function.
//  This is just an example – you can replace it with your
//  own movement logic.
// ============================================================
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

// Move taxi only when the next cell is a road
void moveTaxi(int dx, int dy, int direction) {

    int newX = carX + dx;
    int newY = carY + dy;

    if (isRoad(newX, newY)) {
        carX = newX;
        carY = newY;
        taxiDirection = direction;
    }
}
// Other moving cars
struct TrafficCar {
    int x;
    int y;
    int direction;
};

TrafficCar trafficCars[3];
int trafficCount = 3;
int trafficTick = 0;

// Check whether a traffic car is already at this position
bool trafficCarAt(int x, int y, int skip) {
    for (int i = 0; i < trafficCount; i++) {
        if (i != skip &&
            trafficCars[i].x == x &&
            trafficCars[i].y == y) {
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
                !trafficCarAt(x, y, i)) {

                trafficCars[i].x = x;
                trafficCars[i].y = y;
                trafficCars[i].direction = rand() % 4;
                placed = true;
            }
        }
    }
}

// Draw the other cars in different colors

// ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
//  To add new objects, call drawing functions from util.h here.
// ==============================
void drawTrafficCars() {

    for (int i = 0; i < trafficCount; i++) {

        int x = trafficCars[i].x;
        int y = trafficCars[i].y;

        // Different colors for traffic cars
        if (i == 0)
            glColor3f(0.0, 0.3, 1.0);      // Blue
        else if (i == 1)
            glColor3f(0.0, 0.7, 0.2);      // Green
        else
            glColor3f(0.7, 0.2, 0.8);      // Purple

        // Rotate car according to its direction
        float angle = 0;

        if (trafficCars[i].direction == 1)
            angle = 180;
        else if (trafficCars[i].direction == 2)
            angle = 90;
        else if (trafficCars[i].direction == 3)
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
        if (i == 0)
            glColor3f(0.0, 0.3, 1.0);
        else if (i == 1)
            glColor3f(0.0, 0.7, 0.2);
        else
            glColor3f(0.7, 0.2, 0.8);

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

        int dx = 0;
        int dy = 0;

        for (int attempt = 0; attempt < 4; attempt++) {

            int d = (trafficCars[i].direction + attempt) % 4;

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

            int newX = trafficCars[i].x + dx;
            int newY = trafficCars[i].y + dy;

            if (isRoad(newX, newY) &&
                !trafficCarAt(newX, newY, i) &&
                !(newX == carX && newY == carY)) {

                trafficCars[i].x = newX;
                trafficCars[i].y = newY;
                trafficCars[i].direction = d;

                break;
            }
        }
    }
}
void GameDisplay() {

    // --- Set background color (Red, Green, Blue, Alpha) ---
    // All values are between 0.0 (dark) and 1.0 (bright).
    // Currently set to solid black.
    glClearColor(0.75, 0.75, 0.75, 1.0);
    glClear(GL_COLOR_BUFFER_BIT); 
drawBoard();
drawTrafficCars();
drawCar();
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
       moveTaxi(-CELL,0,2);
    }
    else if (key == GLUT_KEY_RIGHT) {
       
        moveTaxi(CELL,0,3);
    }
    else if (key == GLUT_KEY_UP) {
       moveTaxi(0,CELL,0);
    }
    else if (key == GLUT_KEY_DOWN) {
      moveTaxi(0,-CELL,1);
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
        exit(0);
    }

    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B') {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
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

    // Move the demo car back and forth automatically
 //   moveDemoCar();
trafficTick++;

if (trafficTick >= 5) {
    moveTrafficCars();
    trafficTick = 0;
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
//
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
createTrafficCars();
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
