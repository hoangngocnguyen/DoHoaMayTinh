#include <GL/freeglut.h>
#include <stdio.h>

float xc, yc, r;

void plotCirclePoints(float xc, float yc, float x, float y)
{
    glBegin(GL_POINTS);
        glVertex2f(xc + x, yc + y);
        glVertex2f(xc - x, yc + y);
        glVertex2f(xc + x, yc - y);
        glVertex2f(xc - x, yc - y);
        glVertex2f(xc + y, yc + x);
        glVertex2f(xc - y, yc + x);
        glVertex2f(xc + y, yc - x);
        glVertex2f(xc - y, yc - x);
    glEnd();
}

void bresCircle(float xc, float yc, float r)
{
    float x = 0, y = r;
    float p = 3 - 2 * r;

    while (x < y)
    {
        plotCirclePoints(xc, yc, x, y);
        if (p < 0)
        {
            p = p + 4*x + 6;
        }
        else
        {
            p = p + 4*(x - y) + 10;
            y -= 1;
        }
        x += 1;
    }
    if (x == y)
        plotCirclePoints(xc, yc, x, y);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1,1,1); // trắng

    bresCircle(xc, yc, r);

    glFlush();
}

void initGL()
{
    glClearColor(0,0,0,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600); // tọa độ cửa sổ
}

int main(int argc, char** argv)
{
    printf("Enter the co-ordinates of the centre of the circle: ");
    scanf("%f %f", &xc, &yc);
    printf("Enter the radius of the circle: ");
    scanf("%f", &r);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Bresenham Circle - FreeGLUT");

    initGL();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
