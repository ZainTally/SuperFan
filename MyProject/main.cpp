
#include <GL/glut.h>
#include <cmath>
#include "Light.h"
#include "Fan.h"


float camRadius = 7.0f;
float camAngleY = 0.0f;
float camAngleX = 0.0f;
const float PI = 3.14159265f;

float fanRotatX = 0.0f;
float fanRotatY = 0.0f;

bool isDragging = false;
int lastMouseX = 0;
int lastMouseY = 0;


void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float radX = camAngleX * PI/180.0f;
    float radY = camAngleY * PI/180.0f;

    
    float camX = camRadius * cos(radX) * sin(radY);
    float camY = 0.5f + camRadius * sin(radX);
    float camZ = camRadius * cos(radX) * cos(radY);

    
    gluLookAt(camX, camY, camZ,   
          0.0, 0.5, 0.0, 
          0.0,  1.0,  0.0); 

    updateLightPosition();

    
    glRotatef(fanRotatX, 1.0f, 0.0f, 0.0f);
    glRotatef(fanRotatY, 0.0f, 1.0f, 0.0f);

    drawFan();

    glutSwapBuffers();
}


void reshape(int width, int height) {
    if (height == 0) height = 1; // منع القسمة على صفر
    float aspect = (float)width / (float)height;

    glViewport(0, 0, width, height);

    // الانتقال لمصفوفة الإسقاط لضبط عدسة الكاميرا (المنظور)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 0.1, 100.0);

    // العودة لمصفوفة النماذج (ضروري قبل البدء بالرسم والتحويلات)
    glMatrixMode(GL_MODELVIEW);
}

void specialKeys(int key, int x, int y) {
    float angleStep = 5.0f;
    switch (key) {
        case GLUT_KEY_RIGHT: camAngleY -= angleStep; break;
        case GLUT_KEY_LEFT:  camAngleY += angleStep; break;
        case GLUT_KEY_UP:    camAngleX -= angleStep; break;
        case GLUT_KEY_DOWN:  camAngleX += angleStep; break;
    }

    
    if (camAngleX > 80.0f)  camAngleX = 80.0f;
    if (camAngleX < -80.0f) camAngleX = -80.0f;

    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            isDragging = true;
            lastMouseX = x;
            lastMouseY = y;
        } else if (state == GLUT_UP) {
            isDragging = false;
        }
    }
}

void motion(int x, int y) {
    if (isDragging) {
        int dx = x - lastMouseX;
        int dy = y - lastMouseY;

        fanRotatY += dx * 0.5f; 
        fanRotatX += dy * 0.5f; 

        lastMouseX = x;
        lastMouseY = y;

        glutPostRedisplay();
    }
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'o':
        case 'O':
            openFan();
            break;

        case 'c':
        case 'C':
            closeFan();
            break;

        case '+':
        case '=': 
            increaseFanAngle(10.0f);
            break;

        case '-':
        case '_':
            decreaseFanAngle(10.0f);
            break;

        case 'l':
        case 'L':
            toggleLighting();
            glutPostRedisplay();
            break;

    }
}

void timer(int value) {
    if (updateFanAnimation()) {
        glutPostRedisplay(); 
    }
    glutTimerFunc(13, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("SuperFan_V2.0.0");

    glClearColor(0.15f, 0.15f, 0.18f, 1.0f);

    glEnable(GL_DEPTH_TEST);
    initLighting();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16 , timer , 0);

    glutMainLoop();
    return 0;
}
