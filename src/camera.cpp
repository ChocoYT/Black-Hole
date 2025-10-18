#include "camera.hpp"

Camera::Camera(GLFWwindow* window, float x, float y, float z, float pitch, float yaw, float roll, float FOV, float NEAR, float FAR)
{   
    this->window = window;

    // Initialize Position and Rotation
    position = glm::vec3(x, y, z);
    rotation = glm::vec3(pitch, yaw, roll);

    this->FOV  = glm::radians(FOV);
    this->NEAR = NEAR;
    this->FAR  = FAR;

    updateVectors();
}

void Camera::move(float deltaTime)
{
    int moveRight = (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) - (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS);
    int moveUp    = (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) - (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS);
    int moveFront = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) - (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS);
    glm::vec3 moveVector = glm::normalize(glm::vec3(moveRight, moveUp, moveFront)) * CAMERA_MOVE_SPEED * deltaTime;

    if (moveFront != 0 || moveRight != 0 || moveUp != 0)
    {
        position += right * moveVector.x + up * moveVector.y + front * moveVector.z;
    }
}

void Camera::rotate(float deltaTime)
{
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
	{
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
		if (firstClick)
		{
			glfwSetCursorPos(window, SCREEN_WIDTH * 0.5, SCREEN_HEIGHT * 0.5);
			firstClick = false;
		}

		double mouseX, mouseY;
		glfwGetCursorPos(window, &mouseX, &mouseY);

		float rotX = CAMERA_SENSITIVITY * (float)(mouseY - SCREEN_HEIGHT * 0.5) / SCREEN_HEIGHT;
		float rotY = CAMERA_SENSITIVITY * (float)(mouseX - SCREEN_WIDTH  * 0.5) / SCREEN_WIDTH;
        
        rotation += glm::vec3(-rotX, rotY, 0.0f) * CAMERA_SENSITIVITY;

		if      (rotation.x >  89.0f) { rotation.x =  89.0f; }
        else if (rotation.x < -89.0f) { rotation.x = -89.0;  }

        updateVectors();

		glfwSetCursorPos(window, SCREEN_WIDTH * 0.5, SCREEN_HEIGHT * 0.5);
	}
	else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE)
	{
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		firstClick = true;
	}
}

void Camera::updateVectors()
{
    // Calculate New Front Vector
    front = glm::normalize(glm::vec3(
        cos(glm::radians(rotation.x)) * cos(glm::radians(rotation.y)),
        sin(glm::radians(rotation.x)),
        cos(glm::radians(rotation.x)) * sin(glm::radians(rotation.y))
    ));

    glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);

    // Calculate Right and Up Vectors
    right = glm::normalize(glm::cross(front, worldUp));
    up    = glm::normalize(glm::cross(right, front));
}
