#pragma once
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <array>

// Redoslijed strana: prednja, desna, gornja, lijeva, donja, zadnja.
using FaceColors = std::array<glm::vec3, 6>;

void initBox(GLuint program);
void drawBox(const glm::mat4& parentModel, glm::vec3 center, glm::vec3 size,
             const FaceColors& colors, glm::vec3 rotationDegrees = glm::vec3(0.0f));
void drawBox(const glm::mat4& parentModel, glm::vec3 center, glm::vec3 size,
             glm::vec3 color, glm::vec3 rotationDegrees = glm::vec3(0.0f));
void drawGroundPlane(glm::vec3 center, glm::vec2 size, glm::vec3 color);
void drawBoxFront();
void destroyBox();
