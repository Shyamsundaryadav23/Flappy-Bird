// #ifdef __APPLE__
//     #define GL_SILENCE_DEPRECATION
//     #include <GLUT/glut.h>
//     #include <OpenGL/gl.h>
//     #include <OpenGL/glu.h>
// #else
//     #include <GL/freeglut.h>
//     #include <GL/gl.h>
//     #include <GL/glu.h>
// #endif

// #include <iostream>
// #include <stdio.h>

// class Object{
// private:
//     float xCoord;  
//     float yCoord;  
//     float zCoord; 
    
// public:
//     Object() : xCoord(0.0f), yCoord(0.0f), zCoord(0.0f) {}

//     Object(float x, float y, float z) : xCoord(x), yCoord(y), zCoord(z) {}
    
//     float getXCoord() const {
//         return xCoord;
//     }

//     float getYCoord() const {
//         return yCoord;
//     }

//     float getZCoord() const {
//         return zCoord;
//     }

//     void setXCoord(float x) {
//         xCoord = x;
//     }

//     void setYCoord(float y) {
//         yCoord = y;
//     }

//     void setZCoord(float z) {
//         zCoord = z;
//     }
// };

// class Player : public Object {
// private:
//     bool isJumping;

// public:
//     Player() : Object(), isJumping(false) {}

//     Player(float x, float y, float z, bool jumping) : Object(x, y, z), isJumping(jumping) {}

//     bool getIsJumping() const {
//         return isJumping;
//     }

//     void setIsJumping(bool jumping) {
//         isJumping = jumping;
//     }
 	
//  	void drawPlayer(bool lavenderHaze){
//  		glPushMatrix();
// 			glTranslatef(getXCoord(), getYCoord(), getZCoord());
// 			if(lavenderHaze){
// 				glPushMatrix();
// 					glScalef(0.7, 0.7, 0.7);
// 					glColor3f(0.4f, 0.25f, 0.4f);
// 					glutWireSphere(0.7 , 15, 15);
// 				glPopMatrix();
// 				glPushMatrix();
// 					glColor3f(0.8f, 0.5f, 0.8f);
// 					glScalef(4.0, 4.0, 4.0);
// 					glutWireDodecahedron();
// 					glPushMatrix();
// 						glScalef(0.8, 0.8, 0.8);
// 						glutWireDodecahedron();
// 					glPopMatrix();
// 					glPushMatrix();
// 						glScalef(0.5, 0.5, 0.5);
// 						glutWireDodecahedron();
// 					glPopMatrix();
// 				glPopMatrix();
				
// 			}
// 			glColor3f(0.85f, 0.85f, 0.0f);
// 	    	//glutSolidSphere(0.22f, 20, 20);
// 	    	glPushMatrix();
// 	    		glScalef(0.14, 0.12, 0.14);
// 	    		glutSolidDodecahedron();
// 	    	glPopMatrix();
// 	    	// Asinha
// 	    	glPushMatrix();
// 	    		glTranslatef(-0.04f, 0.f, 0.18f);
// 	    		glColor3f(1.0f, 1.0f, 1.0f);
// 	    		glutSolidCube(0.19f);
// 	    	glPopMatrix();
	    	
// 	    	// Branco do olho direito
// 	    	glPushMatrix();
// 	    		glTranslatef(0.18f, 0.08f, 0.05f);
// 	    		glColor3f(1.0f, 1.0f, 1.0f);
// 	    		glutSolidCube(0.08f);
// 	    		// Preto do olho
// 		    	glPushMatrix();
// 		    		glTranslatef(0.02f, 0.0f, 0.0f);
// 		    		glColor3f(0.0f, 0.0f, 0.0f);
// 		    		glutSolidCube(0.045f);
// 		    	glPopMatrix();
// 	    	glPopMatrix();
	    	
// 	    	//Branco do olho esquerdo
// 	    	glPushMatrix();
// 	    		glTranslatef(0.18f, 0.08f, -0.05f);
// 	    		glColor3f(1.0f, 1.0f, 1.0f);
// 	    		glutSolidCube(0.08f);
// 	    		// Preto do olho
// 		    	glPushMatrix();
// 		    		glTranslatef(0.02f, 0.0f, 0.0f);
// 		    		glColor3f(0.0f, 0.0f, 0.0f);
// 		    		glutSolidCube(0.045f);
// 		    	glPopMatrix();
// 	    	glPopMatrix();
	    	
