#ifndef TRANSFORMATIONS_H
#define TRANSFORMATIONS_H

#include <GL/freeglut.h>
#include <iostream>
#include <cmath>
using namespace std;

// ===============================
// Custom Transformation Utilities
// ===============================

// Creates an identity 4x4 matrix
inline void makeIdentity(float M[16])
{
    for (int i = 0; i < 16; i++)
        M[i] = 0.0f;
    M[0] = M[5] = M[10] = M[15] = 1.0f;
}

// Multiply two 4x4 matrices: result = A * B
inline void multiplyMatrix(float result[16], const float A[16], const float B[16])
{
    float temp[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
        {
            temp[i * 4 + j] = 0;
            for (int k = 0; k < 4; k++)
                temp[i * 4 + j] += A[i * 4 + k] * B[k * 4 + j];
        }
    for (int i = 0; i < 16; i++)
        result[i] = temp[i];
}

// -------------------------------------------
// myTranslatef – works like glTranslatef()
// -------------------------------------------
inline void myTranslatef(float tx, float ty, float tz)
{
    float T[16];
    makeIdentity(T);
    T[12] = tx;       // X translation
    T[13] = ty;       // Y translation
    T[14] = tz;       // Z translation
    glMultMatrixf(T); // Apply to current model matrix
}

// -------------------------------------------
// myScalef – works like glScalef()
// -------------------------------------------
inline void myScalef(float sx, float sy, float sz)
{
    float S[16];
    makeIdentity(S);
    S[0] = sx;  // X scale
    S[5] = sy;  // Y scale
    S[10] = sz; // Z scale
    glMultMatrixf(S);
}

// -------------------------------------------
// myRotatef – works like glRotatef()
// -------------------------------------------
// Rotation about arbitrary axis (x, y, z)
inline void myRotatef(float angle, float x, float y, float z)
{
    float R[16];
    makeIdentity(R);

    float rad = angle * M_PI / 180.0f;
    float c = cos(rad);
    float s = sin(rad);

    // Normalize axis
    float mag = sqrt(x * x + y * y + z * z);
    if (mag == 0)
        return;
    x /= mag;
    y /= mag;
    z /= mag;

    R[0] = x * x * (1 - c) + c;
    R[4] = x * y * (1 - c) - z * s;
    R[8] = x * z * (1 - c) + y * s;
    R[1] = y * x * (1 - c) + z * s;
    R[5] = y * y * (1 - c) + c;
    R[9] = y * z * (1 - c) - x * s;
    R[2] = z * x * (1 - c) - y * s;
    R[6] = z * y * (1 - c) + x * s;
    R[10] = z * z * (1 - c) + c;

    glMultMatrixf(R);
}

#endif