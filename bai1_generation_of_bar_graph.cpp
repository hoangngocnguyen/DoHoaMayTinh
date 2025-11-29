#include <GL/freeglut.h>
#include <stdio.h>

int n; 
float dataValue[100];
float barHeight[100];

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Vẽ trục X và Y
    glColor3f(1.0f, 1.0f, 1.0f); 
    glBegin(GL_LINES);
        glVertex2f(-0.9f, -0.8f); glVertex2f( 0.9f, -0.8f);  // trục X
        glVertex2f(-0.9f, -0.8f); glVertex2f(-0.9f, 0.8f);  // trục Y
    glEnd();

    float x = -0.7f;     // vị trí cột đầu
    float width = 0.15f; // độ rộng mỗi cột
    float gap = 0.05f;   // khoảng cách cột

    for (int i = 0; i < n; i++) {
        switch (i % 6) {
            case 0: glColor3f(1,0,0); break;   // đỏ
            case 1: glColor3f(0,1,0); break;   // xanh lá
            case 2: glColor3f(0,0,1); break;   // xanh dương
            case 3: glColor3f(1,1,0); break;   // vàng
            case 4: glColor3f(1,0,1); break;   // tím
            case 5: glColor3f(0,1,1); break;   // cyan
        }

        glBegin(GL_QUADS);
            glVertex2f(x, -0.8f);
            glVertex2f(x + width, -0.8f);
            glVertex2f(x + width, -0.8f + barHeight[i]);
            glVertex2f(x, -0.8f + barHeight[i]);
        glEnd();

        x += width + gap;
    }

    glFlush();
}

void initGL()
{
    glClearColor(0, 0, 0, 1);  
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);
}

int main(int argc, char** argv)
{
    float total = 0;
    printf("Enter total number of values: ");
    scanf("%d", &n);

    printf("Enter the values:\n");
    for (int i = 0; i < n; i++) {
        scanf("%f", &dataValue[i]);
        total += dataValue[i];
    }

    for (int i = 0; i < n; i++) {
        barHeight[i] = (dataValue[i] / total) * 1.5f; // chiều cao cột
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Bar Chart - FreeGLUT");

    initGL();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
