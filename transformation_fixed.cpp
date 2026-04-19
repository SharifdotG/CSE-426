#include <GL/glut.h>

enum class Mode {
    Original,
    Rotate,
    Scale,
};

Mode g_mode = Mode::Original;

void draw_triangle() {
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.1f, 0.4f);
    glVertex2f(0.7f, 0.4f);
    glVertex2f(0.4f, 0.8f);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (g_mode == Mode::Rotate) {
        glTranslatef(0.1f, 0.4f, 0.0f);
        glRotatef(-45.0f, 0.0f, 0.0f, 1.0f);
        glTranslatef(-0.1f, -0.4f, 0.0f);
        glColor3f(1.0f, 0.0f, 0.0f);
    } else if (g_mode == Mode::Scale) {
        glTranslatef(0.1f, 0.4f, 0.0f);
        glScalef(0.5f, 0.5f, 1.0f);
        glTranslatef(-0.1f, -0.4f, 0.0f);
        glColor3f(1.0f, 1.0f, 0.0f);
    } else {
        glColor3f(0.0f, 0.0f, 1.0f);
    }

    draw_triangle();
    glFlush();
}

void menu_handler(int selected_option) {
    switch (selected_option) {
    case 1:
        g_mode = Mode::Rotate;
        break;
    case 2:
        g_mode = Mode::Scale;
        break;
    case 3:
        g_mode = Mode::Original;
        break;
    default:
        return;
    }
    glutPostRedisplay();
}

void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1.0, 0.0, 1.0);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowPosition(0, 0);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Fixed Point Transformation");

    init();
    glutDisplayFunc(display);

    glutCreateMenu(menu_handler);
    glutAddMenuEntry("Rotate", 1);
    glutAddMenuEntry("Scale", 2);
    glutAddMenuEntry("Original", 3);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutMainLoop();
    return 0;
}
