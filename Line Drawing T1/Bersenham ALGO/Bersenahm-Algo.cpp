
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

const int WIDTH = 800;
const int HEIGHT = 600;

void drawPixel(int x, int y)
{
    float ndcX = (2.0f * x / (WIDTH - 1)) - 1.0f;
    float ndcY = (2.0f * y / (HEIGHT - 1)) - 1.0f;

    glVertex2f(ndcX, ndcY);
}

// Bresenham's line algorithm for all line directions
void bresenhamLine(int x1, int y1, int x2, int y2)
{
    int dx = std::abs(x2 - x1);
    int dy = std::abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int error = dx - dy;

    while (true)
    {
        drawPixel(x1, y1);

        if (x1 == x2 && y1 == y2)
            break;

        int error2 = 2 * error;

        if (error2 > -dy)
        {
            error -= dy;
            x1 += sx;
        }

        if (error2 < dx)
        {
            error += dx;
            y1 += sy;
        }
    }
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(
        WIDTH, HEIGHT, "Bresenham Line Algorithm", nullptr, nullptr
    );

    if (!window)
    {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Use pixel coordinates: (0,0) is the bottom-left corner.
    glViewport(0, 0, WIDTH, HEIGHT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Example line from (100, 100) to (650, 400)
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glColor3f(0.2f, 1.0f, 0.4f);
        glPointSize(3.0f);

        glBegin(GL_POINTS);
        bresenhamLine(100, 100, 650, 400);
        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
