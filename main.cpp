
// Platform-specific includes for OpenGL and GLUT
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

// Standard libraries
#include <iostream>
#include <stdio.h>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <cmath>

// Project-specific includes (external helper/source files)
#include "Object.cpp"     // Player and Pipe classes (expect appropriate interface)
#include "LinkedList.cpp" // Custom linked list for pipe management
#include "glut_text.h"    // Utility for drawing text on-screen
#include "HighlightZones.h" // Scanline highlight zone utilities

using namespace std;

// -----------------------------
// Data structures & globals
// -----------------------------

// Struct to store mountain coordinates for background rendering
struct Montanha
{
    vector<float> coordenadas_x;
    vector<float> coordenadas_y;
};
Montanha montanha; // Generated mountain coordinates

// Highlight zones (scanline-fill polygons for 2D overlay)
vector<Zone> highlightZones;

// -----------------------------
// Player coordinates and edges
// -----------------------------
float xPlayer = -3.5f, yPlayer = 0.0f, zPlayer = 0.0f;
float xEP = xPlayer;       // Player left edge (used for collision)
float xDP = xPlayer + 0.4f; // Player right edge

// -----------------------------
// Physics & game tuning
// -----------------------------
double gravity = 0.0015f;      // Downward acceleration applied per tick
double jumpStrength = 0.04f;   // Initial jump velocity when pressing space
double newJumpStrength = jumpStrength; // used when resetting game
double decremento = -0.02f;    // Speed at which pipes move left (negative)

// General gameplay metrics
int score = 0;
int scoreScreen = 0;
int scoreLavender = 20; // special counter used for lavender haze visuals
int highscore = 0;

// Special effect / mode variables
int chaosSeed = 0;      // random seed to decide when chaos occurs
int chaosDuration = 0;  // how long chaos remains
int stopChaos = 0;      // helper flag
int crono = 0;          // timer helper

// Game states
bool gameOver = false;
bool chaosMode = false;
bool change = false;           // used to alternate lighting
bool newHS = false;            // new high score flag
bool showGameOverScreen = false;
bool lavenderHaze = false;     // special invincibility visual or mode

int backgroundMode = 0; // 0=mountain, 1=forest, 2=city

// -----------------------------
// Lighting (two presets: normal vs chaos)
// -----------------------------
float globalAmb0[] = {0.5f, 0.5f, 0.5f, 1.f}; // ambient for normal
float light0[4][4] = {
    {0.1f, 0.1f, 0.1f, 1.f}, // ambient
    {0.8f, 0.8f, 0.8f, 1.f}, // diffuse
    {1.f, 1.f, 1.f, 1.f},    // specular
    {3.0f, 1.5f, 2.0f, 1.f}  // position
};

// Chaos / dark lighting preset
float globalAmb1[] = {0.05f, 0.05f, 0.05f, 0.5f};
float light1[4][4] = {
    {0.05f, 0.05f, 0.05f, 0.5f},
    {0.8f, 0.8f, 0.8f, 1.f},
    {1.f, 1.f, 1.f, 1.f},
    {12.0f, 1.0f, 0.0f, 1.f}};

// -----------------------------
// Sun animation (for mountain background)
// -----------------------------
float sunAngle = 0.0f; // degree angle along circular path
float sunSpeed = 0.1f; // degrees per update tick

// -----------------------------
// City background building cache
// -----------------------------
bool buildingsInitialized = false;
float buildingHeights[7]; // stored random heights for seven building positions

// Pipes and UI
float gap = 1.5f;         // vertical gap between top and bottom pipe halves
float reshape_ratio = 1.0f;

// -----------------------------
// Function declarations (kept forward for easy navigation)
// -----------------------------
void init(void);
void keyboard(unsigned char key, int x, int y);
void display(void);
void reshape(int w, int h);
void update(int value);
float randomNumber(float min, float max);
Montanha generate();
void setupHighlightZones();
void resetGame();
void drawBackground(bool chaosMode);
void changeLighting(bool chaosMode);
void renderBitmapString(float x, float y, void *font, const string &str);
bool cohenSutherlandClip(float &x1, float &y1, float &x2, float &y2);

// Create Player and pipe list objects (from Object.cpp and LinkedList.cpp)
Player player = Player(xPlayer, yPlayer, zPlayer, false);
LinkedList<Pipe> pipeList;

