#include <GL/glut.h>
#include <cmath>

// Center point of all circles
int xc = 250, yc = 250;

// Number of circles
int numCircles = 6;

// Starting radius and thickness
int startRadius = 30;
int radiusIncrement = 25;
int thicknessIncrement = 2;

// Draw one pixel using symmetry (Midpoint Circle Algorithm concept)
void drawCirclePoints(int xc, int yc, int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
    glEnd();
}

// Midpoint Circle Drawing Algorithm
void drawCircle(int xc, int yc, int r, int thickness, float rColor, float gColor, float bColor) {
    for (int t = 0; t < thickness; t++) {
        int x = 0, y = r + t;
        int d = 3 - 2 * (r + t);
        glColor3f(rColor, gColor, bColor);

        while (y >= x) {
            drawCirclePoints(xc, yc, x, y);
            x++;
            if (d > 0) {
                y--;
                d = d + 4 * (x - y) + 10;
            } else {
                d = d + 4 * x + 6;
            }
            drawCirclePoints(xc, yc, x, y);
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    for (int i = 0; i < numCircles; i++) {
        float ratio = (float)i / numCircles;

        // Create smooth gradient (red → blue)
        float rColor = 1.0 - ratio;
        float gColor = 0.2 + 0.5 * ratio;
        float bColor = ratio;

        int radius = startRadius + i * radiusIncrement;
        int thickness = 2 + i * thicknessIncrement;

        drawCircle(xc, yc, radius, thickness, rColor, gColor, bColor);
    }

    glFlush();
}

void init() {
    glClearColor(0, 0, 0, 0);
    glColor3f(1, 1, 1);
    glPointSize(2.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Concentric Circles with Color Gradient");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}