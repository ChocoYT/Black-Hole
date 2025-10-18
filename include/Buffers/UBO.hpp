#pragma once

#include <glad/glad.h>

class UBO
{
    public:
        UBO(GLuint binding);

        GLuint ID;

        void bind();
        void unbind();
        void destroy();

        void allocate(GLsizeiptr size);
};
