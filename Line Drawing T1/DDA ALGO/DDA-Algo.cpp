#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
using namespace std ;
#include <vector>
#include <cmath>
#include <algorithm>

vector<float> DDA(int x1 , int y1 , int x2 , int y2){

    vector<float>Points ;
    float x = x1 ;
    float y = y1 ;

    int deltaX = x2 - x1 ;
    int deltaY = y2 - y1 ;
    
    int Steps ;
    if(abs(deltaX) > abs(deltaY)){
        Steps = fabs(deltaX) ;
    } else {
        Steps = fabs(deltaY) ;
    }
    // int Steps = max(abs(deltaX), abs(deltaY)); another method
    // if we put the same two points
    if (Steps == 0) {
        Points.push_back(x);
        Points.push_back(y);
        return Points;
    }

    float dx = float(deltaX) / float(Steps) ;
    float dy = float(deltaY) / float(Steps) ;

    
    for (int i = 0 ; i <= Steps ; i++){
       // x1 += dx ;
       // y1 += dy ;
       Points.push_back(round(x));
       Points.push_back(round(y));
       x += dx ;
       y += dy ;
    }

    return Points ;

}


unsigned int compileShader(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Shader compilation failed:\n"
                  << infoLog << '\n';
    }

    return shader;
}

unsigned int createShaderProgram()
{
    const char* vertexShaderSource = R"(
        #version 330 core

        layout (location = 0) in vec2 aPos;

        void main()
        {
            gl_Position = vec4(aPos, 0.0, 1.0);
            gl_PointSize = 5.0;
        }
    )";

    const char* fragmentShaderSource = R"(
        #version 330 core

        out vec4 FragColor;

        void main()
        {
            FragColor = vec4(1.0, 1.0, 1.0, 1.0);
        }
    )";

    unsigned int vertexShader =
        compileShader(GL_VERTEX_SHADER, vertexShaderSource);

    unsigned int fragmentShader =
        compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    unsigned int program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    glLinkProgram(program);

    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        std::cerr << "Shader linking failed:\n"
                  << infoLog << '\n';
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

int main()
{
    
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    const int width = 800;
    const int height = 600;

    // 2. Create the window
    GLFWwindow* window = glfwCreateWindow(
        width, height, "Computer Graphics", nullptr, nullptr
    );

    if (window == nullptr) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, width, height);
    glEnable(GL_PROGRAM_POINT_SIZE);

    
    vector<float> Points = DDA(100, 500, 700, 100);

    
    for (size_t i = 0; i < Points.size(); i += 2) {
        float x = Points[i];
        float y = Points[i + 1];

        Points[i]     = 2.0f * x / (width - 1) - 1.0f;
        Points[i + 1] = 1.0f - 2.0f * y / (height - 1);
    }

    
    unsigned int VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        Points.size() * sizeof(float),
        Points.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE,
        2 * sizeof(float), (void*)0
    );

    glEnableVertexAttribArray(0);

    
    unsigned int shaderProgram = createShaderProgram();

    
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);

        glDrawArrays(GL_POINTS, 0, Points.size() / 2);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
