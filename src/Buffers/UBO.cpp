#include "Buffers/UBO.hpp"

UBO::UBO(GLuint binding)
{
    glGenBuffers(1, &ID);

    this->bind();	
    glBindBufferBase(GL_UNIFORM_BUFFER, binding, ID);
    this->unbind();
}

void UBO::bind()    { glBindBuffer(GL_UNIFORM_BUFFER, ID); }
void UBO::unbind()  { glBindBuffer(GL_ARRAY_BUFFER, 0);  }
void UBO::destroy() { glDeleteBuffers(1, &ID); }

void UBO::allocate(GLsizeiptr size) { glBufferData(GL_UNIFORM_BUFFER, size, nullptr, GL_STATIC_DRAW); }
