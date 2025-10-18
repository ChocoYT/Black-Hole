#pragma once

#include <string>
#include <vector>

#include <glad/glad.h>

class Shader;

class Program
{
    public:
        Program(std::vector<std::string> &shaderPaths, std::vector<GLuint> &shaderTypes);

        GLuint ID;

        void use();
        void destroy();
    
    private:
        GLuint compileProgram(std::vector<Shader> shaders);
};
