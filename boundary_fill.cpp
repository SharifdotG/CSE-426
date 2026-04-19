#include <GL/glut.h>
#include <cmath>
#include <cstdio>

constexpr int kWindowWidth = 600;
constexpr int kWindowHeight = 500;

constexpr int kRectLeft = 150;
constexpr int kRectRight = 450;
constexpr int kRectBottom = 120;
constexpr int kRectTop = 380;

constexpr float kBorderColor[3] = {0.0f, 0.0f, 0.0f};
constexpr float kFillColor[3] = {0.4f, 1.0f, 0.0f};
constexpr float kColorEpsilon = 0.001f;

bool same_color(const float a[3], const float b[3]) {
    return std::fabs(a[0] - b[0]) < kColorEpsilon &&
           std::fabs(a[1] - b[1]) < kColorEpsilon &&
           std::fabs(a[2] - b[2]) < kColorEpsilon;
}

void set_pixel(int x, int y, const float color[3]) {
    glColor3fv(color);
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void get_pixel(int x, int y, float pixel[3]) {
    glReadPixels(x, y, 1, 1, GL_RGB, GL_FLOAT, pixel);
}

void draw_rectangle() {
    glColor3fv(kBorderColor);
    glBegin(GL_LINE_LOOP);
    glVertex2i(kRectLeft, kRectBottom);
    glVertex2i(kRectLeft, kRectTop);
    glVertex2i(kRectRight, kRectTop);
    glVertex2i(kRectRight, kRectBottom);
    glEnd();
}

void boundary_fill_4(int x, int y, const float fill_color[3],
                     const float border_color[3]) {
    if (x < 0 || x >= kWindowWidth || y < 0 || y >= kWindowHeight) {
        return;
    }

    float current[3];
    get_pixel(x, y, current);
    if (!same_color(current, border_color) &&
        !same_color(current, fill_color)) {
        set_pixel(x, y, fill_color);
        boundary_fill_4(x + 1, y, fill_color, border_color);
        boundary_fill_4(x - 1, y, fill_color, border_color);
        boundary_fill_4(x, y + 1, fill_color, border_color);
        boundary_fill_4(x, y - 1, fill_color, border_color);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    draw_rectangle();
    glFlush();
}

void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
        return;
    }

    const int xi = x;
    const int yi = kWindowHeight - y;
    if (xi <= kRectLeft || xi >= kRectRight || yi <= kRectBottom ||
        yi >= kRectTop) {
        std::printf("Click inside the rectangle to fill it.\n");
        return;
    }

    boundary_fill_4(xi, yi, kFillColor, kBorderColor);
    glFlush();
}

void init() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, kWindowWidth, 0.0, kWindowHeight);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(kWindowWidth, kWindowHeight);
    glutInitWindowPosition(500, 50);
    glutCreateWindow("Boundary Fill");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}