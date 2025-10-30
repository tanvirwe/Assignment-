#include <GL/glut.h>
#include <iostream>
#include <cmath>
using namespace std;

int x1_, y1_, x2_, y2_, thickness;

// Function to draw a single pixel
void plot(int x, int y)
{
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Function to draw a filled square around (x, y) to simulate thickness
void plotThickPoint(int x, int y, int thickness)
{
    int offset = thickness / 2;
    for (int i = -offset; i <= offset; i++)
    {
        for (int j = -offset; j <= offset; j++)
        {
            plot(x + i, y + j);
        }
    }
}

// Bresenham’s Line Drawing Algorithm (modified for thickness)
void bresenhamLineThick(int x1, int y1, int x2, int y2, int thickness)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x2 > x1) ? 1 : -1;
    int sy = (y2 > y1) ? 1 : -1;
    bool steep = dy > dx;

    if (steep) swap(dx, dy);

    int p = 2 * dy - dx;
    int x = x1, y = y1;

    for (int i = 0; i <= dx; i++)
    {
        plotThickPoint(x, y, thickness);
        if (p >= 0)
        {
            y += sy;
            p -= 2 * dx;
        }
        x += sx;
        p += 2 * dy;
    }
}

// Display function
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    bresenhamLineThick(x1_, y1_, x2_, y2_, thickness);
    glFlush();
}

// Initialization
void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glColor3f(1.0, 1.0, 1.0);
    gluOrtho2D(0, 500, 0, 500);
}

// Main function
int main(int argc, char** argv)
{
    cout << "Enter x1 y1: ";
    cin >> x1_ >> y1_;
    cout << "Enter x2 y2: ";
    cin >> x2_ >> y2_;
    cout << "Enter line thickness: ";
    cin >> thickness;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bresenham Thick Line Drawing");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}