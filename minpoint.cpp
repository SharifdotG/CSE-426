#include <GL/glut.h>

constexpr int kWindowWidth = 640;
constexpr int kWindowHeight = 480;
constexpr int kCenterX = 250;
constexpr int kCenterY = 300;
constexpr int kRadius = 80;

void plot_point(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(kCenterX + x, kCenterY + y);
    glEnd();
}

void plot_symmetric_points(int x, int y) {
    plot_point(x, y);
    plot_point(x, -y);
    plot_point(-x, y);
    plot_point(-x, -y);

    plot_point(y, x);
    plot_point(-y, x);
    plot_point(y, -x);
    plot_point(-y, -x);
}

void draw_midpoint_circle() {
    int x = 0, y = kRadius;
    int decision = 1 - kRadius;

    plot_symmetric_points(x, y);
    while (x < y) {
        ++x;
        if (decision < 0) {
            decision += 2 * x + 1;
        } else {
            --y;
            decision += 2 * (x - y) + 1;
        }

        plot_symmetric_points(x, y);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    draw_midpoint_circle();
    glFlush();
}

void init() {
    glClearColor(1.0f, 1.0f, 0.0f, 1.0f);
    glColor3f(0.0f, 0.0f, 0.0f);
    glPointSize(1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, kWindowWidth, 0.0, kWindowHeight);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(kWindowWidth, kWindowHeight);
    glutInitWindowPosition(100, 150);
    glutCreateWindow("Midpoint Circle");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}