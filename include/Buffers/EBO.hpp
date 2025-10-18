#pragma once

#include <glad/glad.h>

class EBO
{
    public:
        EBO();

        GLuint ID;

        void bind();
        void unbind();
        void destroy();
        
        void sendData(GLuint indices[], size_t size);
};