// 	    	//Boca
// 	    	glPushMatrix();
// 	    		glTranslatef(0.22f, -0.03f, 0.0f);
// 	    		glColor3f(1.0f, 0.0f, 0.0f);
// 	    		glutSolidCube(0.14f);
// 	    	glPopMatrix();
	    	
// 	    glPopMatrix();
// 	}
    
// };

// class Pipe : public Object {
// private:
// 	float gap;
	
// public:
//     Pipe() : Object() {}

//     Pipe(float x, float y, float z, float hole) : Object(x, y, z), gap(hole) {}

// 	void drawPipe(float decremento, bool lavenderHaze){
// 		glPushMatrix();
// 			glTranslatef(getXCoord(), getYCoord(), getZCoord());
// 			glColor3f(0.0f, 1.0f, 0.0f);
// 			if(lavenderHaze){
// 				glColor3f(0.8f, 0.5f, 0.8f);
// 			}
		
// 			//Metade de cima
// 			glPushMatrix();
// 				glTranslatef(0.0, gap/2, 0.0);
// 				glBegin(GL_QUADS);
// 				    // Face frontal
// 				    glNormal3f(0.f, 0.f, 1.f);
// 				    glVertex3f(0.5, 0.0, 0.5);
// 				    glVertex3f(0.5, 15.0, 0.5);
// 				    glVertex3f(-0.5, 15.0, 0.5);
// 				    glVertex3f(-0.5, 0.0, 0.5);
				
// 				    // Face traseira
// 				    glNormal3f(0.f, 0.f, -1.f);
// 				    glVertex3f(0.5, 0.0, -0.5);
// 				    glVertex3f(0.5, 15.0, -0.5);
// 				    glVertex3f(-0.5, 15.0, -0.5);
// 				    glVertex3f(-0.5, 0.0, -0.5);
				
// 				    // Face superior
// 				    glNormal3f(0.f, 1.f, 0.f);
// 				    glVertex3f(0.5, 15.0, 0.5);
// 				    glVertex3f(0.5, 15.0, -0.5);
// 				    glVertex3f(-0.5, 15.0, -0.5);
// 				    glVertex3f(-0.5, 15.0, 0.5);
				
// 				    // Face inferior
// 				    glNormal3f(0.f, -1.f, 0.f);
// 				    glVertex3f(0.5, 0.0, 0.5);
// 				    glVertex3f(0.5, 0.0, -0.5);
// 				    glVertex3f(-0.5, 0.0, -0.5);
// 				    glVertex3f(-0.5, 0.0, 0.5);
				
// 				    // Face esquerda
// 				    glNormal3f(-1.f, 0.f, 0.f);
// 				    glVertex3f(-0.5, 0.0, 0.5);
// 				    glVertex3f(-0.5, 15.0, 0.5);
// 				    glVertex3f(-0.5, 15.0, -0.5);
// 				    glVertex3f(-0.5, 0.0, -0.5);
				
// 				    // Face direita
// 				    glNormal3f(1.f, 0.f, 0.f);
// 				    glVertex3f(0.5, 0.0, 0.5);
// 				    glVertex3f(0.5, 15.0, 0.5);
// 				    glVertex3f(0.5, 15.0, -0.5);
// 				    glVertex3f(0.5, 0.0, -0.5);					
// 				glEnd();
// 			glPopMatrix();
			
// 			// Metade de baixo
// 			glPushMatrix();
// 				glTranslatef(0.0, -gap/2, 0.0);
// 				glBegin(GL_QUADS);
// 				    // Face frontal
// 				    glNormal3f(0.f, 0.f, 1.f);
// 				    glVertex3f(0.5, 0.0, 0.5);
// 				    glVertex3f(0.5, -15.0, 0.5);
// 				    glVertex3f(-0.5, -15.0, 0.5);
// 				    glVertex3f(-0.5, 0.0, 0.5);
				
