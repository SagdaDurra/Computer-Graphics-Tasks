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

void plotEllipsePoints(int xc, int yc, int x, int y)
{
    plotPixel(xc + x, yc + y);
    plotPixel(xc - x, yc + y);

    plotPixel(xc + x, yc - y);
    plotPixel(xc - x, yc - y);
}

void midpointEllipse(int xc, int yc, int rx, int ry)
{
    int x = 0;
    int y = ry;

    float rx2 = rx * rx;
    float ry2 = ry * ry;

    float dx = 2 * ry2 * x;
    float dy = 2 * rx2 * y;

    float p1 = ry2 - (rx2 * ry) + (0.25 * rx2);

    while (dx < dy)
    {
        plotEllipsePoints(xc, yc, x, y);

        x++;

        dx += 2 * ry2;

        if (p1 < 0)
        {
            p1 += dx + ry2;
        }
        else
        {
            y--;
            dy -= 2 * rx2;

            p1 += dx - dy + ry2;
        }
    }

    float p2 = ry2 * (x + 0.5) * (x + 0.5)
             + rx2 * (y - 1) * (y - 1)
             - rx2 * ry2;

    while (y >= 0)
    {
        plotEllipsePoints(xc, yc, x, y);

        y--;

        dy -= 2 * rx2;

        if (p2 > 0)
        {
            p2 += rx2 - dy;
        }
        else
        {
            x++;
            dx += 2 * ry2;

            p2 += dx - dy + rx2;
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
        "Midpoint Ellipse Algorithm",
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

        midpointEllipse(0, 0, 250, 150);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}