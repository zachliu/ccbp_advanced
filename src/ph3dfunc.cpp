// --------------------------------------------------------------------------
// ph3dfunc.cpp — Reimplementation of the original Ph3DFunc.dll
//
// The original was a closed-source Borland DLL wrapping OpenGL.
// This reimplements the functions used by the magnetic field simulation
// using legacy OpenGL (glBegin/glEnd) to match the era of the original.
// --------------------------------------------------------------------------

#include "ph3dfunc.h"
#include <cmath>
#include <cstring>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ==========================================================================
// Math helpers
// ==========================================================================

void normalize(float v[3])
{
    float len = sqrtf(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
    if (len > 1e-8f) {
        v[0] /= len;
        v[1] /= len;
        v[2] /= len;
    }
}

void ReduceToUnit(float vector[3])
{
    normalize(vector);
}

void normcrossprod(POINT3F *v1, POINT3F *v2, float out[3])
{
    out[0] = v1->y * v2->z - v1->z * v2->y;
    out[1] = v1->z * v2->x - v1->x * v2->z;
    out[2] = v1->x * v2->y - v1->y * v2->x;
    normalize(out);
}

void calcNormal(float v[3][3], float out[3])
{
    float a[3], b[3];
    a[0] = v[1][0] - v[0][0];
    a[1] = v[1][1] - v[0][1];
    a[2] = v[1][2] - v[0][2];
    b[0] = v[2][0] - v[0][0];
    b[1] = v[2][1] - v[0][1];
    b[2] = v[2][2] - v[0][2];
    out[0] = a[1]*b[2] - a[2]*b[1];
    out[1] = a[2]*b[0] - a[0]*b[2];
    out[2] = a[0]*b[1] - a[1]*b[0];
    normalize(out);
}

// ==========================================================================
// Lighting & material
// ==========================================================================

void phSetLight(int number, POINT3F position, float ambient, float diffuse)
{
    GLenum light = GL_LIGHT0 + number;
    glEnable(GL_LIGHTING);
    glEnable(light);

    float amb_val = ambient / 10.0f;
    float dif_val = diffuse / 10.0f;

    GLfloat amb[] = { amb_val, amb_val, amb_val, 1.0f };
    GLfloat dif[] = { dif_val, dif_val, dif_val, 1.0f };
    GLfloat pos[] = { position.x, position.y, position.z, 1.0f };

    glLightfv(light, GL_AMBIENT, amb);
    glLightfv(light, GL_DIFFUSE, dif);
    glLightfv(light, GL_POSITION, pos);
}

void phSetMaterial(RGBcolor ambient, RGBcolor diffuse)
{
    GLfloat amb[] = { ambient.r / 255.0f, ambient.g / 255.0f, ambient.b / 255.0f, 1.0f };
    GLfloat dif[] = { diffuse.r / 255.0f, diffuse.g / 255.0f, diffuse.b / 255.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, dif);
}

void phSetMaterial(RGBcolor color)
{
    phSetMaterial(color, color);
}

void phSetColor(GLfloat r, GLfloat g, GLfloat b)
{
    glColor3f(r / 255.0f, g / 255.0f, b / 255.0f);
    // Also set material so it works with lighting
    GLfloat col[] = { r / 255.0f, g / 255.0f, b / 255.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, col);
}

// ==========================================================================
// Transforms
// ==========================================================================

void phTranslatef(POINT3F position)
{
    glTranslatef(position.x, position.y, position.z);
}

void phRotate(POINT3F O, POINT3F P, float angle)
{
    float dx = P.x - O.x;
    float dy = P.y - O.y;
    float dz = P.z - O.z;
    glTranslatef(O.x, O.y, O.z);
    glRotatef(angle, dx, dy, dz);
    glTranslatef(-O.x, -O.y, -O.z);
}

POINT3F phPosition(POINT3F O, POINT3F P)
{
    return POINT3F(P.x - O.x, P.y - O.y, P.z - O.z);
}

// ==========================================================================
// Coordinate system
// ==========================================================================

void phCoordinate(POINT3F O, POINT3F X, POINT3F Y, float length)
{
    // Compute Z axis = X cross Y
    float zx = X.y * Y.z - X.z * Y.y;
    float zy = X.z * Y.x - X.x * Y.z;
    float zz = X.x * Y.y - X.y * Y.x;

    glDisable(GL_LIGHTING);

    glBegin(GL_LINES);
    // X axis — red
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(O.x, O.y, O.z);
    glVertex3f(O.x + X.x * length, O.y + X.y * length, O.z + X.z * length);

    // Y axis — green
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(O.x, O.y, O.z);
    glVertex3f(O.x + Y.x * length, O.y + Y.y * length, O.z + Y.z * length);

    // Z axis — blue
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(O.x, O.y, O.z);
    glVertex3f(O.x + zx * length, O.y + zy * length, O.z + zz * length);
    glEnd();

    glEnable(GL_LIGHTING);
}

// ==========================================================================
// Surface — THE critical function for magnetic field visualization
// Renders an maxi x maxj grid of POINT3F as quads with computed normals.
// ==========================================================================

void phSurface(POINT3F *p, int maxi, int maxj, RGBcolor color)
{
    GLfloat col[] = { color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, col);
    glColor3ub(color.r, color.g, color.b);

    for (int i = 0; i < maxi - 1; i++) {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j < maxj; j++) {
            POINT3F &p0 = p[i * maxj + j];
            POINT3F &p1 = p[(i + 1) * maxj + j];

            // Compute a face normal from surrounding vertices
            float nx = 0, ny = 0, nz = 1;
            if (j < maxj - 1) {
                POINT3F &p2 = p[i * maxj + j + 1];
                float ax = p1.x - p0.x, ay = p1.y - p0.y, az = p1.z - p0.z;
                float bx = p2.x - p0.x, by = p2.y - p0.y, bz = p2.z - p0.z;
                nx = ay * bz - az * by;
                ny = az * bx - ax * bz;
                nz = ax * by - ay * bx;
                float len = sqrtf(nx*nx + ny*ny + nz*nz);
                if (len > 1e-8f) { nx /= len; ny /= len; nz /= len; }
            }
            glNormal3f(nx, ny, nz);
            glVertex3f(p0.x, p0.y, p0.z);
            glVertex3f(p1.x, p1.y, p1.z);
        }
        glEnd();
    }
}

