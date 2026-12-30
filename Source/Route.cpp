#include "Route.h"
#include <vector>

const std::array<Point2D, stationCount> stationPositions = {{
    {-0.65f, -0.45f},
    {-0.20f, -0.65f},
    { 0.35f, -0.55f},
    { 0.65f, -0.20f},
    { 0.50f,  0.25f},
    { 0.65f,  0.60f},
    { 0.10f,  0.65f},
    {-0.25f,  0.35f},
    {-0.65f,  0.55f},
    {-0.75f,  0.05f}
}};

static std::vector<Point2D> routePoints;
constexpr int samplesPerSegment = 40;

Point2D interpolateCurve(const Point2D& p0,const Point2D& p1,const Point2D& p2,const Point2D& p3,float t)
{
    //Catmull–Rom interpolacija
    float t2 = t * t;
    float t3 = t2 * t;

    Point2D point;

    point.x = 0.5f * (2.0f * p1.x + (-p0.x + p2.x) * t + (2.0f * p0.x - 5.0f * p1.x + 4.0f * p2.x - p3.x) * t2 + (-p0.x + 3.0f * p1.x - 3.0f * p2.x + p3.x) * t3 );
    point.y = 0.5f * ( 2.0f * p1.y + (-p0.y + p2.y) * t + (2.0f * p0.y - 5.0f * p1.y + 4.0f * p2.y - p3.y) * t2 + (-p0.y + 3.0f * p1.y - 3.0f * p2.y + p3.y) * t3 );

    return point;
}

void initializeRoute()
{
    routePoints.clear();
    routePoints.reserve(stationCount * samplesPerSegment);

    for (int i = 0; i < stationCount; i++)
    {
        const Point2D& p0 = stationPositions[(i + stationCount - 1) % stationCount];
        const Point2D& p1 = stationPositions[i];
        const Point2D& p2 = stationPositions[(i + 1) % stationCount];
        const Point2D& p3 = stationPositions[(i + 2) % stationCount];

        for (int j = 0; j < samplesPerSegment; j++)
        {
            float t = static_cast<float>(j) / samplesPerSegment;

            Point2D point = interpolateCurve(p0, p1, p2, p3, t);
            routePoints.push_back(point);
        }
    }
}

const std::vector<Point2D>& getRoutePoints()
{
    return routePoints;
}

std::size_t getStationRoutePoint(int stationIndex)
{
    return static_cast<std::size_t>(stationIndex) * samplesPerSegment;
}
