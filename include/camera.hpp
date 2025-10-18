#pragma once

#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "settings.hpp"

class Camera
{
    public:
        Camera(GLFWwindow* window, float x, float y, float z, float pitch, float yaw, float roll, float FOV, float NEAR, float FAR);
        
        void move(float deltaTime);
        void rotate(float deltaTime);

        glm::mat4x4 getPM();
        glm::mat4x4 getVM();

        glm::vec3 position, rotation;
        glm::vec3 front, up, right;

        GLFWwindow* window;
        float FOV, NEAR, FAR;
    
    private:
        void updateVectors();

        bool firstClick = true;
        glm::vec2 lastMousePosition;
};
