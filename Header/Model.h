#pragma once
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

struct Model {
    struct Part {
        GLint first;
        GLsizei count;
        glm::vec3 color;
    };

    GLuint vao = 0, vbo = 0;
    GLint modelLocation, normalLocation, colorLocation;
    std::vector<Part> parts;

    bool load(GLuint program, const char* path);
    void draw(const glm::mat4& model) const;
    void cleanup();
};
