
/*
    Institute of Space Technology, Islamabad
    Department of Computing

    Course: Programming Fundamentals (CS07)
    Semester: Fall 2026
    Project: Rush Hour

    Group Members:

    1. Name: Sohaib Qayyum
       Registration No: 260201061

    2. Name: Maaz Khan
       Registration No: 260201104

    Section: CS 07 B
*/
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc.
#include <cstdlib>   // for rand()
using namespace std;


// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================


// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
int carX = 400;
int carY = 400;
// ==================== update global variable (maaz-dev) ====================
const int ROWS = 20;
const int COLS = 20;
const int CELL_SIZE = 40;

int taxiRow = 0;   // Top row (0 to 19)
int taxiCol = 0;   // Left column (0 to 19)

//Passenger var by sohaib
int passengerRow = 0;
int passengerCol = 0;
bool passengerActive = false;




int destRow = 0;
int destCol = 0;
bool destActive = false;

float taxiYellow[3] = {1.0f, 1.0f, 0.0f};
float taxiRed[3]    = {1.0f, 0.0f, 0.0f};
float* taxiColor    = taxiYellow;
// ===================== global varialble END =====================
// ==================== MAAZ WEEK 2 day-1: PASSENGER & DESTINATION ====================
bool hasPassenger = false;   
int destRow = 0;             
int destCol = 0;  
int timeLeft = 180;        
int timerTicks = 0;         
bool gameOver = false;               
// ===================== MAAZ (maaz-dev) =====================
// The player's score (increases as the game progresses).
int score = 0;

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
// we use another function instead of this void drawCar() {
//     // DrawSquare(carX, carY, 20, colors[WHITE]);
// }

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


// ======================Sohaib======================================


   // Adding Function for board!!!
    //  BOARD FUNCTIONS (Sohaib)

    // Creates the 20x20 board in memory and sets every cell to 0 (road).
    int** createBoard() {
      int** board = new int*[ROWS];          // layer 1: ROWS row pointers

    for (int r = 0; r < ROWS; r++) {
        board[r] = new int[COLS];          // layer 2: one row of COLS ints

        for (int c = 0; c < COLS; c++) {
            board[r][c] = 0;               // 0 = road
        }
    }
    return board;
}
//  BOARD FUNCTIONS (Sohaib)

// Frees the board from memory: rows first, then the row-pointer array.
void deleteBoard(int** board) {

    for (int r = 0; r < ROWS; r++) {
        delete[] board[r];      // frees row r (made with new int[COLS])
    }
    delete[] board;             // frees the row pointers (made with new int*[ROWS])
}

int** board = NULL;


// Board 20 x 20 == 400 cells in the board By ===Sohaib===
// Converts a column number to the x position (left edge) of that cell.
int cellX(int col) {
    return col * CELL_SIZE;
}

// Converts a row number to the y position (bottom edge) of that cell.
// Row 0 is the TOP of the board, but y = 0 is the BOTTOM of the window,
// so the row number is flipped.
int cellY(int row) {
    return (ROWS - 1 - row) * CELL_SIZE;
}

// Taxi By Sohaib

// Draws the taxi inside its cell: a body and two wheels.
 void drawTaxi() {
    int x = cellX(taxiCol);     // left edge of the taxi's cell
    int y = cellY(taxiRow);     // bottom edge of the taxi's cell

    DrawRectangle(x + 4, y + 10, 32, 18, taxiColor);    // body

    DrawCircle(x + 12, y + 10, 5, colors[BLACK]);       // left wheel
    DrawCircle(x + 28, y + 10, 5, colors[BLACK]);       // right wheel
 }
// Marks every cell from (rowStart, colStart) to (rowEnd, colEnd) as a building (1).
void placeBlock(int** board, int rowStart, int colStart, int rowEnd, int colEnd) {
    for (int r = rowStart; r <= rowEnd; r++) {
        for (int c = colStart; c <= colEnd; c++) {
            board[r][c] = 1;
        }
    }
}

// Counts how many cells are buildings (used to check the 35% target).
int countBuildings(int** board) {
    int count = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == 1) {
                count++;
            }
        }
    }
    return count;
}

// Maaz uses this before moving the taxi. Outside the board counts as not a road.
bool isRoad(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return false;                  // check bounds BEFORE reading board
    }
    return board[row][col] == 0;
}


const int MAX_OBSTACLES = 5;
int obstacleRow[MAX_OBSTACLES];
int obstacleCol[MAX_OBSTACLES];
int obstacleCount = 0;

// True if there is already an obstacle on this cell.
bool isObstacle(int row, int col) {
    for (int i = 0; i < obstacleCount; i++) {
        if (obstacleRow[i] == row && obstacleCol[i] == col) {
            return true;
        }
    }
    return false;
}
//Puts the pessanger in random place on the road. Sohaib on  15/12/2026
// Puts the passenger on a random road cell that is not the taxi's cell.
void spawnPassenger() {
    int row, col;

    do {
        row = rand() % ROWS;
        col = rand() % COLS;
    } while (!isRoad(row, col) || (row == taxiRow && col == taxiCol) || isObstacle(row, col));

    passengerRow = row;
    passengerCol = col;
    passengerActive = true;
}
// Draws the passenger as a body and a head.
void drawPassenger() {
    int x = cellX(passengerCol);
    int y = cellY(passengerRow);

    DrawRectangle(x + 13, y + 6, 14, 16, colors[RED]);     // body
    DrawCircle(x + 20, y + 28, 6, colors[RED]);            // head
}


