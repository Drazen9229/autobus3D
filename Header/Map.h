#pragma once
#include <GL/glew.h>
#include <glm/glm.hpp>

bool initMap(GLuint program);
void renderMap(int windowWidth, int windowHeight);
void drawMapScreen(const glm::mat4& screen);
void cleanupMap();
