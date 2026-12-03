#pragma once
#include <GL/glut.h>

bool lightingEnabled = true; 


void initLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    glEnable(GL_NORMALIZE);

    
    GLfloat lightAmbient[]  = { 0.25f, 0.25f, 0.25f, 1.0f };
    GLfloat lightDiffuse[]  = { 0.85f, 0.85f, 0.85f, 1.0f };
    GLfloat lightSpecular[] = { 1.0f,  1.0f,  1.0f,  1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT,  lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);

    
    GLfloat matSpecular[]  = { 0.4f, 0.4f, 0.4f, 1.0f };
    GLfloat matShininess[] = { 32.0f };

    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  matSpecular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShininess);
}


void updateLightPosition() {
    
    GLfloat lightPos[] = { 3.0f, 4.0f, 5.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
}


void toggleLighting() {
    lightingEnabled = !lightingEnabled;
    if (lightingEnabled) {
        glEnable(GL_LIGHTING);
    } else {
        glDisable(GL_LIGHTING);
    }
}
