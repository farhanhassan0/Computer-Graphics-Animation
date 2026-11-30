
#include <windows.h>
#include <GL/glut.h>
#include <stdlib.h>

float degreeX = 0;
float degreeY = 0;
float degreeZ = 0;

float moveX = 0;
float moveY = 0;
float moveZ = -12;

float scaleValue = 1.0;

void resize(int width, int height)
{
    if (height == 0) height = 1;

    float ar = (float)width / (float)height;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glFrustum(-ar, ar, -1.0, 1.0, 2.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void smallCube()
{
    glBegin(GL_QUADS);

    // Front - Red
    glColor3f(1, 0, 0);
    glVertex3f(0, 1, 0);
    glVertex3f(1, 1, 0);
    glVertex3f(1, 0, 0);
    glVertex3f(0, 0, 0);

    // Right - Green
    glColor3f(0, 1, 0);
    glVertex3f(1, 1, 0);
    glVertex3f(1, 1, 1);
    glVertex3f(1, 0, 1);
    glVertex3f(1, 0, 0);

    // Top - Blue
    glColor3f(0, 0, 1);
    glVertex3f(1, 1, 0);
    glVertex3f(0, 1, 0);
    glVertex3f(0, 1, 1);
    glVertex3f(1, 1, 1);

    // Left - Yellow
    glColor3f(1, 1, 0);
    glVertex3f(0, 1, 1);
    glVertex3f(0, 1, 0);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 0, 1);

    // Back - Orange
    glColor3f(1, 0.5, 0);
    glVertex3f(1, 1, 1);
    glVertex3f(0, 1, 1);
    glVertex3f(0, 0, 1);
    glVertex3f(1, 0, 1);

    // Bottom - White
    glColor3f(1, 1, 1);
    glVertex3f(1, 0, 1);
    glVertex3f(0, 0, 1);
    glVertex3f(0, 0, 0);
    glVertex3f(1, 0, 0);

    glEnd();
}

void rubiksCube()
{
    for (int x = 0; x < 3; x++)
    {
        for (int y = 0; y < 3; y++)
        {
            for (int z = 0; z < 3; z++)
            {
                glPushMatrix();

                glTranslatef(x * 1.05, y * 1.05, z * 1.05);

                smallCube();

                glPopMatrix();
            }
        }
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glPushMatrix();

    glTranslatef(moveX, moveY, moveZ);

    glRotatef(degreeX, 1, 0, 0);
    glRotatef(degreeY, 0, 1, 0);
    glRotatef(degreeZ, 0, 0, 1);

    glScalef(scaleValue, scaleValue, scaleValue);

    glTranslatef(-1.05, -1.05, -1.05);

    rubiksCube();

    glPopMatrix();

    glutSwapBuffers();
}

void key(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 27:
        case 'q':
            exit(0);
            break;

        // Rotation X
        case 'a':
            degreeX += 5;
            break;

        case 'b':
            degreeX -= 5;
            break;

        // Rotation Y
        case 'c':
            degreeY += 5;
            break;

        case 'd':
            degreeY -= 5;
            break;

        // Rotation Z
        case 'e':
            degreeZ += 5;
            break;

        case 'f':
            degreeZ -= 5;
            break;

        // Translation X
        case 'w':
            moveX += 0.2;
            break;

        case 's':
            moveX -= 0.2;
            break;

        // Translation Y
        case 't':
            moveY += 0.2;
            break;

        case 'g':
            moveY -= 0.2;
            break;

        // Translation Z
        case 'h':
            moveZ += 0.2;
            break;

        case 'j':
            moveZ -= 0.2;
            break;

        // Scaling
        case '+':
        case '=':
            scaleValue += 0.1;
            break;

        case '-':
            scaleValue -= 0.1;
            if (scaleValue < 0.2)
                scaleValue = 0.2;
            break;
    }

    glutPostRedisplay();
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("Rubik's Cube");

    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);

    glClearColor(0.1, 0.1, 0.1, 1.0);

    glEnable(GL_DEPTH_TEST);

    glutMainLoop();

    return EXIT_SUCCESS;
}