void phColorSurface(POINT3F *p, int maxi, int maxj, RGBcolor *color)
{
    for (int i = 0; i < maxi - 1; i++) {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j < maxj; j++) {
            POINT3F &p0 = p[i * maxj + j];
            POINT3F &p1 = p[(i + 1) * maxj + j];
            RGBcolor &c0 = color[i * maxj + j];
            RGBcolor &c1 = color[(i + 1) * maxj + j];

            float nx = 0, ny = 0, nz = 1;
            if (j < maxj - 1) {
                POINT3F &p2 = p[i * maxj + j + 1];
                float ax = p1.x - p0.x, ay = p1.y - p0.y, az = p1.z - p0.z;
                float bx = p2.x - p0.x, by = p2.y - p0.y, bz = p2.z - p0.z;
                nx = ay * bz - az * by;
                ny = az * bx - ax * bz;
                nz = ax * by - ay * bx;
                float len = sqrtf(nx*nx + ny*ny + nz*nz);
                if (len > 1e-8f) { nx /= len; ny /= len; nz /= len; }
            }
            glNormal3f(nx, ny, nz);

            glColor3ub(c0.r, c0.g, c0.b);
            glVertex3f(p0.x, p0.y, p0.z);
            glColor3ub(c1.r, c1.g, c1.b);
            glVertex3f(p1.x, p1.y, p1.z);
        }
        glEnd();
    }
}

// ==========================================================================
// GLU-based primitives
// ==========================================================================

void phSphere(POINT3F v, float r)
{
    glPushMatrix();
    glTranslatef(v.x, v.y, v.z);
    GLUquadric *q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluSphere(q, r, 16, 16);
    gluDeleteQuadric(q);
    glPopMatrix();
}