// 				    // Face traseira
// 				    glNormal3f(0.f, 0.f, -1.f);
// 				    glVertex3f(0.5, 0.0, -0.5);
// 				    glVertex3f(0.5, -15.0, -0.5);
// 				    glVertex3f(-0.5, -15.0, -0.5);
// 				    glVertex3f(-0.5, 0.0, -0.5);
				
// 				    // Face superior
// 				    glNormal3f(0.f, 1.f, 0.f);
// 				    glVertex3f(0.5, -15.0, 0.5);
// 				    glVertex3f(0.5, -15.0, -0.5);
// 				    glVertex3f(-0.5, -15.0, -0.5);
// 				    glVertex3f(-0.5, -15.0, 0.5);
				
// 				    // Face inferior
// 				    glNormal3f(0.f, -1.f, 0.f);
// 				    glVertex3f(0.5, 0.0, 0.5);
// 				    glVertex3f(0.5, 0.0, -0.5);
// 				    glVertex3f(-0.5, 0.0, -0.5);
// 				    glVertex3f(-0.5, 0.0, 0.5);
				
// 				    // Face esquerda
// 				    glNormal3f(-1.f, 0.f, 0.f);
// 				    glVertex3f(-0.5, 0.0, 0.5);
// 				    glVertex3f(-0.5, -15.0, 0.5);
// 				    glVertex3f(-0.5, -15.0, -0.5);
// 				    glVertex3f(-0.5, 0.0, -0.5);
				
// 				    // Face direita]
// 				    glNormal3f(1.f, 0.f, 0.f);
// 				    glVertex3f(0.5, 0.0, 0.5);
// 				    glVertex3f(0.5, -15.0, 0.5);
// 				    glVertex3f(0.5, -15.0, -0.5);
// 				    glVertex3f(0.5, 0.0, -0.5);					
// 				glEnd();
// 			glPopMatrix();
// 	    glPopMatrix();		
// 	}
// };

//------------------

#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
    #include <GLUT/glut.h>
    #include <OpenGL/gl.h>
    #include <OpenGL/glu.h>
#else
    #include <GL/freeglut.h>
    #include <GL/gl.h>
    #include <GL/glu.h>
#endif

#include <iostream>
#include <cmath>

class Object {
protected:
    float xCoord, yCoord, zCoord;
public:
    Object() : xCoord(0), yCoord(0), zCoord(0) {}
    Object(float x, float y, float z) : xCoord(x), yCoord(y), zCoord(z) {}

    float getXCoord() const { return xCoord; }
    float getYCoord() const { return yCoord; }
    float getZCoord() const { return zCoord; }

    void setXCoord(float x) { xCoord = x; }
    void setYCoord(float y) { yCoord = y; }
    void setZCoord(float z) { zCoord = z; }
};

class Player : public Object {
private:
    bool isJumping;
    float wingAngle;  // For flapping animation

public:
    Player() : Object(), isJumping(false), wingAngle(0.0f) {}
    Player(float x, float y, float z, bool jumping) : Object(x, y, z), isJumping(jumping), wingAngle(0.0f) {}

    bool getIsJumping() const { return isJumping; }
    void setIsJumping(bool jumping) { isJumping = jumping; }

    void updateWing() {
        wingAngle += 3.0f;
        if (wingAngle > 30.0f) wingAngle = -30.0f;
    }

