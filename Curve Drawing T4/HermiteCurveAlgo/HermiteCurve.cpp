
#include <glad/glad.h>
#include <GLFW/glfw3.h>

float M[4][4] = {
    { 2, -2,  1,  1 },
    {-3,  3, -2, -1 },
    { 0,  0,  1,  0 },
    { 1,  0,  0,  0 }
};

float G[4][2] = {
    {-0.8, -0.5},  // P0
    { 0.8,  0.5},  // P1
    { 1.0,  1.0},  // T0
    { 1.0, -1.0}   // T1
};

float C[4][2];

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Matrix multiplication: C = M * G
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            C[i][j] = 0;

            for (int k = 0; k < 4; k++)
                C[i][j] += M[i][k] * G[k][j];
        }
    }

    glColor3f(0, 0, 1);
    glLineWidth(3);

    glBegin(GL_LINE_STRIP);

    for (float t = 0; t <= 1; t += 0.01)
    {
        float T[4] = {t*t*t, t*t, t, 1};

        float x = 0, y = 0;

        for (int i = 0; i < 4; i++)
        {
            x += T[i] * C[i][0];
            y += T[i] * C[i][1];
        }

        glVertex2f(x, y);
    }

    glEnd();
}

int main()
{
    // Initialize GLFW
    if (!glfwInit())
        return -1;

    // Create Window
    GLFWwindow* window = glfwCreateWindow(
        600, 600, "Hermite Curve", NULL, NULL
    );

    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        glfwTerminate();
        return -1;
    }

    // Set Background Color
    glClearColor(1, 1, 1, 1);

    // Drawing Loop
    while (!glfwWindowShouldClose(window))
    {
        display();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}

