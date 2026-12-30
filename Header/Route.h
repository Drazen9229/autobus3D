#pragma once

#include <array>
#include <vector>
#include <cstddef>

struct Point2D
{
    float x;
    float y;
};

constexpr int stationCount = 10;

extern const std::array<Point2D, stationCount> stationPositions;

void initializeRoute();

const std::vector<Point2D>& getRoutePoints();

std::size_t getStationRoutePoint(int stationIndex);
