#pragma once

#include <string>

#include <glad/glad.h>

class Shader
{
    public:
        Shader(std::string &shaderPath, GLuint shaderType);

        const char* source;;
        GLuint ID;

        void destroy();
    
    private:
        GLuint compileShader(const char* source, GLuint shaderType);
};
