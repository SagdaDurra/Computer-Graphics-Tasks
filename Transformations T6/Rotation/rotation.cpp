#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>

struct Point {
    float x, y;
};

Point polygon[] = {
    {-0.8f, -0.5f},
    {-0.3f, -0.5f},
    {-0.3f,  0.2f},
    {-0.8f,  0.2f}
};

const int n = 4;

// Rotation angle
float angle = 45.0f;
float rad = angle * 3.14159265f / 180.0f;

// Rotation Matrix
float R[3][3] = {
    {cos(rad), -sin(rad), 0},
    {sin(rad),  cos(rad), 0},
    {0,         0,        1}
};

// Apply Rotation Matrix
Point rotate(Point p) {
    float P[3] = {p.x, p.y, 1};
    float result[3] = {0, 0, 0};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result[i] += R[i][j] * P[j];
        }
    }

    return {result[0], result[1]};
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Original Polygon
    glColor3f(1, 0, 0);
    glLineWidth(3);

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < n; i++) {
        glVertex2f(polygon[i].x, polygon[i].y);
    }
    glEnd();

    // Rotated Polygon
    glColor3f(0, 0, 1);

    glBegin(GL_POLYGON);
    for (int i = 0; i < n; i++) {
        Point p = rotate(polygon[i]);
        glVertex2f(p.x, p.y);
    }
    glEnd();
}

int main() {
    if (!glfwInit())
        return -1;

    GLFWwindow* window = glfwCreateWindow(
        600, 600, "2D Rotation", NULL, NULL
    );

    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        glfwTerminate();
        return -1;
    }

    glClearColor(1, 1, 1, 1);

    while (!glfwWindowShouldClose(window)) {
        display();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
