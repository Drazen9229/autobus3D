#include "Road.h"
#include "Box.h"
#include <cmath>

static void drawTree(float x, float z)
{
    const glm::mat4 world(1.f);
    const glm::vec3 bark(0.42f, 0.26f, 0.15f);
    const glm::vec3 leaves(0.22f, 0.50f, 0.23f);
    drawBox(world, {x, 0.50f, z}, {0.40f, 1.80f, 0.40f}, bark);
    drawBox(world, {x, 2.65f, z}, {2.60f, 2.50f, 2.60f}, leaves);
}

void drawRoad(double routeDistance)
{
    // 0.20 jedinica na mapi u sekundi odgovara brzini 10 m/s na putu.
    constexpr double metersPerMapUnit = 50.0;
    constexpr float segmentLength = 8.0f;
    const float offset = static_cast<float>(
        std::fmod(routeDistance * metersPerMapUnit, segmentLength));

    const glm::vec3 grass(0.42f, 0.61f, 0.33f);
    const glm::vec3 shoulder(0.62f, 0.59f, 0.49f);
    const glm::vec3 asphalt(0.29f, 0.32f, 0.36f);
    const glm::vec3 white(0.96f, 0.96f, 0.90f);

    // Autobus je u desnoj traci. Kolovoz je 32 cm ispod poda kabine.
    constexpr float centerX = -1.8f;
    drawGroundPlane({0, -0.40f, 0}, {300, 300}, grass);
    drawGroundPlane({centerX, -0.34f, 0}, {8.8f, 300}, shoulder);
    drawGroundPlane({centerX, -0.32f, 0}, {7.8f, 300}, asphalt);
    for (float side : {-1.f, 1.f}) {
        drawGroundPlane({centerX + side * 3.6f, -0.312f, 0}, {0.14f, 300}, white);
    }

    // Ponavljamo oznake i iza kamere jer vozač može gledati kroz bočne prozore.
    for (int i = -15; i <= 15; ++i) {
        const float z = i * segmentLength + offset;
        drawGroundPlane({centerX, -0.312f, z}, {0.16f, 3.f}, white);
    }

    constexpr float treeSpacing = 24.f;
    const float treeOffset = static_cast<float>(
        std::fmod(routeDistance * metersPerMapUnit, treeSpacing));

    for (int i = -6; i <= 6; ++i) {
        const float z = i * treeSpacing + treeOffset;
        drawTree(-9.f, z - 7.f);
        drawTree(5.f, z - 16.f);
    }
}
