#include "Buffers/VAO.hpp"

VAO::VAO() { glGenVertexArrays(1, &ID); }

void VAO::bind()    { glBindVertexArray(ID); }
void VAO::unbind()  { glBindVertexArray(0);  }
void VAO::destroy() { glDeleteVertexArrays(1, &ID); }

void VAO::setAttribute(GLuint index, GLint size, GLenum type, GLsizei stride, size_t offset)
{
    glVertexAttribPointer(index, size, type, GL_FALSE, stride, (void*)offset);
    glEnableVertexAttribArray(index);
}