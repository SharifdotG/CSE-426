#include <GL/glut.h>

enum class Mode {
    Original,
    Rotate,
    Scale,
    Translate,
};

Mode g_mode = Mode::Original;

void draw_triangle() {
    glBegin(GL_POLYGON);
    glVertex2f(150.0f, 150.0f);
    glVertex2f(300.0f, 150.0f);
    glVertex2f(225.0f, 225.0f);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    switch (g_mode) {
    case Mode::Rotate:
        glRotatef(15.0f, 0.0f, 0.0f, 1.0f);
        glColor3f(1.0f, 0.0f, 0.0f);
        break;
    case Mode::Scale:
        glScalef(1.5f, 1.5f, 1.0f);
        glColor3f(0.0f, 1.0f, 0.0f);
        break;
    case Mode::Translate:
        glTranslatef(100.0f, 100.0f, 0.0f);
        glColor3f(0.0f, 1.0f, 1.0f);
        break;
    case Mode::Original:
    default:
        glColor3f(1.0f, 0.0f, 1.0f);
        break;
    }

    draw_triangle();
    glFlush();
}

void menu_handler(int selected_option) {
    switch (selected_option) {
    case 1:
        g_mode = Mode::Original;
        break;
    case 2:
        g_mode = Mode::Rotate;
        break;
    case 3:
        g_mode = Mode::Scale;
        break;
    case 4:
        g_mode = Mode::Translate;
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
    gluOrtho2D(0.0, 800.0, 0.0, 800.0);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutInitWindowPosition(0, 0);

    glutCreateWindow("Origin Transformation");
    init();

    glutDisplayFunc(display);
    glutCreateMenu(menu_handler);
    glutAddMenuEntry("Polygon", 1);
    glutAddMenuEntry("Rotate", 2);
    glutAddMenuEntry("Scale", 3);
    glutAddMenuEntry("Translate", 4);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutMainLoop();
    return 0;
}