void phCube(POINT3F v, float a, float b, float c)
{
    float x = v.x, y = v.y, z = v.z;
    float ha = a / 2, hb = b / 2, hc = c / 2;

    glBegin(GL_QUADS);
    // Front
    glNormal3f(0, 0, 1);
    glVertex3f(x-ha, y-hb, z+hc); glVertex3f(x+ha, y-hb, z+hc);
    glVertex3f(x+ha, y+hb, z+hc); glVertex3f(x-ha, y+hb, z+hc);
    // Back
    glNormal3f(0, 0, -1);
    glVertex3f(x-ha, y-hb, z-hc); glVertex3f(x-ha, y+hb, z-hc);
    glVertex3f(x+ha, y+hb, z-hc); glVertex3f(x+ha, y-hb, z-hc);
    // Top
    glNormal3f(0, 1, 0);
    glVertex3f(x-ha, y+hb, z-hc); glVertex3f(x-ha, y+hb, z+hc);
    glVertex3f(x+ha, y+hb, z+hc); glVertex3f(x+ha, y+hb, z-hc);
    // Bottom
    glNormal3f(0, -1, 0);
    glVertex3f(x-ha, y-hb, z-hc); glVertex3f(x+ha, y-hb, z-hc);
    glVertex3f(x+ha, y-hb, z+hc); glVertex3f(x-ha, y-hb, z+hc);
    // Right
    glNormal3f(1, 0, 0);
    glVertex3f(x+ha, y-hb, z-hc); glVertex3f(x+ha, y+hb, z-hc);
    glVertex3f(x+ha, y+hb, z+hc); glVertex3f(x+ha, y-hb, z+hc);
    // Left
    glNormal3f(-1, 0, 0);
    glVertex3f(x-ha, y-hb, z-hc); glVertex3f(x-ha, y-hb, z+hc);
    glVertex3f(x-ha, y+hb, z+hc); glVertex3f(x-ha, y+hb, z-hc);
    glEnd();
}

void phCylinder(POINT3F v1, POINT3F v2, float r)
{
    float dx = v2.x - v1.x;
    float dy = v2.y - v1.y;
    float dz = v2.z - v1.z;
    float length = sqrtf(dx*dx + dy*dy + dz*dz);

    glPushMatrix();
    glTranslatef(v1.x, v1.y, v1.z);

    // Align Z axis with direction vector
    if (length > 1e-8f) {
        float ax = -dy, ay = dx, az = 0;
        float alen = sqrtf(ax*ax + ay*ay);
        if (alen > 1e-8f) {
            float angle = acosf(dz / length) * 180.0f / (float)M_PI;
            glRotatef(angle, ax, ay, az);
        } else if (dz < 0) {
            glRotatef(180.0f, 1, 0, 0);
        }
    }

    GLUquadric *q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluCylinder(q, r, r, length, 16, 1);
    gluDeleteQuadric(q);
    glPopMatrix();
}

void phCone(POINT3F v, POINT3F p, float r)
{
    float dx = p.x - v.x;
    float dy = p.y - v.y;
    float dz = p.z - v.z;
    float length = sqrtf(dx*dx + dy*dy + dz*dz);

    glPushMatrix();
    glTranslatef(v.x, v.y, v.z);

    if (length > 1e-8f) {
        float ax = -dy, ay = dx, az = 0;
        float alen = sqrtf(ax*ax + ay*ay);
        if (alen > 1e-8f) {
            float angle = acosf(dz / length) * 180.0f / (float)M_PI;
            glRotatef(angle, ax, ay, az);
        } else if (dz < 0) {
            glRotatef(180.0f, 1, 0, 0);
        }
    }

    GLUquadric *q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluCylinder(q, r, 0, length, 16, 1);
    gluDeleteQuadric(q);
    glPopMatrix();
}

void phArrow(POINT3F O, POINT3F P)
{
    float dx = P.x - O.x;
    float dy = P.y - O.y;
    float dz = P.z - O.z;
    float length = sqrtf(dx*dx + dy*dy + dz*dz);

    // Shaft
    POINT3F shaft_end(O.x + dx * 0.8f, O.y + dy * 0.8f, O.z + dz * 0.8f);
    phCylinder(O, shaft_end, length * 0.02f);

    // Head
    phCone(shaft_end, P, length * 0.05f);
}

void phSpring(POINT3F O, POINT3F P, int n, float R, float r)
{
    (void)r; // small radius not used for wireframe
    float dx = P.x - O.x;
    float dy = P.y - O.y;
    float dz = P.z - O.z;

    int steps = n * 20;
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= steps; i++) {
        float t = (float)i / steps;
        float angle = t * n * 2.0f * (float)M_PI;
        glVertex3f(O.x + dx * t + R * cosf(angle),
                   O.y + dy * t + R * sinf(angle),
                   O.z + dz * t);
    }
    glEnd();
}

