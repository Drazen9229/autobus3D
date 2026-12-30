#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

void Camera::turn(float dx, float dy)
{
    constexpr float sensitivity = 0.1f;
    yaw = std::clamp(yaw + dx * sensitivity, -90.0f, 90.0f);
    pitch = std::clamp(pitch + dy * sensitivity, -85.0f, 85.0f);
}

glm::mat4 Camera::viewMatrix() const
{
    const float horizontal = glm::radians(yaw);
    const float vertical = glm::radians(pitch);

    const glm::vec3 direction(
        std::sin(horizontal) * std::cos(vertical),
        std::sin(vertical),
        -std::cos(horizontal) * std::cos(vertical)
    );

    return glm::lookAt(position, position + direction, glm::vec3(0, 1, 0));
}
