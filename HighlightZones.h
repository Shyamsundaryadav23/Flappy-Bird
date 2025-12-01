#ifndef HIGHLIGHT_ZONES_H
#define HIGHLIGHT_ZONES_H

#include <vector>
#include <queue>
#include <GL/glut.h>
#include <algorithm>
#include <cmath>

struct Zone
{
    std::vector<float> x; // polygon vertices x
    std::vector<float> y; // polygon vertices y
    float r, g, b;        // color
};

// ---------------- Scanline Fill ----------------
inline void scanlineFill(const Zone &zone)
{
    if (zone.x.empty() || zone.y.empty())
        return;

    float yMin = *std::min_element(zone.y.begin(), zone.y.end());
    float yMax = *std::max_element(zone.y.begin(), zone.y.end());

    glColor3f(zone.r, zone.g, zone.b);

    for (int y = (int)std::floor(yMin); y <= (int)std::ceil(yMax); ++y)
    {
        std::vector<float> intersections;

        for (size_t i = 0; i < zone.x.size(); ++i)
        {
            size_t j = (i + 1) % zone.x.size();
            float x1 = zone.x[i], y1 = zone.y[i];
            float x2 = zone.x[j], y2 = zone.y[j];

            if ((y1 <= y && y2 >= y) || (y2 <= y && y1 >= y))
            {
                if (y1 != y2)
                {
                    float xInt = x1 + (y - y1) * (x2 - x1) / (y2 - y1);
                    intersections.push_back(xInt);
                }
            }
        }

        if (intersections.size() >= 2)
        {
            std::sort(intersections.begin(), intersections.end());
            for (size_t k = 0; k+1 < intersections.size(); k += 2)
            {
                glBegin(GL_LINES);
                glVertex2f(intersections[k], (float)y);
                glVertex2f(intersections[k + 1], (float)y);
                glEnd();
            }
        }
    }
}
inline void drawHighlightZones(const std::vector<Zone> &zones)
{
    if (zones.empty())
        return;

    // ------------------- Setup 2D Overlay -------------------
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600); // Match your window resolution
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Draw each zone using scanline fill
    for (const Zone &z : zones)
    {
        scanlineFill(z);
    }

    // Restore previous OpenGL state
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}
#endif
