#include <GL/glut.h>
#include <stdio.h>
#include <math.h>

//Mehedi Hasan Sazid (1850)
// Rayhan Islam(1563)

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- Square Properties (Player 1) ---
float xpos1 = 40, ypos1 = 40;
float xpos2 = 40, ypos2 = 0;
float xpos3 = 0,  ypos3 = 0;
float xpos4 = 0,  ypos4 = 40;

float deltaX = 5.0f;
float deltaY = 5.0f;

int anti_clockwise = -15;
int clockwise = 15;

// --- Triangle Properties (Player 2) ---
float triX1 = 250, triY1 = 270;
float triX2 = 235, triY2 = 240;
float triX3 = 265, triY3 = 240;

// --- Game Logic Properties ---
int timeLeft = 20; // 20-second timer
int gameOver = 0;  // 0 = Playing, 1 = Square Wins, 2 = Triangle Wins

// --- Helper Functions ---
float degreesToRadians(float angle) {
    return angle * (M_PI / 180.0f);
}

// Check collision using bounding box comparison
void checkCollision() {
    if (gameOver) return;

    // Square Center
    float sqCenterX = (xpos1 + xpos3) / 2.0f;
    float sqCenterY = (ypos1 + ypos3) / 2.0f;

    // Triangle Center
    float triCenterX = (triX1 + triX2 + triX3) / 3.0f;
    float triCenterY = (triY1 + triY2 + triY3) / 3.0f;

    // Distance threshold (approx sum of bounding radii)
    float distance = sqrtf(powf(sqCenterX - triCenterX, 2) + powf(sqCenterY - triCenterY, 2));

    if (distance < 30.0f) {
        gameOver = 1; // Square wins!
        printf("Square caught the Triangle! SQUARE WINS!\n");
    }
}

// Timer Function (runs every 1000ms / 1sec)
void timerFunc(int value) {
    if (!gameOver) {
        if (timeLeft > 0) {
            timeLeft--;
            glutTimerFunc(1000, timerFunc, 0);
        } else {
            gameOver = 2; // Triangle wins!
            printf("Time's up! TRIANGLE WINS!\n");
        }
    }
    glutPostRedisplay();
}

// --- Render Functions ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // 1. Draw Square (Player 1) - Red
    glColor3f(1.0f, 0.2f, 0.2f);
    glBegin(GL_POLYGON);
        glVertex2f(xpos1, ypos1);
        glVertex2f(xpos2, ypos2);
        glVertex2f(xpos3, ypos3);
        glVertex2f(xpos4, ypos4);
    glEnd();

    // 2. Draw Triangle (Player 2) - Green
    glColor3f(0.2f, 1.0f, 0.2f);
    glBegin(GL_TRIANGLES);
        glVertex2f(triX1, triY1);
        glVertex2f(triX2, triY2);
        glVertex2f(triX3, triY3);
    glEnd();

    glutSwapBuffers();
}

void customization() {
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
}

void reshape(int w, int h) {
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
    glMatrixMode(GL_MODELVIEW);
}

// --- Input Callbacks ---
void keyboardfunc(unsigned char key, int x, int y) {
    if (gameOver) return;

    switch (key) {
        case 'w': case 'W':
            ypos1 += deltaY; ypos2 += deltaY; ypos3 += deltaY; ypos4 += deltaY;
            break;
        case 's': case 'S':
            ypos1 -= deltaY; ypos2 -= deltaY; ypos3 -= deltaY; ypos4 -= deltaY;
            break;
        case 'a': case 'A':
            xpos1 -= deltaX; xpos2 -= deltaX; xpos3 -= deltaX; xpos4 -= deltaX;
            break;
        case 'd': case 'D':
            xpos1 += deltaX; xpos2 += deltaX; xpos3 += deltaX; xpos4 += deltaX;
            break;
        case 'f': case 'F': { // Anti-clockwise
            float centerX = (xpos1 + xpos3) / 2.0f;
            float centerY = (ypos1 + ypos3) / 2.0f;
            float angle = degreesToRadians(anti_clockwise);
            float temp;

            temp = xpos1 - centerX;
            xpos1 = centerX + (temp * cos(angle) - (ypos1 - centerY) * sin(angle));
            ypos1 = centerY + (temp * sin(angle) + (ypos1 - centerY) * cos(angle));

            temp = xpos2 - centerX;
            xpos2 = centerX + (temp * cos(angle) - (ypos2 - centerY) * sin(angle));
            ypos2 = centerY + (temp * sin(angle) + (ypos2 - centerY) * cos(angle));

            temp = xpos3 - centerX;
            xpos3 = centerX + (temp * cos(angle) - (ypos3 - centerY) * sin(angle));
            ypos3 = centerY + (temp * sin(angle) + (ypos3 - centerY) * cos(angle));

            temp = xpos4 - centerX;
            xpos4 = centerX + (temp * cos(angle) - (ypos4 - centerY) * sin(angle));
            ypos4 = centerY + (temp * sin(angle) + (ypos4 - centerY) * cos(angle));
            break;
        }
        case 'g': case 'G': { // Clockwise
            float centerX = (xpos1 + xpos3) / 2.0f;
            float centerY = (ypos1 + ypos3) / 2.0f;
            float angle = degreesToRadians(clockwise);
            float temp;

            temp = xpos1 - centerX;
            xpos1 = centerX + (temp * cos(angle) - (ypos1 - centerY) * sin(angle));
            ypos1 = centerY + (temp * sin(angle) + (ypos1 - centerY) * cos(angle));

            temp = xpos2 - centerX;
            xpos2 = centerX + (temp * cos(angle) - (ypos2 - centerY) * sin(angle));
            ypos2 = centerY + (temp * sin(angle) + (ypos2 - centerY) * cos(angle));

            temp = xpos3 - centerX;
            xpos3 = centerX + (temp * cos(angle) - (ypos3 - centerY) * sin(angle));
            ypos3 = centerY + (temp * sin(angle) + (ypos3 - centerY) * cos(angle));

            temp = xpos4 - centerX;
            xpos4 = centerX + (temp * cos(angle) - (ypos4 - centerY) * sin(angle));
            ypos4 = centerY + (temp * sin(angle) + (ypos4 - centerY) * cos(angle));
            break;
        }
    }

    checkCollision();
    glutPostRedisplay();
}

void onMouseClick(int button, int state_click, int x, int y) {
    if (gameOver) return;

    if (button == GLUT_LEFT_BUTTON && state_click == GLUT_DOWN) {
        int oglY = 500 - y; // Invert Y coordinate for OpenGL

        // Move Triangle to the clicked position
        triX1 = (float)x;       triY1 = (float)oglY + 20.0f;
        triX2 = (float)x - 15;  triY2 = (float)oglY - 10.0f;
        triX3 = (float)x + 15;  triY3 = (float)oglY - 10.0f;

        checkCollision();
        glutPostRedisplay();
    }
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);

    glutInitWindowPosition(100, 50);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Square vs Triangle Tag");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardfunc);
    glutMouseFunc(onMouseClick);

    // Register 1-second timer function
    glutTimerFunc(1000, timerFunc, 0);

    customization();
    glutMainLoop();
    return 0;
}