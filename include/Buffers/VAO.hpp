#pragma once

#include <glad/glad.h>

class VAO
{
    public:
        VAO();

        GLuint ID;

        void bind();
        void unbind();
        void destroy();

        void setAttribute(GLuint index, GLint size, GLenum type, GLsizei stride, size_t offset);
};
