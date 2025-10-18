#include "Buffers/EBO.hpp"

EBO::EBO() { glGenBuffers(1, &ID); }

void EBO::bind()    { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID); }
void EBO::unbind()  { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);  }
void EBO::destroy() { glDeleteBuffers(1, &ID); }

void EBO::sendData(GLuint indices[], size_t size) { glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, GL_STATIC_DRAW); }
