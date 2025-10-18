#include "Buffers/VBO.hpp"

VBO::VBO() { glGenBuffers(1, &ID); }

void VBO::bind()    { glBindBuffer(GL_ARRAY_BUFFER, ID); }
void VBO::unbind()  { glBindBuffer(GL_ARRAY_BUFFER, 0);  }
void VBO::destroy() { glDeleteBuffers(1, &ID); }

void VBO::sendData(GLfloat vertices[], size_t size) { glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW); }
