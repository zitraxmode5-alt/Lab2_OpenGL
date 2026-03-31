#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include "Shader.h" 

int main() {
    // 1. Инициализация окна
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Lab 2 - Variant 17 (Task 2)", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);

    // 2. Инициализация GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) return -1;

    
    // ЗАДАНИЕ №2: Создаем объект шейдера. 
    
    Shader ourShader;
    

    // 3. Координаты трапеции (Вариант 17)
    float vertices[] = {
        -0.6f, -0.4f, 0.0f, // Точка 0
         0.6f, -0.4f, 0.0f, // Точка 1
         0.3f,  0.4f, 0.0f, // Точка 2
        -0.3f,  0.4f, 0.0f  // Точка 3
    };

    // Индексы для отрисовки двух треугольников (EBO)
    unsigned int indices[] = {
        0, 1, 2,
        0, 2, 3
    };

    GLuint VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    // Загружаем вершины
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Загружаем индексы
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Указываем OpenGL, как читать координаты
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

   
    while (!glfwWindowShouldClose(window)) {
        
        glClearColor(0.4f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        
        ourShader.use();

        // ЗАДАНИЕ №1: Рассчитываем изменение цвета
        float timeValue = (float)glfwGetTime();
        float variation = (sin(timeValue) / 2.0f) + 0.5f;

        // ПЕРЕСЫЛКА UNIFORM В ОДНУ СТРОКУ (Задание №2)
        ourShader.setVec4("ourColor", 1.0f * variation, 0.5f * variation, 1.0f * variation, 1.0f);

        // Рисуем
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Удаление ресурсов
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    glfwTerminate();
    return 0;
}