    void drawPlayer(bool lavenderHaze) {
        glPushMatrix();
        glTranslatef(xCoord, yCoord, zCoord);

        // Body
        glColor3f(0.85f, 0.85f, 0.0f); // yellow
        if (lavenderHaze) glColor3f(0.8f, 0.5f, 0.8f);
        glutSolidSphere(0.22f, 20, 20);

        // Beak
        glPushMatrix();
            glColor3f(1.0f, 0.5f, 0.0f);
            glTranslatef(0.25f, 0.0f, 0.0f);
            glRotatef(90, 0, 1, 0);
            glutSolidCone(0.08, 0.2, 20, 20);
        glPopMatrix();

        // Eyes
        float eyeOffsetY = 0.08f;
        float eyeOffsetZ = 0.05f;

        // Right eye
        glPushMatrix();
            glTranslatef(0.18f, eyeOffsetY, eyeOffsetZ);
            glColor3f(1.0f,1.0f,1.0f);
            glutSolidSphere(0.04, 10, 10);
            glPushMatrix();
                glColor3f(0.0f,0.0f,0.0f);
                glTranslatef(0.015f, 0.0f, 0.0f);
                glutSolidSphere(0.022f, 10, 10);
            glPopMatrix();
        glPopMatrix();

        // Left eye
        glPushMatrix();
            glTranslatef(0.18f, eyeOffsetY, -eyeOffsetZ);
            glColor3f(1.0f,1.0f,1.0f);
            glutSolidSphere(0.04, 10, 10);
            glPushMatrix();
                glColor3f(0.0f,0.0f,0.0f);
                glTranslatef(0.015f, 0.0f, 0.0f);
                glutSolidSphere(0.022f, 10, 10);
            glPopMatrix();
        glPopMatrix();

        // Mouth
        glPushMatrix();
            glTranslatef(0.22f, -0.03f, 0.0f);
            glColor3f(1.0f,0.0f,0.0f);
            glutSolidCube(0.14f);
        glPopMatrix();

        // Wings
        glColor3f(1.0f,1.0f,0.0f);
        if (lavenderHaze) glColor3f(0.6f,0.4f,0.6f);

        // Right wing
        glPushMatrix();
            glTranslatef(-0.05f, 0.0f, 0.18f);
            glRotatef(wingAngle, 1, 0, 0);
            glScalef(0.15, 0.05, 0.3);
            glutSolidSphere(1.0, 10, 10);
        glPopMatrix();

        // Left wing
        glPushMatrix();
            glTranslatef(-0.05f, 0.0f, -0.18f);
            glRotatef(-wingAngle, 1, 0, 0);
            glScalef(0.15, 0.05, 0.3);
            glutSolidSphere(1.0, 10, 10);
        glPopMatrix();

        updateWing();
        glPopMatrix();
    }
};

class Pipe : public Object {
private:
    float gap;

public:
    Pipe() : Object() {}
    Pipe(float x, float y, float z, float hole) : Object(x, y, z), gap(hole) {}

	void drawCylinder(GLUquadric* quad, float radius, float height) {
    // Cylinder body
    gluCylinder(quad, radius, radius, height, 30, 5);

    // Cap the top
    glPushMatrix();
        glTranslatef(0.0f, 0.0f, height);
        gluDisk(quad, 0.0f, radius, 30, 1);
    glPopMatrix();

    // Cap the bottom
    gluDisk(quad, 0.0f, radius, 30, 1);
}

void drawPipeSection(GLUquadric* quad, float radius, float height, bool top) {
    // Main pipe
    glPushMatrix();
        if (top)
            glRotatef(-90, 1, 0, 0); // top pipe faces down
        else
            glRotatef(90, 1, 0, 0);  // bottom pipe faces up

        drawCylinder(quad, radius, height);

        // Draw the rim (collar)
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.0f);
            drawCylinder(quad, radius * 1.2f, 0.5f); // wider, shorter cylinder
        glPopMatrix();
    glPopMatrix();
}


    void drawPipe(float decremento, bool lavenderHaze) {
    glPushMatrix();
        // Move pipes along x-axis
        glTranslatef(getXCoord() - decremento, getYCoord(), getZCoord());

        // Color
        if (lavenderHaze)
            glColor3f(0.8f, 0.5f, 0.8f);
        else
            glColor3f(0.0f, 1.0f, 0.0f);

        GLUquadric* quad = gluNewQuadric();

        // Top pipe
        glPushMatrix();
            glTranslatef(0.0f, gap / 2, 0.0f);
            drawPipeSection(quad, 0.5f, 15.0f, true);
        glPopMatrix();

        // Bottom pipe
        glPushMatrix();
            glTranslatef(0.0f, -gap / 2, 0.0f);
            drawPipeSection(quad, 0.5f, 15.0f, false);
        glPopMatrix();

        gluDeleteQuadric(quad);
    glPopMatrix();
}
};
