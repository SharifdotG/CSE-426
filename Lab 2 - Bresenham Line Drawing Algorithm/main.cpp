#include <GL/freeglut.h>

void drawLine(int x1, int y1, int x2, int y2) {
    int d_x = abs(x2 - x1), d_y = abs(y2 - y1);
    int x_s = (x1 < x2) ? 1 : -1, y_s = (y1 < y2) ? 1 : -1;
    int err = d_x - d_y, cur_x = x1, cur_y = y1;

    glBegin(GL_POINTS);
    while (true) {
        glVertex2i(cur_x, cur_y);
        if (cur_x == x2 && cur_y == y2) {
            break;
        }

        int err2 = 2 * err;
        if (err2 > -d_y) {
            err -= d_y, cur_x += x_s;
        }
        if (err2 < d_x) {
            err += d_x, cur_y += y_s;
        }
    } glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0, 0.0, 1.0);
    glPointSize(2.0);
    drawLine(100, 100, 700, 500);
    glFlush();
}

void init() {
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Bresenham's Line Drawing Algorithm");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}