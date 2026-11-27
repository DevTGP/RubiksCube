#include "ShaderUtil.h"

#include <fstream>
#include <iostream>

GLuint ShaderUtil::createShaderProgram(const char *vertexFilename, const char *fragmentFilename)
{
    const std::string VERTEX_PROGRAM = loadFile(vertexFilename);
    const char *vertexString = VERTEX_PROGRAM.c_str();
    const GLuint VERTEX_SHADER = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(VERTEX_SHADER, 1, &vertexString, nullptr);
    printOGlErrors();
    glCompileShader(VERTEX_SHADER);
    printOGlErrors();
    int vertCompiled;
    glGetShaderiv(VERTEX_SHADER, GL_COMPILE_STATUS, &vertCompiled);
    if (vertCompiled != 1)
    {
        std::cout << "Vertex shader error " << std::endl;
        printShaderLog(VERTEX_SHADER);
    }

    const std::string FRAGMENT_PROGRAM = loadFile(fragmentFilename);
    const char *fragmentString = FRAGMENT_PROGRAM.c_str();
    const GLuint FRAGMENT_SHADER = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FRAGMENT_SHADER, 1, &fragmentString, nullptr);

    printOGlErrors();
    glCompileShader(FRAGMENT_SHADER);
    printOGlErrors();
    int fragCompiled;
    glGetShaderiv(FRAGMENT_SHADER, GL_COMPILE_STATUS, &fragCompiled);
    if (fragCompiled != 1)
    {
        std::cout << "Fragment shader error " << std::endl;
        printShaderLog(FRAGMENT_SHADER);
    }

    const GLuint SHADER_PROGRAM = glCreateProgram();
    glAttachShader(SHADER_PROGRAM, VERTEX_SHADER);
    glAttachShader(SHADER_PROGRAM, FRAGMENT_SHADER);
    glLinkProgram(SHADER_PROGRAM);
    printOGlErrors();
    int linked;
    glGetProgramiv(SHADER_PROGRAM, GL_LINK_STATUS, &linked);
    if (linked != 1)
    {
        std::cout << "Linking failed:" << std::endl;
        printProgramLog(SHADER_PROGRAM);
    }

    glDeleteShader(VERTEX_SHADER);
    glDeleteShader(FRAGMENT_SHADER);

    return SHADER_PROGRAM;
}

std::string ShaderUtil::loadFile(const char *fileName)
{
    std::string result;
    std::ifstream fileStream(fileName, std::ios::in);
    while (!fileStream.eof())
    {
        std::string line;
        std::getline(fileStream, line);
        result.append(line + "\n");
    }
    fileStream.close();
    return result;
}

void ShaderUtil::printShaderLog(const GLuint shader)
{
    int memLength;
    int messageLength;

    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &memLength);
    if (memLength == 0)
        return;
    const auto LOG = static_cast<char *>(malloc(memLength));
    glGetShaderInfoLog(shader, memLength, &messageLength, LOG);
    std::cout << "Shader Info Log: " << LOG << std::endl;
    free(LOG);
}

void ShaderUtil::printProgramLog(const GLuint program)
{
    int memLength;
    int messageLength;

    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &memLength);
    if (memLength == 0)
        return;
    const auto LOG = static_cast<char *>(malloc(memLength));
    glGetProgramInfoLog(program, memLength, &messageLength, LOG);
    std::cout << "Program Info Log: " << LOG << std::endl;
    free(LOG);
}

void ShaderUtil::printOGlErrors()
{
    int error = glGetError();
    while (error != GL_NO_ERROR)
    {
        std::cout << "OpenGL error: " << error << std::endl;
        error = glGetError();
    }
}
