#include "CubieTextureRenderer.h"

#include "ShaderUtil.h"
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <stb_image.h>

void CubieTextureRenderer::Initialize() {
  std::vector<glm::vec3> positionField;
  std::vector<glm::vec3> colorField;
  std::vector<glm::vec2> texCoordField;

  for (int sideType = 0; sideType < 3; ++sideType) {
    for (int direction : {-1, 1}) {
      AddSidePosition(sideType, direction, positionField);
      AddSideColor(sideType, direction, colorField);
      AddSideTexCoord(sideType, direction, texCoordField);
    }
  }
  m_shaderProgram = ShaderUtil::CreateShaderProgram("VColorTexture.glsl",
                                                    "FColorTexture.glsl");
  m_transformLocation = glGetUniformLocation(m_shaderProgram, "transformation");

  glGenVertexArrays(1, &m_arrayBufferObject);
  glGenBuffers(3, m_vertexBufferObject);

  glBindVertexArray(m_arrayBufferObject);
  // position
  glBindBuffer(GL_ARRAY_BUFFER, m_vertexBufferObject[0]);
  glBufferData(GL_ARRAY_BUFFER, positionField.size() * sizeof(glm::vec3),
               positionField.data(), GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                        static_cast<void *>(nullptr));
  glEnableVertexAttribArray(0);
  // color
  glBindBuffer(GL_ARRAY_BUFFER, m_vertexBufferObject[1]);
  glBufferData(GL_ARRAY_BUFFER, colorField.size() * sizeof(glm::vec3),
               colorField.data(), GL_STATIC_DRAW);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                        static_cast<void *>(nullptr));
  glEnableVertexAttribArray(1);
  // texture
  glBindBuffer(GL_ARRAY_BUFFER, m_vertexBufferObject[2]);
  glBufferData(GL_ARRAY_BUFFER, texCoordField.size() * sizeof(glm::vec2),
               texCoordField.data(), GL_STATIC_DRAW);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float),
                        static_cast<void *>(nullptr));
  glEnableVertexAttribArray(2);

  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // load texture
  int w, h, comp;
  unsigned char *image =
      stbi_load("Template.jpg", &w, &h, &comp, STBI_rgb_alpha);
  if (!image) {
    std::cerr << "Textur konnte nicht geladen werden: " << stbi_failure_reason()
              << std::endl;
    return;
  }
  glGenTextures(1, &m_texture);
  glBindTexture(GL_TEXTURE_2D, m_texture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               image);
  glGenerateMipmap(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D, 0);
  stbi_image_free(image);
}

void CubieTextureRenderer::AddSidePosition(
    int sideType, int direction, std::vector<glm::vec3> &positionArray) {
  assert(sideType >= 0 && sideType <= 2);
  glm::vec3 cornerPoints[2][2];
  int localXDim = (sideType + 1) % 3;
  int localYDim = (sideType + 2) % 3;

  for (int i : {0, 1}) {
    for (int j : {0, 1}) {
      glm::vec3 localPoint(static_cast<float>(direction) * m_offset);
      localPoint[localXDim] =
          static_cast<float>((2 * i - 1) * direction) * m_offset;
      localPoint[localYDim] = static_cast<float>(2 * j - 1) * m_offset;
      cornerPoints[i][j] = localPoint;
    }
  }
  positionArray.push_back(cornerPoints[0][0]);
  positionArray.push_back(cornerPoints[1][0]);
  positionArray.push_back(cornerPoints[0][1]);

  positionArray.push_back(cornerPoints[1][0]);
  positionArray.push_back(cornerPoints[1][1]);
  positionArray.push_back(cornerPoints[0][1]);
}

void CubieTextureRenderer::AddSideColor(int sideType, int direction,
                                        std::vector<glm::vec3> &colorArray) {
  auto color = glm::vec3(0.0f);
  float baseColor = (direction == -1) ? 0.5f : 1.0f;
  color[sideType] = baseColor;

  for (int i = 0; i < 6; ++i) {
    colorArray.push_back(color);
  }
}

void CubieTextureRenderer::ClearResources() {
  glDeleteVertexArrays(1, &m_arrayBufferObject);
  glDeleteBuffers(3, m_vertexBufferObject);
  glDeleteProgram(m_shaderProgram);
}

void CubieTextureRenderer::Render(const glm::mat4x4 &transformationMatrix) {
  glUseProgram(m_shaderProgram);
  glBindVertexArray(m_arrayBufferObject);

  glUniformMatrix4fv(m_transformLocation, 1, GL_FALSE,
                     glm::value_ptr(transformationMatrix));
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, m_texture);
  glDrawArrays(GL_TRIANGLES, 0, (6 * 6));

  glBindVertexArray(0);
  glUseProgram(0);
  glBindTexture(GL_TEXTURE_2D, 0);
}

void CubieTextureRenderer::AddSideTexCoord(
    int sideType, int direction, std::vector<glm::vec2> &texCoordArray) {
  glm::vec2 cornerPoints[2][2];

  cornerPoints[0][0] = glm::vec2(0.0f, 0.0f);
  cornerPoints[0][1] = glm::vec2(0.0f, 1.0f);
  cornerPoints[1][0] = glm::vec2(1.0f, 0.0f);
  cornerPoints[1][1] = glm::vec2(1.0f, 1.0f);

  texCoordArray.push_back(cornerPoints[0][0]);
  texCoordArray.push_back(cornerPoints[1][0]);
  texCoordArray.push_back(cornerPoints[0][1]);

  texCoordArray.push_back(cornerPoints[1][0]);
  texCoordArray.push_back(cornerPoints[1][1]);
  texCoordArray.push_back(cornerPoints[0][1]);
}