// -----------------------------
// Entry point
// - Initialize globals, GLUT, and register callbacks
// -----------------------------
int main(int argc, char **argv)
{
    // Seed RNG for any randomness (mountains, pipe heights, chaos timing)
    srand(static_cast<unsigned int>(time(NULL)));
    chaosSeed = static_cast<int>(randomNumber(8, 16)); // initial chaos seed range
    montanha = generate(); // pre-generate mountain coordinates

    setupHighlightZones(); // populate highlightZones for scanline fill

    // GLUT initialization + window
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glEnable(GL_DEPTH_TEST); // enable depth testing globally
    glutInitWindowSize(1200, 675);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Flappy Bird 3D Game");

    // Add initial pipes to the list (x positions spaced out)
    pipeList.enqueue(Pipe(0, randomNumber(-2.0f, 2.0f), 0, gap));
    pipeList.enqueue(Pipe(4, randomNumber(-2.0f, 2.0f), 0, gap));
    pipeList.enqueue(Pipe(8, randomNumber(-2.0f, 2.0f), 0, gap));

    // Register GLUT callbacks
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);
    glutTimerFunc(25, update, 0); // update loop timer (initial call)

    init(); // OpenGL lighting and background initialization

    glutMainLoop(); // start event loop
    return 0;
}

// -----------------------------
// OpenGL initial setup (lighting & clear color)
// -----------------------------
void init(void)
{
    // Background clear color (sky)
    glClearColor(0.19f, 0.75f, 0.87f, 1.0);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);

    // Set ambient/light properties
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, &light0[0][0]);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, &light0[1][0]);
    glLightfv(GL_LIGHT0, GL_SPECULAR, &light0[2][0]);
    glLightfv(GL_LIGHT0, GL_POSITION, &light0[3][0]);
}

// -----------------------------
// Window reshape / camera projection
// - Maintain 3D perspective and initial camera location
// -----------------------------
void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // 30° FOV, aspect ratio match window, near/far clipping planes
    gluPerspective(30.0, (float)w / (float)h, 5.0, 50.0);

    // Provide a default camera transform for the projection matrix (static look)
    gluLookAt(0.0, 1.0, 9.0,   // eye position
              0.0, 0.0, 0.0,   // center
              0.0, 1.0, 0.0);  // up vector

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ======================================================
// ==============  BRESENHAM LINE ALGORITHM ==============
// - Integer incremental algorithm to rasterize a line
// - Draws single GL_POINTS for each calculated pixel
// ======================================================
void bresenhamLine(int x1, int y1, int x2, int y2, float color[3])
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (true)
    {
        // draw current pixel
        glColor3f(color[0], color[1], color[2]);
        glBegin(GL_POINTS);
        glVertex2i(x1, y1);
        glEnd();

        // finish when reached the end point
        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * err;
        if (e2 > -dy)
        {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            y1 += sy;
        }
    }
}

