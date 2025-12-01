#ifdef __APPLE__
// macOS-specific includes for OpenGL and GLUT
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
// Windows/Linux includes for FreeGLUT and OpenGL
#include <GL/freeglut.h>
#include <GL/gl.h>
#include <GL/glu.h>
#endif

#include <iostream>
#include <cmath>
#include "Transformations.h"

// ==========================
// Base class for all objects
// ==========================
class Object
{
protected:
    float xCoord, yCoord, zCoord; // Object position in 3D space
public:
    Object() : xCoord(0), yCoord(0), zCoord(0) {}
    Object(float x, float y, float z) : xCoord(x), yCoord(y), zCoord(z) {}

    // Getters for coordinates
    float getXCoord() const { return xCoord; }
    float getYCoord() const { return yCoord; }
    float getZCoord() const { return zCoord; }

    // Setters for coordinates
    void setXCoord(float x) { xCoord = x; }
    void setYCoord(float y) { yCoord = y; }
    void setZCoord(float z) { zCoord = z; }
};

// ==================================
// Player class (Flappy Bird character)
// ==================================
class Player : public Object
{
private:
    bool isJumping;  // Indicates if the player is jumping
    float wingAngle; // Controls the wing flapping animation

public:
    Player() : Object(), isJumping(false), wingAngle(0.0f) {}
    Player(float x, float y, float z, bool jumping) : Object(x, y, z), isJumping(jumping), wingAngle(0.0f) {}

    bool getIsJumping() const { return isJumping; }
    void setIsJumping(bool jumping) { isJumping = jumping; }

    // Update wing angle for flapping animation
    void updateWing()
    {
        wingAngle += 3.0f;
        if (wingAngle > 30.0f)
            wingAngle = -30.0f; // Reverse direction
    }

    // // Draw the player (bird) on the screen
    // void drawPlayer(bool lavenderHaze) {
    //     glPushMatrix();
    //     glTranslatef(xCoord, yCoord, zCoord);  // Move to player's position

    //     // Body (yellow or lavender)
    //     glColor3f(0.85f, 0.85f, 0.0f);
    //     if (lavenderHaze) glColor3f(0.8f, 0.5f, 0.8f);
    //     glutSolidSphere(0.22f, 20, 20);

    //     // Beak
    //     glPushMatrix();
    //         glColor3f(1.0f, 0.5f, 0.0f);
    //         glTranslatef(0.25f, 0.0f, 0.0f);
    //         glRotatef(90, 0, 1, 0);
    //         glutSolidCone(0.08, 0.2, 20, 20);
    //     glPopMatrix();

    //     // Eye offsets
    //     float eyeOffsetY = 0.08f;
    //     float eyeOffsetZ = 0.05f;

    //     // Right eye (white + pupil)
    //     glPushMatrix();
    //         glTranslatef(0.18f, eyeOffsetY, eyeOffsetZ);
    //         glColor3f(1.0f,1.0f,1.0f);
    //         glutSolidSphere(0.04, 10, 10);
    //         glPushMatrix();
    //             glColor3f(0.0f,0.0f,0.0f);
    //             glTranslatef(0.015f, 0.0f, 0.0f);
    //             glutSolidSphere(0.022f, 10, 10);
    //         glPopMatrix();
    //     glPopMatrix();

    //     // Left eye (white + pupil)
    //     glPushMatrix();
    //         glTranslatef(0.18f, eyeOffsetY, -eyeOffsetZ);
    //         glColor3f(1.0f,1.0f,1.0f);
    //         glutSolidSphere(0.04, 10, 10);
    //         glPushMatrix();
    //             glColor3f(0.0f,0.0f,0.0f);
    //             glTranslatef(0.015f, 0.0f, 0.0f);
    //             glutSolidSphere(0.022f, 10, 10);
    //         glPopMatrix();
    //     glPopMatrix();

    //     // Mouth
    //     glPushMatrix();
    //         glTranslatef(0.22f, -0.03f, 0.0f);
    //         glColor3f(1.0f,0.0f,0.0f);
    //         glutSolidCube(0.14f);
    //     glPopMatrix();

    //     // Wings (color depends on lavenderHaze mode)
    //     glColor3f(1.0f,1.0f,0.0f);
    //     if (lavenderHaze) glColor3f(0.6f,0.4f,0.6f);

    //     // Right wing
    //     glPushMatrix();
    //         glTranslatef(-0.05f, 0.0f, 0.18f);
    //         glRotatef(wingAngle, 1, 0, 0);
    //         glScalef(0.15, 0.05, 0.3);
    //         glutSolidSphere(1.0, 10, 10);
    //     glPopMatrix();

    //     // Left wing
    //     glPushMatrix();
    //         glTranslatef(-0.05f, 0.0f, -0.18f);
    //         glRotatef(-wingAngle, 1, 0, 0);
    //         glScalef(0.15, 0.05, 0.3);
    //         glutSolidSphere(1.0, 10, 10);
    //     glPopMatrix();

