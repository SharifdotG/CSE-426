#include <GL/glut.h>
#include <cstdio>
#include <cstdlib>

constexpr int kWindowSize = 500;
int g_x1 = 0, g_y1 = 0, g_x2 = 0, g_y2 = 0;

void draw_pixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void draw_line(int x1, int y1, int x2, int y2) {
    const int dx = std::abs(x2 - x1);
    const int dy = std::abs(y2 - y1);
    const int step_x = (x1 < x2) ? 1 : -1;
    const int step_y = (y1 < y2) ? 1 : -1;

    int x = x1;
    int y = y1;
    draw_pixel(x, y);

    if (dx >= dy) {
        int error = 2 * dy - dx;
        for (int i = 0; i < dx; ++i) {
            x += step_x;
            if (error >= 0) {
                y += step_y;
                error += 2 * (dy - dx);
            } else {
                error += 2 * dy;
            }
            draw_pixel(x, y);
        }
        return;
    }

    int error = 2 * dx - dy;
    for (int i = 0; i < dy; ++i) {
        y += step_y;
        if (error >= 0) {
            x += step_x;
            error += 2 * (dx - dy);
        } else {
            error += 2 * dx;
        }
        draw_pixel(x, y);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    draw_line(g_x1, g_y1, g_x2, g_y2);
    glFlush();
}

void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, kWindowSize, 0.0, kWindowSize);
}

int main(int argc, char **argv) {
    std::printf("Enter x1 y1 x2 y2: ");
    if (std::scanf("%d %d %d %d", &g_x1, &g_y1, &g_x2, &g_y2) != 4) {
        std::printf("Invalid input.\n");
        return 1;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(kWindowSize, kWindowSize);
    glutCreateWindow("Bresenham Line Drawing");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}