#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

// Game Constants
#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 4

// Global Variables for Game State
int ballX, ballY;
int ballDirX, ballDirY;
int player1Y, player2Y;
int score1, score2;
int gameOver;

// Function to set up the initial game state
void Setup() {
    gameOver = 0;
    
    // Center the ball
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    
    // Randomize initial ball direction
    ballDirX = -1; // Start moving left
    ballDirY = (rand() % 2 == 0) ? -1 : 1; 

    // Center the paddles
    player1Y = HEIGHT / 2 - PADDLE_SIZE / 2;
    player2Y = HEIGHT / 2 - PADDLE_SIZE / 2;

    score1 = 0;
    score2 = 0;
}

// Function to draw the game board
void Draw() {
    // Clear screen (system("cls") can cause flickering, but is simple for beginners)
    // For smoother rendering, double buffering or cursor positioning is needed.
    COORD cursorPosition;
    cursorPosition.X = 0;
    cursorPosition.Y = 0;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);

    // Top Wall
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Left Wall
            if (j == 0) printf("#");

            // Ball
            if (i == ballY && j == ballX)
                printf("O");
            
            // Player 1 (Left Paddle)
            else if (j == 0 && i >= player1Y && i < player1Y + PADDLE_SIZE)
                printf("|");
            
            // Player 2 (Right Paddle)
            else if (j == WIDTH - 1 && i >= player2Y && i < player2Y + PADDLE_SIZE)
                printf("|");
            
            // Empty Space
            else
                printf(" ");

            // Right Wall
            if (j == WIDTH - 1) printf("#");
        }
        printf("\n");
    }

    // Bottom Wall
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    // Scoreboard
    printf("Player 1: %d  |  Player 2: %d\n", score1, score2);
    printf("Controls: W/S (Left)  O/L (Right)  X to Quit\n");
}

// Function to handle user input
void Input() {
    if (_kbhit()) {
        char key = _getch();
        
        // Player 1 Controls
        if (key == 'w' && player1Y > 0)
            player1Y--;
        if (key == 's' && player1Y < HEIGHT - PADDLE_SIZE)
            player1Y++;
            
        // Player 2 Controls
        if (key == 'o' && player2Y > 0)
            player2Y--;
        if (key == 'l' && player2Y < HEIGHT - PADDLE_SIZE)
            player2Y++;
            
        // Quit Game
        if (key == 'x')
            gameOver = 1;
    }
}

// Function to handle game logic and physics
void Logic() {
    // Move ball
    ballX += ballDirX;
    ballY += ballDirY;

    // Ball collision with Top and Bottom walls
    if (ballY <= 0 || ballY >= HEIGHT - 1)
        ballDirY = -ballDirY;

    // Ball collision with Player 1 (Left Paddle)
    if (ballX == 1) {
        if (ballY >= player1Y && ballY < player1Y + PADDLE_SIZE) {
            ballDirX = -ballDirX; // Bounce
            // Optional: Add randomness to Y direction on hit
        }
    }

    // Ball collision with Player 2 (Right Paddle)
    if (ballX == WIDTH - 2) {
        if (ballY >= player2Y && ballY < player2Y + PADDLE_SIZE) {
            ballDirX = -ballDirX; // Bounce
        }
    }

    // Scoring
    if (ballX <= 0) {
        score2++;
        // Reset Ball
        ballX = WIDTH / 2;
        ballY = HEIGHT / 2;
        ballDirX = -ballDirX; // Serve to winner
        Sleep(1000); // Pause before serve
    }
    
    if (ballX >= WIDTH - 1) {
        score1++;
        // Reset Ball
        ballX = WIDTH / 2;
        ballY = HEIGHT / 2;
        ballDirX = -ballDirX;
        Sleep(1000);
    }
}

int main() {
    // Hide Cursor for better visuals
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);

    Setup();

    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(50); // Controls game speed (lower is faster)
    }

    return 0;
}