    //     updateWing(); // Update wing position for next frame
    //     glPopMatrix();
    // }
    // Draw the player (bird) on the screen
    void drawPlayer(bool lavenderHaze)
    {
        glPushMatrix();

        // Custom translation instead of glTranslatef
        myTranslatef(xCoord, yCoord, zCoord);

        // Body (yellow or lavender)
        glColor3f(0.85f, 0.85f, 0.0f);
        if (lavenderHaze)
            glColor3f(0.8f, 0.5f, 0.8f);
        glutSolidSphere(0.22f, 20, 20);

        // Beak
        glPushMatrix();
        glColor3f(1.0f, 0.5f, 0.0f);
        myTranslatef(0.25f, 0.0f, 0.0f); // replaced glTranslatef
        myRotatef(90, 0, 1, 0);          // replaced glRotatef
        glutSolidCone(0.08, 0.2, 20, 20);
        glPopMatrix();

        // Eye offsets
        float eyeOffsetY = 0.08f;
        float eyeOffsetZ = 0.05f;

        // Right eye (white + pupil)
        glPushMatrix();
        myTranslatef(0.18f, eyeOffsetY, eyeOffsetZ); // replaced glTranslatef
        glColor3f(1.0f, 1.0f, 1.0f);
        glutSolidSphere(0.04, 10, 10);
        glPushMatrix();
        glColor3f(0.0f, 0.0f, 0.0f);
        myTranslatef(0.015f, 0.0f, 0.0f); // replaced glTranslatef
        glutSolidSphere(0.022f, 10, 10);
        glPopMatrix();
        glPopMatrix();

        // Left eye (white + pupil)
        glPushMatrix();
        myTranslatef(0.18f, eyeOffsetY, -eyeOffsetZ); // replaced glTranslatef
        glColor3f(1.0f, 1.0f, 1.0f);
        glutSolidSphere(0.04, 10, 10);
        glPushMatrix();
        glColor3f(0.0f, 0.0f, 0.0f);
        myTranslatef(0.015f, 0.0f, 0.0f); // replaced glTranslatef
        glutSolidSphere(0.022f, 10, 10);
        glPopMatrix();
        glPopMatrix();

        // Mouth
        glPushMatrix();
        myTranslatef(0.22f, -0.03f, 0.0f); // replaced glTranslatef
        glColor3f(1.0f, 0.0f, 0.0f);
        glutSolidCube(0.14f);
        glPopMatrix();

        // Wings (color depends on lavenderHaze mode)
        glColor3f(1.0f, 1.0f, 0.0f);
        if (lavenderHaze)
            glColor3f(0.6f, 0.4f, 0.6f);

        // Right wing
        glPushMatrix();
        myTranslatef(-0.05f, 0.0f, 0.18f); // replaced glTranslatef
        myRotatef(wingAngle, 1, 0, 0);     // replaced glRotatef
        myScalef(0.15, 0.05, 0.3);         // replaced glScalef
        glutSolidSphere(1.0, 10, 10);
        glPopMatrix();

        // Left wing
        glPushMatrix();
        myTranslatef(-0.05f, 0.0f, -0.18f); // replaced glTranslatef
        myRotatef(-wingAngle, 1, 0, 0);     // replaced glRotatef
        myScalef(0.15, 0.05, 0.3);          // replaced glScalef
        glutSolidSphere(1.0, 10, 10);
        glPopMatrix();

        updateWing(); // Update wing position for next frame
        glPopMatrix();
    }
};

// ==================================
// Pipe class (obstacles in the game)
// ==================================
class Pipe : public Object
{
private:
    float gap; // Vertical gap between top and bottom pipes

public:
    Pipe() : Object() {}
    Pipe(float x, float y, float z, float hole) : Object(x, y, z), gap(hole) {}

    // Draws a cylinder with caps at both ends
    void drawCylinder(GLUquadric *quad, float radius, float height)
    {
        gluCylinder(quad, radius, radius, height, 30, 5);

        // Cap the top
        glPushMatrix();

        // glTranslatef(0.0f, 0.0f, height);
        myTranslatef(0.0f, 0.0f, height);
        gluDisk(quad, 0.0f, radius, 30, 1);
        glPopMatrix();

        // Cap the bottom
        gluDisk(quad, 0.0f, radius, 30, 1);
    }

    // Draw one section of a pipe (either top or bottom)
    void drawPipeSection(GLUquadric *quad, float radius, float height, bool top)
    {
        glPushMatrix();
        if (top)

            // glRotatef(-90, 1, 0, 0); // Top pipe faces downward
            myRotatef(-90, 1, 0, 0);
        else
            // glRotatef(90, 1, 0, 0);  // Bottom pipe faces upward
            myRotatef(90, 1, 0, 0);

        drawCylinder(quad, radius, height);

        // Draw a collar/rim at the opening
        glPushMatrix();
        drawCylinder(quad, radius * 1.2f, 0.5f);
        glPopMatrix();
        glPopMatrix();
    }

    // Draw the full pipe pair (top and bottom)
    void drawPipe(float decremento, bool lavenderHaze)
    {
        glPushMatrix();
        // Move pipes along the x-axis based on decrement value
        // glTranslatef(getXCoord() - decremento, getYCoord(), getZCoord());
        myTranslatef(getXCoord() - decremento, getYCoord(), getZCoord());

        // Pipe color
        if (lavenderHaze)
            glColor3f(0.8f, 0.5f, 0.8f);
        else
            glColor3f(0.0f, 1.0f, 0.0f);

        // Create a new quadric object for the cylinders
        GLUquadric *quad = gluNewQuadric();

        // Top pipe
        glPushMatrix();
        // glTranslatef(0.0f, gap / 2, 0.0f);
        myTranslatef(0.0f, gap / 2, 0.0f);
        drawPipeSection(quad, 0.5f, 15.0f, true);
        glPopMatrix();

        // Bottom pipe
        glPushMatrix();
        // glTranslatef(0.0f, -gap / 2, 0.0f);
        myTranslatef(0.0f, -gap / 2, 0.0f);
        drawPipeSection(quad, 0.5f, 15.0f, false);
        glPopMatrix();

        // Clean up quadric object
        gluDeleteQuadric(quad);
        glPopMatrix();
    }
};