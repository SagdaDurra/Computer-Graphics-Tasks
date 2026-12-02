#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
using namespace std;

void plotPixel(int x, int y)
{
    glBegin(GL_POINTS);
    glVertex2f(x / 400.0f, y / 400.0f);
    glEnd();
}

void plotCirclePoints(int xc, int yc, int x, int y)
{
    plotPixel(xc + x, yc + y);
    plotPixel(xc - x, yc + y);

    plotPixel(xc + x, yc - y);
    plotPixel(xc - x, yc - y);

    plotPixel(xc + y, yc + x);
    plotPixel(xc - y, yc + x);

    plotPixel(xc + y, yc - x);
    plotPixel(xc - y, yc - x);
}

void midpointCircle(int xc, int yc, int r)
{
    int x = 0;
    int y = r;

    int p = 1 - r;

    while (x <= y)
    {
        plotCirclePoints(xc, yc, x, y);

        x++;

        if (p < 0)
        {
            p += 2 * x + 1;
        }
        else
        {
            y--;
            p += 2 * (x - y) + 1;
        }
    }
}

int main()
{
    if (!glfwInit())
    {
        cout << "Failed to initialize GLFW" << endl;
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(
        800, 800,
        "Midpoint Circle Algorithm",
        NULL, NULL
    );

    if (!window)
    {
        cout << "Failed to create window" << endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        cout << "Failed to initialize GLAD" << endl;
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, 800, 800);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glColor3f(0.0f, 1.0f, 0.0f);

    glPointSize(3.0f);

    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        midpointCircle(0, 0, 200);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}