// ======================================================
// ==============  MIDPOINT CIRCLE ALGORITHM =============
// - Uses decision parameter d = 1 - r (standard midpoint)
// - Writes 8 symmetric pixels per step using GL_POINTS
// ======================================================
void midpointCircle(int xc, int yc, int r, float color[3])
{
    int x = 0;
    int y = r;
    int d = 1 - r; // initial decision parameter

    while (x <= y)
    {
        glColor3f(color[0], color[1], color[2]);

        glBegin(GL_POINTS);
        // 8-way symmetry: draw corresponding points in each octant
        glVertex2i(xc + x, yc + y);
        glVertex2i(xc - x, yc + y);
        glVertex2i(xc + x, yc - y);
        glVertex2i(xc - x, yc - y);
        glVertex2i(xc + y, yc + x);
        glVertex2i(xc - y, yc + x);
        glVertex2i(xc + y, yc - x);
        glVertex2i(xc - y, yc - x);
        glEnd();

        // Update decision parameter and step
        if (d < 0)
        {
            d += 2 * x + 3;
        }
        else
        {
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

// ======================================================
// ==============  FILLED CIRCLE USING TRIANGLE_FAN ======
// ======================================================
void fill(int xc, int yc, int r, float color[3])
{
    glColor3fv(color);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2i(xc, yc); // center
    // Step around circle using small angle increments
    for (int angle = 0; angle <= 360; angle += 3)
    {
        float rad = angle * 3.14159265f / 180.0f;
        int x = xc + static_cast<int>(r * cos(rad));
        int y = yc + static_cast<int>(r * sin(rad));
        glVertex2i(x, y);
    }
    glEnd();
}

// ======================================================
// ==============  2D TREE USING CIRCLE + LINES ==========
// - Drawn in 2D overlay mode by callers (scale/translate applied beforehand)
// ======================================================
void drawRealisticTree2D(int x, int y, int trunkHeight = 120, int crownRadius = 40)
{
    // Colors
    float trunkColor[3] = {0.45f, 0.25f, 0.1f}; // brown
    float leafColor[3] = {0.0f, 0.6f, 0.0f};    // green
    float outlineColor[3] = {0.0f, 0.0f, 0.0f}; // black outline

    int trunkWidth = 20;

    // Trunk coordinates (filled rectangle)
    int x1 = x - trunkWidth / 2, y1 = y;
    int x2 = x + trunkWidth / 2, y2 = y + trunkHeight;

    // Fill trunk
    glColor3fv(trunkColor);
    glBegin(GL_POLYGON);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();

    // Outline trunk using Bresenham lines
    bresenhamLine(x1, y1, x1, y2, outlineColor);
    bresenhamLine(x2, y1, x2, y2, outlineColor);
    bresenhamLine(x1, y1, x2, y1, outlineColor);
    bresenhamLine(x1, y2, x2, y2, outlineColor);

    // Leaf (crown) center
    int cx = x;
    int cy = y + trunkHeight + 10;

    
    fill(cx, cy, crownRadius, leafColor);
    fill(cx - crownRadius / 2, cy - 10, crownRadius - 5, leafColor);
    fill(cx + crownRadius / 2, cy - 10, crownRadius - 5, leafColor);

    // outlines for leaf edges (1-pixel wide)
    midpointCircle(cx, cy, crownRadius, outlineColor);
    midpointCircle(cx - crownRadius / 2, cy - 10, crownRadius - 5, outlineColor);
    midpointCircle(cx + crownRadius / 2, cy - 10, crownRadius - 5, outlineColor);
}

// -----------------------------
// Draw a ground zone using HighlightZones scanline fill helpers
// - This switches to orthographic 2D overlay space, calls drawHighlightZones,
//   then restores the projection/modelview matrices.
// -----------------------------
void drawGroundZone(float startX, float endX, float baseY, float height)
{
    Zone ground;
    ground.x = {startX, endX, endX, startX};
    ground.y = {baseY, baseY, baseY + height, baseY + height};

    // Ground color
    ground.r = 0.25f;
    ground.g = 0.6f;
    ground.b = 0.25f;

    vector<Zone> zones = {ground};

    // Save the 3D projection matrix, switch to 2D screen coords
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Fill polygons (scanline)
    drawHighlightZones(zones);

    // Outline for clarity in overlay coords
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    for (size_t i = 0; i < ground.x.size(); ++i)
        glVertex2f(ground.x[i], ground.y[i]);
    glEnd();

    // Restore matrices
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

// // -----------------------------
// // - Utility used by sun drawing
// // -----------------------------
// void drawFilledCircle_TF(int cx, int cy, int r, float color[3])
// {
//     glColor3fv(color);
//     glBegin(GL_TRIANGLE_FAN);
//     glVertex2i(cx, cy); // center
//     for (int angle = 0; angle <= 360; angle += 4)
//     {
//         float theta = angle * 3.14159265f / 180.0f;
//         int x = cx + static_cast<int>(r * cos(theta));
//         int y = cy + static_cast<int>(r * sin(theta));
//         glVertex2i(x, y);
//     }
//     glEnd();
// }

struct Edge {
    float x1, y1, x2, y2;
};

// Generic scanline fill 
void scanlineFilling(const vector<float>& x, const vector<float>& y, float color[3])
{
    if (x.size() < 3 || y.size() < 3)
        return;

    float ymin = y[0], ymax = y[0];
    for (size_t i = 1; i < y.size(); ++i)
    {
        ymin = min(ymin, y[i]);
        ymax = max(ymax, y[i]);
    }

    // Fill between ymin and ymax
    for (int scanY = static_cast<int>(ymin); scanY <= static_cast<int>(ymax); ++scanY)
    {
        vector<float> intersections;

        for (size_t i = 0; i < x.size(); ++i)
        {
            size_t j = (i + 1) % x.size();
            float x1 = x[i], y1 = y[i];
            float x2 = x[j], y2 = y[j];

            if (y1 == y2)
                continue; // ignore horizontal edges

            if ((scanY >= min(y1, y2)) && (scanY < max(y1, y2)))
            {
                float xIntersect = x1 + (scanY - y1) * (x2 - x1) / (y2 - y1);
                intersections.push_back(xIntersect);
            }
        }

        sort(intersections.begin(), intersections.end());

        glColor3fv(color);
        glBegin(GL_POINTS);
        for (size_t k = 0; k + 1 < intersections.size(); k += 2)
        {
            int xStart = static_cast<int>(ceil(intersections[k]));
            int xEnd = static_cast<int>(floor(intersections[k + 1]));
            for (int xi = xStart; xi <= xEnd; ++xi)
                glVertex2i(xi, scanY);
        }
        glEnd();
    }
}
// -----------------------------
// Draw sun: filled circle + rim + rays
// - Uses bresenhamLine for rays clipped by Cohen-Sutherland routine
// -----------------------------
// void drawSolidSun(int cx, int cy, int radius)
// {
//     float sunColor[3] = {1.0f, 0.84f, 0.0f};
//     float rimColor[3] = {1.0f, 0.8f, 0.0f};
//     float rayColor[3] = {1.0f, 1.0f, 1.0f};

//     // Fill
//     drawFilledCircle_TF(cx, cy, radius, sunColor);

//     // Rim (1-pixel outline)
//     midpointCircle(cx, cy, radius, rimColor) ;

//     // Rays with clipping
//     int rayLength = radius + 25;
//     for (int a = 0; a < 360; a += 30)
//     {
//         float ang = a * 3.14159265f / 180.0f;
//         float x1 = cx + (radius * cos(ang));
//         float y1 = cy + (radius * sin(ang));
//         float x2 = cx + (rayLength * cos(ang));
//         float y2 = cy + (rayLength * sin(ang));

//         // Clip to keep rays inside renderable window/overlay
//         if (cohenSutherlandClip(x1, y1, x2, y2))
//         {
//             bresenhamLine(static_cast<int>(x1), static_cast<int>(y1),
//                           static_cast<int>(x2), static_cast<int>(y2),
//                           rayColor);
//         }
//     }
// }

void drawSolidSun(int cx, int cy, int radius)
{
    float sunColor[3] = {1.0f, 0.84f, 0.0f};
    float rimColor[3] = {1.0f, 0.8f, 0.0f};
    float rayColor[3] = {1.0f, 1.0f, 1.0f};

    // ---- Create circle polygon points for scanline fill ----
    vector<float> xPoints, yPoints;
    for (int angle = 0; angle < 360; angle += 2)
    {
        float rad = angle * 3.14159265f / 180.0f;
        float x = cx + radius * cos(rad);
        float y = cy + radius * sin(rad);
        xPoints.push_back(x);
        yPoints.push_back(y);
    }

    // ---- Fill circle interior using scanline fill ----
    scanlineFilling(xPoints, yPoints, sunColor);

    // ---- Draw rim (outline circle) ----
    midpointCircle(cx, cy, radius, rimColor);

    // ---- Draw sun rays with clipping ----
    int rayLength = radius + 25;
    for (int a = 0; a < 360; a += 30)
    {
        float ang = a * 3.14159265f / 180.0f;
        float x1 = cx + (radius * cos(ang));
        float y1 = cy + (radius * sin(ang));
        float x2 = cx + (rayLength * cos(ang));
        float y2 = cy + (rayLength * sin(ang));

        if (cohenSutherlandClip(x1, y1, x2, y2))
        {
            bresenhamLine(static_cast<int>(x1), static_cast<int>(y1),
                          static_cast<int>(x2), static_cast<int>(y2),
                          rayColor);
        }
    }
}

// -----------------------------
// drawBackground: selects one of three backgrounds
// - mountain (with sun + clouds), forest (2D tree overlays), city (blocks)
// - chaosMode and lavenderHaze modify visuals
// -----------------------------
void drawBackground(bool chaosMode)
{
    // Quick override for chaos mode: solid dark quad
    if (chaosMode)
    {
        glColor3f(0.02f, 0.14f, 0.02f);
        glBegin(GL_QUADS);
        glVertex3f(-7.0f, 7.0f, -3.0f);
        glVertex3f(7.0f, 7.0f, -3.0f);
        glVertex3f(7.0f, -7.0f, -3.0f);
        glVertex3f(-7.0f, -7.0f, -3.0f);
        glEnd();
        return;
    }

    // If lavenderHaze special visual is active, other background draws may skip
    if (lavenderHaze)
    {
        return;
    }

    // --- Background Mode 0: Mountains + Sun + Clouds ---
    if (backgroundMode == 0)
    {
        // Sun position moves in a small arc using sunAngle
        glPushMatrix();
        float sunX = 4.5f + 1.5f * cos(sunAngle * 3.14159f / 180.0f);
        float sunY = 3.0f + 1.0f * sin(sunAngle * 3.14159f / 180.0f);
        myTranslatef(sunX, sunY, -3.5f);
        myScalef(0.02f, 0.02f, 1.0f); // map to pixel-like coordinates for drawing
        drawSolidSun(0, 0, 40);
        glPopMatrix();

        // Mountains (polygon using generated coordinates)
        glPushMatrix();
        myTranslatef(0.0f, -4.1f, -4.0f);
        myScalef(1.1f, 1.1f, 1.1f);
        glColor3f(0.28f, 0.22f, 0.16f);
        glBegin(GL_POLYGON);
        for (size_t i = 0; i < montanha.coordenadas_x.size(); ++i)
        {
            glVertex2f(montanha.coordenadas_x[i], montanha.coordenadas_y[i]);
        }
        glEnd();
        glPopMatrix();

        // Clouds (simple glut spheres)
        glPushMatrix();
        glColor3f(0.9f, 0.9f, 0.9f);
        myTranslatef(1.4f, 0.5f, -3.0f);
        glutSolidSphere(0.5, 20, 20);
        myTranslatef(0.6f, 0.0f, 0.0f);
        glutSolidSphere(0.45, 20, 20);
        myTranslatef(-1.2f, -0.2f, 0.3f);
        glutSolidSphere(0.4, 20, 20);
        glPopMatrix();

        glPushMatrix();
        glColor3f(0.9f, 0.9f, 0.9f);
        myTranslatef(-4.0f, -1.2f, -3.0f);
        glutSolidSphere(0.7, 20, 20);
        myTranslatef(0.8f, 0.0f, -0.2f);
        glutSolidSphere(0.5, 20, 20);
        myTranslatef(0.6f, 0.0f, 0.2f);
        glutSolidSphere(0.4, 20, 20);
        glPopMatrix();
    }
    // --- Background Mode 1: Forest (2D trees with ground) ---
    else if (backgroundMode == 1)
    {
        glPushMatrix();
        // Draw ground base
        myTranslatef(0.0f, -3.5f, -4.5f);
        myScalef(1.0f, 1.0f, 1.0f);

        glColor3f(0.13f, 0.55f, 0.13f);
        glBegin(GL_POLYGON);
        glVertex3f(-7.0f, 0.0f, 0.0f);
        glVertex3f(7.0f, 0.0f, 0.0f);
        glVertex3f(7.0f, 1.0f, 0.0f);
        glVertex3f(-7.0f, 1.0f, 0.0f);
        glEnd();

        // darker strip for depth
        glColor3f(0.08f, 0.35f, 0.08f);
        glBegin(GL_POLYGON);
        glVertex3f(-7.0f, -0.2f, 0.0f);
        glVertex3f(7.0f, -0.2f, 0.0f);
        glVertex3f(7.0f, 0.0f, 0.0f);
        glVertex3f(-7.0f, 0.0f, 0.0f);
        glEnd();
        glPopMatrix();

       

        // Draw several 2D trees along the horizon using scaling and translation
        for (int i = -6; i <= 6; i += 2)
        {
            glPushMatrix();
            myTranslatef(i, -3.0f, -4.0f);
            myScalef(0.02f, 0.02f, 1.0f);
            drawRealisticTree2D(0, 0, 120, 40);
            glPopMatrix();
        }
    }
    // --- Background Mode 2: City (block buildings) ---
    else if (backgroundMode == 2)
    {
        if (!buildingsInitialized)
        {
            // create some variety in building heights once
            for (int i = 0; i < 7; i++)
                buildingHeights[i] = (rand() % 3 + 1);
            buildingsInitialized = true;
        }

        glPushMatrix();
        int idx = 0;
        for (int i = -6; i <= 6; i += 2)
        {
            glPushMatrix();
            myTranslatef(i, -2.5f, -4.5f);
            float height = buildingHeights[idx++];
            myScalef(1.0f, height, 1.0f);
            glColor3f(0.2f, 0.2f, 0.2f);
            glutSolidCube(1.0f);
            glPopMatrix();
        }
        glPopMatrix();
    }

    //lavender haze indicator when scoreLavender threshold reached
    if (scoreLavender >= 30)
    {
        glPushMatrix();
        glColor3f(0.8f, 0.5f, 0.8f);
        myTranslatef(-2.8f, -1.2f, 3.0f);
        glutWireSphere(0.1, 10, 10);
        glPopMatrix();
    }
}

// -----------------------------
// changeLighting: toggle between normal and chaos lighting presets
// - Updates global light parameters for GL_LIGHT0
// -----------------------------
void changeLighting(bool chaosMode)
{
    if (chaosMode)
    {
        // Set to darker ambient for chaos
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb1);
        glLightfv(GL_LIGHT0, GL_AMBIENT, &light1[0][0]);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, &light1[1][0]);
        glLightfv(GL_LIGHT0, GL_SPECULAR, &light1[2][0]);
        glLightfv(GL_LIGHT0, GL_POSITION, &light1[3][0]);
        change = !change;
        return;
    }

    // Normal lighting
    glLightfv(GL_LIGHT0, GL_AMBIENT, &light0[0][0]);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, &light0[1][0]);
    glLightfv(GL_LIGHT0, GL_SPECULAR, &light0[2][0]);
    glLightfv(GL_LIGHT0, GL_POSITION, &light0[3][0]);
    change = !change;
}

// -----------------------------
// Utility: draw text using glut bitmap font
// -----------------------------
void renderBitmapString(float x, float y, void *font, const string &str)
{
    glRasterPos2f(x, y);
    for (char c : str)
        glutBitmapCharacter(font, c);
}

// -----------------------------
// Cohen–Sutherland line clipping (used for sun rays clipping)
// - Defines INSIDE/LEFT/RIGHT/BOTTOM/TOP region codes and window bounds
// - computeCode returns region code for a point
// - cohenSutherlandClip clips the provided line and returns whether any visible part remains
// -----------------------------
const int INSIDE = 0; // 0000
const int LEFT = 1;   // 0001
const int RIGHT = 2;  // 0010
const int BOTTOM = 4; // 0100
const int TOP = 8;    // 1000

// Clip window bounds (orthographic overlay units)
float clip_xmin = -100;
float clip_xmax = 100;
float clip_ymin = -100;
float clip_ymax = 100;

// Compute region code for a point (x,y)
int computeCode(float x, float y)
{
    int code = INSIDE;
    if (x < clip_xmin) code |= LEFT;
    else if (x > clip_xmax) code |= RIGHT;
    if (y < clip_ymin) code |= BOTTOM;
    else if (y > clip_ymax) code |= TOP;
    return code;
}

// Cohen–Sutherland line clipping algorithm implementation
bool cohenSutherlandClip(float &x1, float &y1, float &x2, float &y2)
{
    int code1 = computeCode(x1, y1);
    int code2 = computeCode(x2, y2);
    bool accept = false;

    while (true)
    {
        if ((code1 == 0) && (code2 == 0))
        {
            // Both endpoints inside — trivially accept
            accept = true;
            break;
        }
        else if (code1 & code2)
        {
            // Logical AND != 0 => both outside in same region => trivially reject
            break;
        }
        else
        {
            // At least one endpoint is outside the clip rectangle; clip it
            float x, y;
            int outcodeOut = code1 ? code1 : code2;

            if (outcodeOut & TOP)
            {
                x = x1 + (x2 - x1) * (clip_ymax - y1) / (y2 - y1);
                y = clip_ymax;
            }
            else if (outcodeOut & BOTTOM)
            {
                x = x1 + (x2 - x1) * (clip_ymin - y1) / (y2 - y1);
                y = clip_ymin;
            }
            else if (outcodeOut & RIGHT)
            {
                y = y1 + (y2 - y1) * (clip_xmax - x1) / (x2 - x1);
                x = clip_xmax;
            }
            else // LEFT
            {
                y = y1 + (y2 - y1) * (clip_xmin - x1) / (x2 - x1);
                x = clip_xmin;
            }

            // Replace outside point with intersection and continue
            if (outcodeOut == code1)
            {
                x1 = x;
                y1 = y;
                code1 = computeCode(x1, y1);
            }
            else
            {
                x2 = x;
                y2 = y;
                code2 = computeCode(x2, y2);
            }
        }
    }
    return accept;
}

// -----------------------------
// Main render function (display)
// - Renders a 2D HUD overlay, background, player, pipes, highlight zones, and in-game text
// -----------------------------
void display(void)
{
    // Clear frame
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // ---- 2D HUD overlay (score and highscore) ----
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600); // switch to pixel-based orthographic overlay

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Draw HUD text in top-left corner
    glColor3f(0.0f, 0.0f, 1.0f);
    renderBitmapString(10, 570, GLUT_BITMAP_HELVETICA_18, "Score: " + to_string(scoreScreen));
    renderBitmapString(10, 545, GLUT_BITMAP_HELVETICA_18, "High: " + to_string(highscore));

    // restore model/projection matrices
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    // ---- Lighting update if toggled ----
    if (change)
        changeLighting(chaosMode);

    // ---- Draw background (mode selects mountain/forest/city) ----
    drawBackground(chaosMode);

    // ---- Player and pipes (3D) ----
    // Player.drawPlayer and pipeList.drawList must exist in Object.cpp / LinkedList.cpp
    player.drawPlayer(lavenderHaze);
    pipeList.drawList(decremento, lavenderHaze);

    // ---- Draw highlight zones (scanline-filled polygons) ----
    drawHighlightZones(highlightZones);

    // ---- Scores drawn in 3D space (world coordinates near the top-left) ----
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(-6.0f, 3.5f);
    for (char c : ("Score: " + to_string(scoreScreen)))
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

    glRasterPos2f(-6.0f, 3.2f);
    for (char c : ("High: " + to_string(highscore)))
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

    // ---- Game over overlay (3D raster text) ----
    if (showGameOverScreen)
    {
        glColor3f(1.0f, 0.0f, 0.0f);
        glRasterPos2f(-1.2f, 1.0f);
        for (char c : string("GAME OVER"))
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    // Finish buffer swap
    glutSwapBuffers();
}

// -----------------------------
// Update loop (timer callback)
// - Advances sun animation, physics, pipe positions, collision detection, and scoring
// - Re-schedules itself using glutTimerFunc for continuous updates
// -----------------------------
void update(int value)
{
    // Move the sun in its orbit
    sunAngle += sunSpeed;
    if (sunAngle > 360.0f) sunAngle -= 360.0f;

    // Freeze updates when game is over (but still redraw)
    if (gameOver)
    {
        glutPostRedisplay();
        glutTimerFunc(10, update, 0);
        return;
    }

    // If player is jumping apply vertical motion and gravity
    if (player.getIsJumping())
    {
        player.setYCoord(player.getYCoord() + jumpStrength);
        jumpStrength -= gravity;

        // If player leaves vertical bounds -> game over
        if (player.getYCoord() < -4.5f || player.getYCoord() > 4.5f)
        {
            gameOver = true;
            showGameOverScreen = true;
        }

        // Update pipe positions and handle recycling + scoring + collisions
        for (auto it = pipeList.begin(); it != pipeList.end(); ++it)
        {
            Pipe &pipe = *it;
            pipe.setXCoord(pipe.getXCoord() + decremento);

            // If a pipe passed left edge, remove it and enqueue a new one to the right
            if (pipe.getXCoord() < -5.5f)
            {
                pipeList.dequeue(pipe);
                pipeList.enqueue(Pipe(6.5f, randomNumber(-2.0f, 2.0f), 0, gap));

                // Score updates
                score++;
                scoreScreen++;
                scoreLavender++;
                if (highscore < scoreScreen) highscore = scoreScreen;

                // Background mode cycles every 10 points for variety
                if (score % 10 == 0)
                    backgroundMode = (backgroundMode + 1) % 3;
            }

            // Collision detection (simple AABB-like check on X and Y with gap)
            if (xEP <= (pipe.getXCoord() + 1.0f) && xDP >= pipe.getXCoord() && !lavenderHaze)
            {
                if ((player.getYCoord() <= pipe.getYCoord() - (gap / 2)) ||
                    (player.getYCoord() >= pipe.getYCoord() + (gap / 2)))
                {
                    gameOver = true;
                    showGameOverScreen = true;
                }
            }
        }
    }

    // Re-draw and re-schedule update
    glutPostRedisplay();
    glutTimerFunc(10, update, 0);
}

// -----------------------------
// Utility: generate random float between min and max
// - Uses integer arithmetic for consistent distribution
// -----------------------------
float randomNumber(float min, float max)
{
    int range = static_cast<int>((max - min) * 1000.0f) + 1;
    int numeroInteiro = rand() % range + static_cast<int>(min * 1000.0f);
    return static_cast<float>(numeroInteiro) / 1000.0f;
}

// -----------------------------
// Generate mountain geometry points for the background
// - Returns a Montanha with numPontos sampled along a sine curve
// -----------------------------
Montanha generate()
{
    Montanha montanha;
    const int numPontos = 30;
    for (int i = 0; i < numPontos; ++i)
    {
        float t = static_cast<float>(i) / (numPontos - 1);
        float x = -7.0f + t * 14.0f;        // map t to [-7, +7]
        float y = 4.0f * sin(3.14f * t);   // simple variation for peaks
        montanha.coordenadas_x.push_back(x);
        montanha.coordenadas_y.push_back(y);
    }
    return montanha;
}

// -----------------------------
// Prepare highlight zones for scanline fill
// - Populates the highlightZones vector (used by drawHighlightZones)
// -----------------------------
void setupHighlightZones()
{
    // Example: mountain zone flash/polygon
    Zone mountainZone;
    mountainZone.x = montanha.coordenadas_x;
    mountainZone.y = montanha.coordenadas_y;
    mountainZone.r = 0.28f; // color values for this polygon
    mountainZone.g = 0.22f;
    mountainZone.b = 0.16f;
    highlightZones.push_back(mountainZone);

    // Additional zones (HUD, ground, etc.) can be pushed here
}

// -----------------------------
// Keyboard handling (GLUT keyboard callback)
// - Space: jump or restart if game over
// - 'r': reset game
// - ESC: exit
// -----------------------------
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 32: // Space key
        if (showGameOverScreen)
            resetGame(); // restart when space pressed on game over screen
        else
        {
            player.setIsJumping(true);
            jumpStrength = newJumpStrength; // reset jump impulse on press
        }
        break;

    case 27: // ESC to quit
        exit(0);
        break;

    case 'r':
    case 'R':
        resetGame(); // manual restart
        break;
    }
}

