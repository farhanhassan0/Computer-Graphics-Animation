#include<windows.h>
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdlib.h>

float degreeX = 0;
float degreeY = 0;
float degreeZ = 0;


/* GLUT callback Handlers */

static void resize(int width, int height)
{
    const float ar = (float) width / (float) height;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-ar, ar, -1.0, 1.0, 2.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity() ;
}

void cube()
{
    glBegin(GL_QUADS);

    //front
    glColor3f(1,0,0);
    glVertex3f(0,1,0);
    glVertex3f(1,1,0);
    glVertex3f(1,0,0);
    glVertex3f(0,0,0);

    //right
    glColor3f(0,1,0);
    glVertex3f(1,1,0);
    glVertex3f(1,1,1);
    glVertex3f(1,0,1);
    glVertex3f(1,0,0);

    //top
    glColor3f(0,0,1);
    glVertex3f(1,1,0);
    glVertex3f(0,1,0);
    glVertex3f(0,1,1);
    glVertex3f(1,1,1);

    //left
    glColor3f(1,1,0);
    glVertex3f(0,1,1);
    glVertex3f(0,1,0);
    glVertex3f(0,0,0);
    glVertex3f(0,0,1);

    //back
    glColor3f(1,0,1);
    glVertex3f(1,1,1);
    glVertex3f(0,1,1);
    glVertex3f(0,0,1);
    glVertex3f(1,0,1);

    //bottom
    glColor3f(0,1,1);
    glVertex3f(1,0,1);
    glVertex3f(0,0,1);
    glVertex3f(0,0,0);
    glVertex3f(1,0,0);


    glEnd();
}


static void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPushMatrix();

    glTranslatef(0,0,-6); //z er value pisone tai - hoise

    glRotatef(degreeX, 1,0,0);
    glRotatef(degreeY, 0,1,0);
    glRotatef(degreeZ, 0,0,1);

    glScalef(1,1,1);

    cube();


    glPopMatrix();
    glutSwapBuffers();
}

static void key(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 27 :

        case 'q':
            exit(0);
            break;

        case 'a' :
            degreeX +=3;
            break;

        case 'b' :
            degreeX -=3;
            break;

        case 'c' :
            degreeY +=3;
            break;
        case 'd' :
            degreeY -=3;
            break;

        case 'e' :
            degreeZ +=3;
            break;
        case 'f' :
            degreeZ -=3;
            break;
    }

    glutPostRedisplay();
}

static void idle(void)
{
    glutPostRedisplay();
}

/* Program entry point */

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitWindowSize(640,480);
    glutInitWindowPosition(10,10);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("GLUT Shapes");

    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);
    glutIdleFunc(idle);

    glClearColor(1,1,1,1);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    glEnable(GL_DEPTH_TEST);

    glutMainLoop();

    return EXIT_SUCCESS;
}
