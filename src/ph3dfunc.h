#ifndef PH3DFUNC_H
#define PH3DFUNC_H

#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>

// --------------------------------------------------------------------------
// Data types (matching original MainFunc.h)
// --------------------------------------------------------------------------

class POINT3F {
public:
    float x, y, z;
    POINT3F() : x(0), y(0), z(0) {}
    POINT3F(float a, float b, float c) : x(a), y(b), z(c) {}
    void setPoint(float a, float b, float c) { x = a; y = b; z = c; }
};

class RGBcolor {
public:
    GLubyte r, g, b;
    RGBcolor() : r(0), g(0), b(0) {}
    RGBcolor(GLubyte red, GLubyte green, GLubyte blue) : r(red), g(green), b(blue) {}
};

// --------------------------------------------------------------------------
// Lighting & material
// --------------------------------------------------------------------------

void phSetLight(int number, POINT3F position, float ambient, float diffuse);
void phSetMaterial(RGBcolor ambient, RGBcolor diffuse);
void phSetMaterial(RGBcolor color);
void phSetColor(GLfloat r, GLfloat g, GLfloat b);

// --------------------------------------------------------------------------
// Transforms
// --------------------------------------------------------------------------

void phTranslatef(POINT3F position);
void phRotate(POINT3F O, POINT3F P, float angle);
POINT3F phPosition(POINT3F O, POINT3F P);

// --------------------------------------------------------------------------
// Geometry primitives
// --------------------------------------------------------------------------

void phCoordinate(POINT3F O, POINT3F X, POINT3F Y, float length);
void phSurface(POINT3F *p, int maxi, int maxj, RGBcolor color);
void phColorSurface(POINT3F *p, int maxi, int maxj, RGBcolor *color);

void phSphere(POINT3F v, float r);
void phCube(POINT3F v, float a, float b, float c);
void phCylinder(POINT3F v1, POINT3F v2, float r);
void phCone(POINT3F v, POINT3F p, float r);
void phArrow(POINT3F O, POINT3F P);
void phSpring(POINT3F O, POINT3F P, int n, float R, float r);
void phPoint(POINT3F O, float size);
void phPoint(POINT3F O[], int n, float size);
void phLine(POINT3F v1, POINT3F v2, float width);
void phLine(POINT3F v[], int n, float width);
void phTriangle(POINT3F v[]);
void phQuads(POINT3F v[]);
void phPolygon(POINT3F v[], int n);
void phDisk(POINT3F O, POINT3F P, float r);
void phMissile(POINT3F v1, POINT3F v2);

// --------------------------------------------------------------------------
// Math helpers
// --------------------------------------------------------------------------

void normalize(float v[3]);
void normcrossprod(POINT3F *v1, POINT3F *v2, float out[3]);
void ReduceToUnit(float vector[3]);
void calcNormal(float v[3][3], float out[3]);

#endif
