#include <GL/glut.h>
#include <cmath>

struct Vec3 {
    float x, y, z;
};

Vec3 operator-(const Vec3& a, const Vec3& b) {
    return { a.x - b.x, a.y - b.y, a.z - b.z };
}

Vec3 operator*(const Vec3& a, float s) {
    return { a.x * s, a.y * s, a.z * s };
}

float dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 normalize(const Vec3& v) {
    float len = std::sqrt(dot(v, v));
    return { v.x / len, v.y / len, v.z / len };
}

Vec3 cross(const Vec3& a, const Vec3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

// Starting points
Vec3 P1 = { 0.0f, 0.0f, 0.0f };
Vec3 P2 = { 0.2f, -0.4f, 0.1f };
Vec3 P3 = { 0.6f,  0.2f, 0.0f };

float M[16];

void computeTransformMatrix() {
    Vec3 v = P2 - P1;
    Vec3 w = P3 - P1;

    Vec3 yHat = normalize(v);
    Vec3 wProj = yHat * dot(w, yHat);
    Vec3 wPerp = w - wProj;
    Vec3 xHat = normalize(wPerp);
    Vec3 zHat = cross(xHat, yHat);

    // Correct OpenGL column-major transform
    M[0] = xHat.x;  M[4] = yHat.x;  M[8] = zHat.x;  M[12] = -dot(xHat, P1);
    M[1] = xHat.y;  M[5] = yHat.y;  M[9] = zHat.y;  M[13] = -dot(yHat, P1);
    M[2] = xHat.z;  M[6] = yHat.z;  M[10] = zHat.z;  M[14] = -dot(zHat, P1);
    M[3] = 0.0f;    M[7] = 0.0f;    M[11] = 0.0f;    M[15] = 1.0f;
}

void drawAxes() {
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3f(1, 0, 0); glVertex3f(0, 0, 0); glVertex3f(1, 0, 0);
    glColor3f(0, 1, 0); glVertex3f(0, 0, 0); glVertex3f(0, 1, 0);
    glColor3f(0, 0, 1); glVertex3f(0, 0, 0); glVertex3f(0, 0, 1);
    glEnd();
}

void drawShape() {
    glPointSize(8.0f);
    glBegin(GL_POINTS);
    glColor3f(1, 0, 0); glVertex3f(P1.x, P1.y, P1.z);
    glColor3f(0, 1, 0); glVertex3f(P2.x, P2.y, P2.z);
    glColor3f(0, 0, 1); glVertex3f(P3.x, P3.y, P3.z);
    glEnd();

    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glColor3f(1, 1, 0); glVertex3f(P1.x, P1.y, P1.z); glVertex3f(P2.x, P2.y, P2.z);
    glColor3f(1, 0, 1); glVertex3f(P1.x, P1.y, P1.z); glVertex3f(P3.x, P3.y, P3.z);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(1.5, 1.5, 2.0, 0, 0, 0, 0, 1, 0);

    // Original
    drawAxes();
    drawShape();

    // Transformed
    glPushMatrix();
    glMultMatrixf(M);
    drawAxes();
    drawShape();
    glPopMatrix();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (float)w / h, 0.1, 10.0);
    glMatrixMode(GL_MODELVIEW);
}

void init() {
    glClearColor(0.95f, 0.95f, 0.95f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    computeTransformMatrix();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Q3 - Transformation P1,P2,P3");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}
