#pragma once
#include <glm/glm.hpp>

struct Camera {
    glm::vec3 position{0.0f, 0.0f, 2.0f};
    float yaw = 0.0f;
    float pitch = 0.0f;

    void turn(float dx, float dy);
    glm::mat4 viewMatrix() const;
};