// Places MAX_OBSTACLES obstacles on random road cells.
// Must be called AFTER the board and the passenger exist.
void spawnObstacles() {
    obstacleCount = 0;

    while (obstacleCount < MAX_OBSTACLES) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        bool onTaxi      = (row == taxiRow && col == taxiCol);
        bool onPassenger = (passengerActive && row == passengerRow && col == passengerCol);

        if (isRoad(row, col) && !onTaxi && !onPassenger && !isObstacle(row, col)) {
            obstacleRow[obstacleCount] = row;
            obstacleCol[obstacleCount] = col;
            obstacleCount++;          // only count it once it is saved
        }
    }
}

// Chooses a drop-off cell. It must be a road, not the taxi, not the passenger,
// not an obstacle, and at least 6 cells away from the passenger so the trip is not trivial.
void spawnDestination() {
    int row, col;

    do {
        row = rand() % ROWS;
        col = rand() % COLS;
    } while (!isRoad(row, col)
             || (row == taxiRow && col == taxiCol)
             || (row == passengerRow && col == passengerCol)
             || isObstacle(row, col)
             || abs(row - passengerRow) + abs(col - passengerCol) < 6);

    destRow = row;
    destCol = col;
    destActive = true;
}

// Draws the destination as a green square with a smaller white square inside it.
void drawDestination() {
    int x = cellX(destCol);
    int y = cellY(destRow);

    DrawSquare(x + 4, y + 4, CELL_SIZE - 8, colors[GREEN]);
    DrawSquare(x + 12, y + 12, CELL_SIZE - 24, colors[WHITE]);
}

// Draws every obstacle as a square inside its cell.
void drawObstacles() {
    for (int i = 0; i < obstacleCount; i++) {
        int x = cellX(obstacleCol[i]);
        int y = cellY(obstacleRow[i]);
        DrawSquare(x + 8, y + 8, CELL_SIZE - 16, colors[ORANGE]);
    }
}
//=================Sohaib======================
// Makes a bool grid the same size as the board, every cell false.
bool** createVisited() {
    bool** visited = new bool*[ROWS];
    for (int r = 0; r < ROWS; r++) {
        visited[r] = new bool[COLS];
        for (int c = 0; c < COLS; c++) {
            visited[r][c] = false;
        }
    }
    return visited;
}

// Frees the visited grid: rows first, then the row-pointer array.
void deleteVisited(bool** visited) {
    for (int r = 0; r < ROWS; r++) {
        delete[] visited[r];
    }
    delete[] visited;
}

// Marks every road cell reachable from (row, col).
// isRoad() already returns false outside the board, so no extra bounds check.
void floodFill(int row, int col, bool** visited) {
    if (!isRoad(row, col)) return;      // building or outside the board
    if (visited[row][col]) return;      // already counted

    visited[row][col] = true;

    floodFill(row - 1, col, visited);   // up
    floodFill(row + 1, col, visited);   // down
    floodFill(row, col - 1, visited);   // left
    floodFill(row, col + 1, visited);   // right
}

// True if every road cell can be reached from (0, 0).
bool allRoadsConnected() {
    bool** visited = createVisited();
    floodFill(0, 0, visited);

    int reached = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (visited[r][c]) reached++;
        }
    }
    deleteVisited(visited);

    int totalRoads = ROWS * COLS - countBuildings(board);
    return reached == totalRoads;
}

// Draws all 400 cells. The colour comes from the board data:
// 0 (road) is white, 1 (building) is black.
void drawBoard(int** board) {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (board[row][col] == 0) {
                DrawSquare(cellX(col), cellY(row), CELL_SIZE, colors[WHITE]);
            } else {
                DrawSquare(cellX(col), cellY(row), CELL_SIZE, colors[BLACK]);
            }
        }
    }
}
    
//================Sohaib Khan===================================
// Places the buildings. createBoard() already made every cell a road (0).
// Each line is one block: (rowStart, colStart) to (rowEnd, colEnd).
void fillBoard(int** board) {
    // Row of blocks 1 (rows 2-4)
    placeBlock(board, 2, 2, 4, 4);
    placeBlock(board, 2, 6, 4, 9);
    placeBlock(board, 2, 11, 4, 14);
    placeBlock(board, 2, 16, 4, 17);

    // Row of blocks 2 (rows 6-9), with a small block in the middle plaza
    placeBlock(board, 6, 2, 9, 4);
    placeBlock(board, 7, 7, 8, 8);
    placeBlock(board, 6, 11, 9, 14);
    placeBlock(board, 6, 16, 9, 17);

    // Row of blocks 3 (rows 11-14), with a small block in the second plaza
    placeBlock(board, 11, 2, 14, 4);
    placeBlock(board, 11, 6, 14, 9);
    placeBlock(board, 12, 12, 13, 13);
    placeBlock(board, 11, 16, 14, 17);

    // Row of blocks 4 (rows 16-17)
    placeBlock(board, 16, 2, 17, 4);
    placeBlock(board, 16, 6, 17, 9);
    placeBlock(board, 16, 11, 17, 14);
    placeBlock(board, 16, 16, 17, 17);
}