// -----------------------------
// Reset the game to initial state
// - Clears pipes, scores, flags, and reinitializes the player and pipes
// -----------------------------
void resetGame()
{
    gameOver = false;
    showGameOverScreen = false;
    change = false;
    chaosMode = false;
    lavenderHaze = false;
    newHS = false;

    score = 0;
    scoreScreen = 0;
    scoreLavender = 20;
    jumpStrength = newJumpStrength = 0.04f;
    gravity = 0.0015f;
    decremento = -0.02f;
    crono = stopChaos = chaosDuration = 0;
    chaosSeed = static_cast<int>(randomNumber(8, 16));
    backgroundMode = 0;

    // Reset player coordinates
    player.setXCoord(xPlayer = -3.5f);
    player.setYCoord(yPlayer = 0.0f);
    player.setZCoord(zPlayer = 0.0f);
    xEP = xPlayer;
    xDP = xPlayer + 0.4f;

    // Clear and refill pipe list
    pipeList.clear();
    pipeList.enqueue(Pipe(0, randomNumber(-2.0f, 2.0f), 0, gap));
    pipeList.enqueue(Pipe(4, randomNumber(-2.0f, 2.0f), 0, gap));
    pipeList.enqueue(Pipe(8, randomNumber(-2.0f, 2.0f), 0, gap));
}
