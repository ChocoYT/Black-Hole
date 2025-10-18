#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "Buffers/VAO.hpp"
#include "Buffers/VBO.hpp"
#include "Buffers/EBO.hpp"

#include "camera.hpp"
#include "program.hpp"
#include "settings.hpp"

int main() {
    // Initialize GLFW
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    // Use OpenGL 4.6.0
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create window
    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Black Hole", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        return -1;
    }

    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    // Initialize Quad
    GLfloat quadVertices[] = {
         1.0,  1.0, 0.0,
        -1.0,  1.0, 0.0,
         1.0, -1.0, 0.0,
        -1.0, -1.0, 0.0
    };

    GLuint quadIndices[] = {
        0, 1, 3,
        0, 2, 3
    };

    // Initialize Buffers
    VAO quadVAO;
    VBO quadVBO;
    EBO quadEBO;

    quadVAO.bind();

    quadVBO.bind();
    quadVBO.sendData(quadVertices, sizeof(quadVertices));

    quadEBO.bind();
    quadEBO.sendData(quadIndices, sizeof(quadIndices));

    quadVAO.setAttribute(0, 3, GL_FLOAT, 3 * sizeof(GLfloat), 0);
    quadVAO.unbind();

    // Initialize Shader Programs
    std::vector<std::string> computePaths = {"shaders/render.comp"};
    std::vector<GLuint>      computeTypes = {GL_COMPUTE_SHADER};
    Program renderProgram(computePaths, computeTypes);

    std::vector<std::string> defaultPaths = {"shaders/default.vert", "shaders/default.frag"};
    std::vector<GLuint>      defaultTypes = {GL_VERTEX_SHADER, GL_FRAGMENT_SHADER};
    Program shaderProgram(defaultPaths, defaultTypes);

    // Create Texture
    GLuint texOutput;
    glGenTextures(1, &texOutput);
    glBindTexture(GL_TEXTURE_2D, texOutput);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, static_cast<int>(SCREEN_WIDTH / TEXTURE_DOWNSCALE), static_cast<int>(SCREEN_HEIGHT / TEXTURE_DOWNSCALE), 0, GL_RGBA, GL_FLOAT, nullptr);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindImageTexture(0, texOutput, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA32F);

    // Initialize Game Objects
    Camera camera(window, 70.0f, 15.0f, 0.0f, -12.0f, 180.0f, 0.0f, CAMERA_FOV, CAMERA_NEAR, CAMERA_FAR);

    float currentFrame = glfwGetTime();
    float lastFrame    = currentFrame;
    float deltaTime;

    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        currentFrame = glfwGetTime();
        deltaTime    = currentFrame - lastFrame;

        // Inputs
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);

        // Frame Cap
        if (deltaTime < FRAME_TIME)
        {
            double sleepTime = FRAME_TIME - deltaTime;
            if (sleepTime > 0.0)
                std::this_thread::sleep_for(std::chrono::duration<double>(sleepTime));

            currentFrame = glfwGetTime();
            deltaTime = currentFrame - lastFrame;
        }
        lastFrame = currentFrame;

        camera.rotate(deltaTime);
        camera.move(deltaTime);

        // Compute Shader
        renderProgram.use();
        glBindImageTexture(0, texOutput, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA32F);

        glUniform3f(glGetUniformLocation(renderProgram.ID, "cameraPosition"), camera.position.x, camera.position.y, camera.position.z);

        glUniform3f(glGetUniformLocation(renderProgram.ID, "cameraFront"), camera.front.x, camera.front.y, camera.front.z);
        glUniform3f(glGetUniformLocation(renderProgram.ID, "cameraUp"   ), camera.up.x,    camera.up.y,    camera.up.z   );
        glUniform3f(glGetUniformLocation(renderProgram.ID, "cameraRight"), camera.right.x, camera.right.y, camera.right.z);
        
        glUniform1f(glGetUniformLocation(renderProgram.ID, "aspect"), ASPECT     );
        glUniform1f(glGetUniformLocation(renderProgram.ID, "FOV"   ), camera.FOV );
        glUniform1f(glGetUniformLocation(renderProgram.ID, "NEAR"  ), camera.NEAR);
        glUniform1f(glGetUniformLocation(renderProgram.ID, "FAR"   ), camera.FAR );
        
        glDispatchCompute((SCREEN_WIDTH / TEXTURE_DOWNSCALE + 15) / 16, (SCREEN_HEIGHT / TEXTURE_DOWNSCALE + 15) / 16, 1);
        glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);

        // Render
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shaderProgram.use();
        quadVAO.bind();

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texOutput);
        glUniform1i(glGetUniformLocation(shaderProgram.ID, "computedTex"), 0);

        glDrawElements(GL_TRIANGLES, sizeof(quadIndices) / sizeof(GLuint), GL_UNSIGNED_INT, 0);
        quadVAO.unbind();

        // Event Handling
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // End of File
    renderProgram.destroy();
    shaderProgram.destroy();

    quadVAO.destroy();
    quadVBO.destroy();
    quadEBO.destroy();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