//// ==================== update the drawcar function (maaz-dev) ====================
void drawCar() {

    int pixelX = taxiCol * CELL_SIZE;
    int pixelY = (ROWS - 1 - taxiRow) * CELL_SIZE;
    DrawSquare(pixelX, pixelY, CELL_SIZE, colors[YELLOW]);

}
    // ===================== drawcar function END =====================
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
void GameDisplay() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    drawBoard(board);

    if (destActive) {
        drawDestination();     // under everything else on the road
    }

    drawObstacles();

    if (passengerActive) {
        drawPassenger();
    }

    drawTaxi();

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
// non-printablekeys has been updated on day-3 and again updated on day-4 (maaz-dev)
void NonPrintableKeys(int key, int x, int y) {
    if (gameOver) return;

    int newRow = taxiRow;       // start from the current cell
    int newCol = taxiCol;

    if (key == GLUT_KEY_LEFT) {
        newCol = taxiCol - 1;
    }
    else if (key == GLUT_KEY_RIGHT) {
        newCol = taxiCol + 1;
    }
    else if (key == GLUT_KEY_UP) {
        newRow = taxiRow - 1;   // row 0 is the top, so up lowers the row
    }
    else if (key == GLUT_KEY_DOWN) {
        newRow = taxiRow + 1;
    }

    // Move only if the new cell is a road inside the board.
    if (isRoad(newRow, newCol)) {
        taxiRow = newRow;
        taxiCol = newCol;
    }

    cout << "Taxi Position -> Row: " << taxiRow << ", Col: " << taxiCol << endl;

    glutPostRedisplay();
}
    // ===================== nonprintablekeys function END =====================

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

     if (key == 27) {
        deleteBoard(board);
        exit(0);
    }
    if (gameOver) return;
// printable keys updated (maaz-dev)
    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B') {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
    }
     // ==================== MAAZ WEEK 2: SPACEBAR PICKUP / DROP ====================
    if (key == ' ') {
        // Case 1: Taxi khali hai aur passenger road par hai -> Pickup check
        if (!hasPassenger && passengerActive) {
            int rowDiff = abs(taxiRow - passengerRow);
            int colDiff = abs(taxiCol - passengerCol);

            // Taxi passenger ke upar ho ya bilkul saath wale cell (1 step) par ho
            if (rowDiff + colDiff <= 1) {
                passengerActive = false;
                hasPassenger = true;
                spawnDestination();
                cout << "Passenger Picked Up! Destination -> Row: "
                     << destRow << ", Col: " << destCol << endl;
            } else {
                cout << "Too far from passenger to pick up!" << endl;
            }
        }
        // Case 2: Passenger taxi mein hai -> Green destination par Drop-off check
        else if (hasPassenger) {
            if (taxiRow == destRow && taxiCol == destCol) {
                hasPassenger = false;
                score += 10;
                cout << "Passenger Dropped Off! +10 Score | Total Score: " << score << endl;
                spawnPassenger();   // agla passenger road par spawn karo
            } else {
                cout << "Drive to the GREEN cell to drop off!" << endl;
            }
        }
    }
    // ===================== MAAZ WEEK 2 SPACEBAR END =====================
     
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
    moveDemoCar();

    // ==================== MAAZ WEEK 2: 3-MINUTE TIMER ====================
    if (!gameOver) {
        timerTicks++;
        if (timerTicks >= 10) {       // 10 * 100ms = 1 second
            timerTicks = 0;
            if (timeLeft > 0) {
                timeLeft--;
            }
            if (timeLeft == 0) {
                gameOver = true;
                cout << "Time Up! Final Score: " << score << endl;
            }
        }
    }
    // ===================== MAAZ WEEK 2 TIMER END =====================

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

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour Drivers Sohaib and Maaz"); // window title bar text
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
    board = createBoard();
    fillBoard(board);
    if (allRoadsConnected()) {
        cout << "All roads connected" << endl;
    } else {
        cout << "WARNING: some roads are cut off" << endl;
    }
    
    for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
        cout << isRoad(r, c);
    }
    cout << endl;
    }
    board = createBoard();      // build the board once
    fillBoard(board);

    if (allRoadsConnected()) {
        cout << "All roads connected" << endl;
    } else {
        cout << "WARNING: some roads are cut off" << endl;
    }

    spawnPassenger();           // needs the board
    spawnObstacles();           // needs the board and the passenger
    spawnDestination();         // TEMPORARY for testing: Maaz will call this after pickup

    glutMainLoop();
    return 0;

}
