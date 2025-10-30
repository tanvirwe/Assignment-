#include <GL/glut.h>
#include <iostream>
using namespace std;

// Define the clipping window boundaries
float xmin = 100, ymin = 100, xmax = 400, ymax = 400;

// Number of lines
int n;
float line[10][4]; // store (x1, y1, x2, y2) for multiple lines

// Liang–Barsky function
int clipTest(float p, float q, float *u1, float *u2)
{
    float r;
    int accept = 1;
    if (p == 0 && q < 0) accept = 0;
    if (p != 0)
    {
        r = q / p;
        if (p < 0)
        {
            if (r > *u2) accept = 0;
            else if (r > *u1) *u1 = r;
        }
        else if (p > 0)
        {
            if (r < *u1) accept = 0;
            else if (r < *u2) *u2 = r;
        }
    }
    return accept;
}

void liangBarskyClip(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1, dy = y2 - y1;
    float u1 = 0.0, u2 = 1.0;

    if (clipTest(-dx, x1 - xmin, &u1, &u2))
        if (clipTest(dx, xmax - x1, &u1, &u2))
            if (clipTest(-dy, y1 - ymin, &u1, &u2))
                if (clipTest(dy, ymax - y1, &u1, &u2))
                {
                    if (u2 < 1.0)
                    {
                        x2 = x1 + u2 * dx;
                        y2 = y1 + u2 * dy;
                    }
                    if (u1 > 0.0)
                    {
                        x1 = x1 + u1 * dx;
                        y1 = y1 + u1 * dy;
                    }

                    // Draw the clipped line in RED
                    glColor3f(1.0, 0.0, 0.0);
                    glBegin(GL_LINES);
                    glVertex2f(x1, y1);
                    glVertex2f(x2, y2);
                    glEnd();
                }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw clipping window
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(xmin, ymin);
    glVertex2f(xmax, ymin);
    glVertex2f(xmax, ymax);
    glVertex2f(xmin, ymax);
    glEnd();

    // Draw original lines (in BLUE)
    glColor3f(0.0, 0.0, 1.0);
    for (int i = 0; i < n; i++)
    {
        glBegin(GL_LINES);
        glVertex2f(line[i][0], line[i][1]);
        glVertex2f(line[i][2], line[i][3]);
        glEnd();
    }

    // Apply Liang–Barsky algorithm
    for (int i = 0; i < n; i++)
    {
        liangBarskyClip(line[i][0], line[i][1], line[i][2], line[i][3]);
    }

    glFlush();
}

void init()
{
    glClearColor(0, 0, 0, 0);
    glColor3f(1, 1, 1);
    glPointSize(2.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv)
{
    cout << "Enter number of lines: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter x1, y1, x2, y2 for line " << i + 1 << ": ";
        cin >> line[i][0] >> line[i][1] >> line[i][2] >> line[i][3];
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Liang–Barsky Line Clipping Algorithm");
    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}