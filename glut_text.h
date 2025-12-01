/*
 * Computer Graphics
 * Example Code: Library to draw text in a GLUT/OpenGL window
 */

#ifndef glut_text_h
#define glut_text_h

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

#include <string>
#include <sstream>

/*
 * Default parameters
 */
#define SCALE 0.0007
#define LINE_WIDTH 1.0
GLvoid *font_bitmap = GLUT_BITMAP_HELVETICA_18;
GLvoid *font_stroke = GLUT_STROKE_ROMAN;

// Create the namespace 'my' with the declaration of the function signature 'to_string'
namespace my
{
    template <typename T>
    std::string to_string(const T &value);
}

#if (__cplusplus >= 201103L) // Check the C++ compiler version
using std::to_string;        // Use std::to_string if version is C++11 or higher
#else
using my::to_string; // Use my::to_string otherwise
#endif

/*
 * Converts numbers to std::string
 */
template <typename T>
std::string my::to_string(const T &value)
{
    std::ostringstream s;
    s << value;
    return s.str();
}

/*
 * Draw bitmap text at position (x, y)
 */
void draw_text_bitmap(float x, float y, std::string text, void *font = font_bitmap)
{
    glRasterPos2f(x, y);
    for (char *i = (char *)text.c_str(); *i; i++)
    {                                  // for C++03
        glutBitmapCharacter(font, *i); // draw each character
    }
}

/*
 * Draw stroke text at position (x, y)
 */
void draw_text_stroke(float x, float y, std::string text, float scale = SCALE, float lineWidth = LINE_WIDTH, void *font = font_stroke)
{
    glPushMatrix();
    glTranslatef(x, y, 0);         // move to position
    glScalef(scale, scale, scale); // set font size
    glLineWidth(lineWidth);        // set font line thickness
    for (char *i = (char *)text.c_str(); *i; i++)
    {
        glutStrokeCharacter(font, *i); // draw each character
    }
    glPopMatrix();
}

#endif /* glut_text_h */