#pragma once

#include <glad/glad.h>

class VBO
{
    public:
        VBO();

        GLuint ID;

        void bind();
        void unbind();
        void destroy();
        
        void sendData(GLfloat vertices[], size_t size);
};
