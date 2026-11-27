#pragma once
#include <GL/glew.h>
#include <string>

class ShaderUtil
{
  public:
    static GLuint createShaderProgram(const char *vertexFilename, const char *fragmentFilename);

  private:
    static std::string loadFile(const char *fileName);
    static void printShaderLog(GLuint shader);
    static void printProgramLog(GLuint program);
    static void printOGlErrors();
};