void phMissile(POINT3F v1, POINT3F v2)
{
    phArrow(v1, v2);
}

// ==========================================================================
// Simple primitives
// ==========================================================================

void phPoint(POINT3F O, float size)
{
    glPointSize(size);
    glBegin(GL_POINTS);
    glVertex3f(O.x, O.y, O.z);
    glEnd();
}

void phPoint(POINT3F O[], int n, float size)
{
    glPointSize(size);
    glBegin(GL_POINTS);
    for (int i = 0; i < n; i++)
        glVertex3f(O[i].x, O[i].y, O[i].z);
    glEnd();
}

void phLine(POINT3F v1, POINT3F v2, float width)
{
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex3f(v1.x, v1.y, v1.z);
    glVertex3f(v2.x, v2.y, v2.z);
    glEnd();
}

void phLine(POINT3F v[], int n, float width)
{
    glLineWidth(width);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < n; i++)
        glVertex3f(v[i].x, v[i].y, v[i].z);
    glEnd();
}

void phTriangle(POINT3F v[])
{
    float ax = v[1].x - v[0].x, ay = v[1].y - v[0].y, az = v[1].z - v[0].z;
    float bx = v[2].x - v[0].x, by = v[2].y - v[0].y, bz = v[2].z - v[0].z;
    float nx = ay*bz - az*by, ny = az*bx - ax*bz, nz = ax*by - ay*bx;
    float len = sqrtf(nx*nx + ny*ny + nz*nz);
    if (len > 1e-8f) { nx /= len; ny /= len; nz /= len; }

    glBegin(GL_TRIANGLES);
    glNormal3f(nx, ny, nz);
    for (int i = 0; i < 3; i++)
        glVertex3f(v[i].x, v[i].y, v[i].z);
    glEnd();
}

void phQuads(POINT3F v[])
{
    float ax = v[1].x - v[0].x, ay = v[1].y - v[0].y, az = v[1].z - v[0].z;
    float bx = v[3].x - v[0].x, by = v[3].y - v[0].y, bz = v[3].z - v[0].z;
    float nx = ay*bz - az*by, ny = az*bx - ax*bz, nz = ax*by - ay*bx;
    float len = sqrtf(nx*nx + ny*ny + nz*nz);
    if (len > 1e-8f) { nx /= len; ny /= len; nz /= len; }

    glBegin(GL_QUADS);
    glNormal3f(nx, ny, nz);
    for (int i = 0; i < 4; i++)
        glVertex3f(v[i].x, v[i].y, v[i].z);
    glEnd();
}

void phPolygon(POINT3F v[], int n)
{
    if (n < 3) return;
    float ax = v[1].x - v[0].x, ay = v[1].y - v[0].y, az = v[1].z - v[0].z;
    float bx = v[2].x - v[0].x, by = v[2].y - v[0].y, bz = v[2].z - v[0].z;
    float nx = ay*bz - az*by, ny = az*bx - ax*bz, nz = ax*by - ay*bx;
    float len = sqrtf(nx*nx + ny*ny + nz*nz);
    if (len > 1e-8f) { nx /= len; ny /= len; nz /= len; }

    glBegin(GL_POLYGON);
    glNormal3f(nx, ny, nz);
    for (int i = 0; i < n; i++)
        glVertex3f(v[i].x, v[i].y, v[i].z);
    glEnd();
}

void phDisk(POINT3F O, POINT3F P, float r)
{
    float dx = P.x - O.x;
    float dy = P.y - O.y;
    float dz = P.z - O.z;
    float length = sqrtf(dx*dx + dy*dy + dz*dz);

    glPushMatrix();
    glTranslatef(O.x, O.y, O.z);

    if (length > 1e-8f) {
        float ax = -dy, ay = dx, az = 0;
        float alen = sqrtf(ax*ax + ay*ay);
        if (alen > 1e-8f) {
            float angle = acosf(dz / length) * 180.0f / (float)M_PI;
            glRotatef(angle, ax, ay, az);
        } else if (dz < 0) {
            glRotatef(180.0f, 1, 0, 0);
        }
    }

    GLUquadric *q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluDisk(q, 0, r, 24, 1);
    gluDeleteQuadric(q);
    glPopMatrix();
}
