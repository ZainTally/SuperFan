#pragma once
#include <GL/glut.h>
#include <cmath>


const int NUM_RIBS = 13;          // عدد الريش
const float RIB_LENGTH = 2.4f;    // طول الريشة
const float RIB_SPACING = 0.02f;  // المسافة بين كل ريشة والتانية
const float FAN_PI = 3.14159265f;

float fanOpenAngle = 120.0f;
const float MIN_OPEN_ANGLE = 0.0f;   
const float MAX_OPEN_ANGLE = 140.0f; 
float targetOpenAngle = 120.0f;   
float animationSpeed = 2.5f;           



void drawPivot() {
    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH); 

    float radius = 0.14f;
    float length = 0.36f;

    glPushMatrix();
        
        glColor3f(0.75f, 0.75f, 0.80f);

        glTranslatef(0.0f, 0.0f, -length / 2.0f);

        
        gluCylinder(quad, radius, radius, length, 24, 1);

        
        glPushMatrix();
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            gluDisk(quad, 0.0, radius, 24, 1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.0f, length);
        gluDisk(quad, 0.0, radius, 24, 1);
    glPopMatrix();

    gluDeleteQuadric(quad);
}


void drawHandle() {
    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);

    glPushMatrix();
        
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

        
        glColor3f(0.65f, 0.65f, 0.70f);
        gluCylinder(quad, 0.07f, 0.09f, 0.35f, 20, 1);

        
        glTranslatef(0.0f, 0.0f, 0.35f);
        glColor3f(0.32f, 0.18f, 0.10f); 
        gluCylinder(quad, 0.09f, 0.12f, 1.15f, 20, 1);

        
        glTranslatef(0.0f, 0.0f, 1.15f);
        glColor3f(0.65f, 0.65f, 0.70f);
        gluCylinder(quad, 0.12f, 0.10f, 0.12f, 20, 1);

        glTranslatef(0.0f, 0.0f, 0.12f);
        gluDisk(quad, 0.0, 0.10f, 20, 1);
    glPopMatrix();

    gluDeleteQuadric(quad);
}

void drawSingleRib() {
    float w = 0.035f;
    float t = 0.007f;
    float h = RIB_LENGTH;

    glColor3f(0.24f, 0.27f, 0.34f);

    glBegin(GL_QUADS);
        
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-w, 0.0f,  t);
        glVertex3f( w, 0.0f,  t);
        glVertex3f( w, h,     t);
        glVertex3f(-w, h,     t);

        
        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f( w, 0.0f, -t);
        glVertex3f(-w, 0.0f, -t);
        glVertex3f(-w, h,    -t);
        glVertex3f( w, h,    -t);

        
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f( w, 0.0f,  t);
        glVertex3f( w, 0.0f, -t);
        glVertex3f( w, h,    -t);
        glVertex3f( w, h,     t);

        
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(-w, 0.0f, -t);
        glVertex3f(-w, 0.0f,  t);
        glVertex3f(-w, h,     t);
        glVertex3f(-w, h,    -t);

        
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-w, h,  t);
        glVertex3f( w, h,  t);
        glVertex3f( w, h, -t);
        glVertex3f(-w, h, -t);

        
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-w, 0.0f, -t);
        glVertex3f( w, 0.0f, -t);
        glVertex3f( w, 0.0f,  t);
        glVertex3f(-w, 0.0f,  t);
    glEnd();
}


void setPanelColor(int index, int total) {
    float t = (float)index / (float)(total - 1);
    float r = 0.90f * (1.0f - t) + 0.20f * t;
    float g = 0.35f + 0.45f * sin(t * FAN_PI);
    float b = 0.25f * (1.0f - t) + 0.85f * t;
    glColor3f(r, g, b);
}


void drawRibsAndPanels() {
    float stepAngle = fanOpenAngle / (NUM_RIBS - 1);
    float startAngle = -fanOpenAngle / 2.0f;

    
    for (int i = 0; i < NUM_RIBS; i++) {
        float angle = startAngle + i * stepAngle;
        float zOffset = (i - (NUM_RIBS - 1) / 2.0f) * RIB_SPACING;

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, zOffset); // ترتيب الريش كطبقات على Z
            glRotatef(angle, 0.0f, 0.0f, 1.0f); // الدوران حول نفس المحور (0,0,0)
            drawSingleRib();
        glPopMatrix();
    }


    if (fanOpenAngle > 0.5f) {
        float rInner = 0.85f;            
        float rOuter = RIB_LENGTH - 0.04f; 

        for (int i = 0; i < NUM_RIBS - 1; i++) {
            float rad1 = (startAngle + i * stepAngle) * FAN_PI / 180.0f;
            float rad2 = (startAngle + (i + 1) * stepAngle) * FAN_PI / 180.0f;

            float z1 = (i - (NUM_RIBS - 1) / 2.0f) * RIB_SPACING;
            float z2 = ((i + 1) - (NUM_RIBS - 1) / 2.0f) * RIB_SPACING;

            
            float x1_in  = -rInner * sin(rad1), y1_in  = rInner * cos(rad1);
            float x1_out = -rOuter * sin(rad1), y1_out = rOuter * cos(rad1);
            float x2_out = -rOuter * sin(rad2), y2_out = rOuter * cos(rad2);
            float x2_in  = -rInner * sin(rad2), y2_in  = rInner * cos(rad2);

            setPanelColor(i, NUM_RIBS - 1);

            glBegin(GL_QUADS);
                glNormal3f(0.0f, 0.0f, 1.0f);
                glVertex3f(x1_in,  y1_in,  z1);
                glVertex3f(x1_out, y1_out, z1);
                glVertex3f(x2_out, y2_out, z2);
                glVertex3f(x2_in,  y2_in,  z2);
            glEnd();
        }
    }
}




void drawFan() {
    drawHandle();
    drawRibsAndPanels();
    drawPivot();
}


void openFan() {
    targetOpenAngle = MAX_OPEN_ANGLE;
}


void closeFan() {
    targetOpenAngle = MIN_OPEN_ANGLE;
}


void increaseFanAngle(float step = 10.0f) {
    targetOpenAngle += step;
    if (targetOpenAngle > MAX_OPEN_ANGLE) {
        targetOpenAngle = MAX_OPEN_ANGLE;
    }
}


void decreaseFanAngle(float step = 10.0f) {
    targetOpenAngle -= step;
    if (targetOpenAngle < MIN_OPEN_ANGLE) {
        targetOpenAngle = MIN_OPEN_ANGLE;
    }
}


bool updateFanAnimation() {
    if (fanOpenAngle < targetOpenAngle) {
        fanOpenAngle += animationSpeed;
        if (fanOpenAngle > targetOpenAngle) fanOpenAngle = targetOpenAngle;
        return true;
    } else if (fanOpenAngle > targetOpenAngle) {
        fanOpenAngle -= animationSpeed;
        if (fanOpenAngle < targetOpenAngle) fanOpenAngle = targetOpenAngle;
        return true;
    }
    return false;
}
