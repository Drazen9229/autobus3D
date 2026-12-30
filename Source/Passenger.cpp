#include "Passenger.h"
#include "Box.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

namespace {
    const glm::vec3 skin(0.94f, 0.66f, 0.46f);
    const glm::vec3 dark(0.09f, 0.10f, 0.14f);
    const glm::vec3 navy(0.10f, 0.20f, 0.40f);
    const glm::vec3 gold(1.0f, 0.76f, 0.15f);

    float aisleProgress(float t)
    {
        return glm::max(0.f, (t - 0.69f) / 0.31f);
    }

    glm::vec3 path(float t)
    {
        float x, z;
        if (t < 0.28f) {
            const float u = t / 0.28f;
            x = 2.55f - 0.71f * u;
            z = -0.45f + 1.30f * (1.f - u) * (1.f - u);
        } else if (t < 0.55f) {
            x = 1.84f - 1.20f * (t - 0.28f) / 0.27f;
            z = -0.45f;
        } else if (t < 0.69f) {
            const float angle = glm::radians(90.f) * (t - 0.55f) / 0.14f;
            x = 0.64f - 0.40f * std::sin(angle);
            z = -0.05f - 0.40f * std::cos(angle);
        } else {
            x = 0.24f;
            z = -0.05f + 2.85f * aisleProgress(t);
        }

        const float y = -0.34f + 0.35f * glm::smoothstep(0.30f, 0.40f, t);
        return {x, y, z};
    }

    glm::vec3 jacketColor(int id)
    {
        const float hue = id * 2.39996f;
        return glm::vec3(0.57f) + 0.40f * glm::vec3(
            std::cos(hue), std::cos(hue - 2.0944f), std::cos(hue + 2.0944f));
    }

    void drawHead(const glm::mat4& body, bool inspector)
    {
        drawBox(body, {0, 1.55f, 0}, {0.28f, 0.30f, 0.26f}, skin);
        for (float side : {-1.f, 1.f})
            drawBox(body, {side * 0.06f, 1.56f, 0.13f}, {0.026f, 0.036f, 0.01f}, dark);

        if (inspector) {
            drawBox(body, {0, 1.70f, 0}, {0.31f, 0.11f, 0.29f}, navy);
            drawBox(body, {0, 1.66f, 0.18f}, {0.31f, 0.03f, 0.10f}, navy);
        } else {
            drawBox(body, {0, 1.68f, 0}, {0.29f, 0.08f, 0.27f}, dark);
        }
    }

    void drawLimbs(const glm::mat4& body, float phase, glm::vec3 jacket, glm::vec3 pants)
    {
        for (float side : {-1.f, 1.f}) {
            const float swing = side * std::sin(phase);
            const float bend = 0.55f * glm::max(0.f, side * std::cos(phase));
            auto leg = glm::translate(body, glm::vec3(side * 0.102f, 0.84f, 0));
            leg = glm::rotate(leg, -0.34f * swing - 0.5f * bend, glm::vec3(1, 0, 0));
            drawBox(leg, {0, -0.19f, 0}, {0.166f, 0.42f, 0.19f}, pants);
            auto knee = glm::translate(leg, glm::vec3(0, -0.38f, 0));
            knee = glm::rotate(knee, bend, glm::vec3(1, 0, 0));
            drawBox(knee, {0, -0.18f, 0}, {0.145f, 0.38f, 0.16f}, pants);
            auto foot = glm::translate(knee, glm::vec3(0, -0.365f, 0));
            foot = glm::rotate(foot, 0.34f * swing - 0.5f * bend, glm::vec3(1, 0, 0));
            drawBox(foot, {0, -0.045f, 0.045f}, {0.16f, 0.10f, 0.27f}, dark);

            auto arm = glm::translate(body, glm::vec3(side * 0.26f, 1.34f, 0));
            arm = glm::rotate(arm, 0.38f * swing, glm::vec3(1, 0, 0));
            drawBox(arm, {0, -0.21f, 0}, {0.13f, 0.54f, 0.17f}, jacket);
            drawBox(arm, {0, -0.54f, 0}, {0.11f, 0.13f, 0.14f}, skin);
        }
    }
}

void drawPassenger(const PassengerWalk& walk)
{
    const float t = walk.entering ? walk.progress : 1.f - walk.progress;
    const float step = walk.entering ? 0.005f : -0.005f;
    const glm::vec3 direction = path(t + step) - path(t - step);
    const float cycles = 4.f * t + aisleProgress(t);
    const float phase = glm::radians(360.f * (walk.entering ? cycles : -cycles));
    auto position = path(t);
    position.y -= 0.043f * std::sin(phase) * std::sin(phase);
    auto body = glm::translate(glm::mat4(1.f), position);
    body = glm::rotate(body, std::atan2(direction.x, direction.z), glm::vec3(0, 1, 0));

    const auto jacket = walk.inspector ? navy : jacketColor(walk.id);
    const glm::vec3 pants = walk.inspector ? dark : glm::vec3(0.15f, 0.21f, 0.30f);
    drawBox(body, {0, 1.12f, 0}, {0.40f, 0.58f, 0.25f}, jacket);
    if (walk.inspector)
        drawBox(body, {0, 1.15f, 0}, {0.41f, 0.06f, 0.26f}, gold);

    drawHead(body, walk.inspector);
    drawLimbs(body, phase, jacket, pants);
}
