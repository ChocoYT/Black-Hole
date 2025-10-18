#include "program.hpp"

#include <iostream>
#include <string>
#include <vector>

#include "shader.hpp"

Program::Program(std::vector<std::string> &shaderPaths, std::vector<GLuint> &shaderTypes)
{   
    std::vector<Shader> shaders;

    int shaderPathLength = shaderPaths.size();
    int shaderTypeLength = shaderTypes.size();

    if (shaderPathLength != shaderTypeLength)
    {
        std::cerr << "Error: Mismatched Shader Path and Type Count." << std::endl;
        return;
    }

    for (int i = 0; i < shaderPathLength; ++i)
    {
        shaders.push_back(Shader(shaderPaths[i], shaderTypes[i]));
    }

    ID = compileProgram(shaders);
}

GLuint Program::compileProgram(std::vector<Shader> shaders)
{
    GLuint programID = glCreateProgram();
    
    for (Shader& shader : shaders) { glAttachShader(programID, shader.ID); }
    glLinkProgram(programID);

    int success;
    char infoLog[512];

    glGetProgramiv(programID, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(programID, 512, nullptr, infoLog);
        std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    for (Shader& shader : shaders) { shader.destroy(); }

    return programID;
}

void Program::use()     { glUseProgram(ID);    }
void Program::destroy() { glDeleteProgram(ID); }
