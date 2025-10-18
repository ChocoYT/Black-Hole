#include "shader.hpp"

#include <iostream>

#include "utils.hpp"

Shader::Shader(std::string &shaderPath, GLuint shaderType)
{
    std::string sourceString = read(shaderPath);
    source = sourceString.c_str();

    ID = compileShader(source, shaderType);
}

GLuint Shader::compileShader(const char* source, GLuint shaderType)
{
    GLuint shaderID = glCreateShader(shaderType);
    glShaderSource(shaderID, 1, &source, nullptr);
    glCompileShader(shaderID);

    int success;
    char infoLog[512];

    glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shaderID, 512, nullptr, infoLog);
        std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    return shaderID;
}

void Shader::destroy() { glDeleteShader(ID); }
