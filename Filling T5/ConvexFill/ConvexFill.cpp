
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <algorithm>

using namespace std;

struct Point
{
    float x, y;
};

Point p[] = {
    {-0.5, -0.5},
    { 0.5, -0.5},
    { 0.7,  0.2},
    { 0.0,  0.7},
    {-0.7,  0.2}
};

int n = 5;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0, 0, 1);
    glLineWidth(2);

    // Find minimum and maximum Y
    float ymin = p[0].y;
    float ymax = p[0].y;

    for (int i = 1; i < n; i++)
    {
        ymin = min(ymin, p[i].y);
        ymax = max(ymax, p[i].y);
    }

    // Scan Line Algorithm
    glBegin(GL_LINES);

    for (float y = ymin; y <= ymax; y += 0.01)
    {
        vector<float> intersections;

        for (int i = 0; i < n; i++)
        {
            Point a = p[i];
            Point b = p[(i + 1) % n];

            if ((a.y <= y && b.y > y) ||
                (b.y <= y && a.y > y))
            {
                float x = a.x +
                    (y - a.y) * (b.x - a.x) / (b.y - a.y);

                intersections.push_back(x);
            }
        }

        sort(intersections.begin(), intersections.end());

        if (intersections.size() >= 2)
        {
            glVertex2f(intersections.front(), y);
            glVertex2f(intersections.back(), y);
        }
    }

    glEnd();
}

int main()
{
    if (!glfwInit())
        return -1;

    GLFWwindow* window = glfwCreateWindow(
        600, 600, "Convex Scan Line Filling", NULL, NULL
    );

    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        glfwTerminate();
        return -1;
    }

    glClearColor(1, 1, 1, 1);

    while (!glfwWindowShouldClose(window))
    {
        display();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}
