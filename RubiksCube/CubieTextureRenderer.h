#pragma once
#include <GL/glew.h>
#include <glm/mat4x4.hpp>
#include <vector>

class CubieTextureRenderer {
public:
  void Initialize();
  void Render(const glm::mat4 &transformationMatrix);
  void ClearResources();

  float GetCubieExtension() const { return 2.0f * m_offset; }

private:
  const float m_offset = 0.5f;

  GLint m_transformLocation;
  GLuint m_shaderProgram;
  GLuint m_arrayBufferObject;
  GLuint m_vertexBufferObject[3];

  GLuint m_texture;

  void AddSidePosition(int sideType, int direction,
                       std::vector<glm::vec3> &positionArray);
  void AddSideColor(int sideType, int direction,
                    std::vector<glm::vec3> &colorArray);
  void AddSideTexCoord(int sideType, int direction,
                       std::vector<glm::vec2> &texCoordArray);
};
