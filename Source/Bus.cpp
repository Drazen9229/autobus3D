#include "Bus.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <random>
#include <deque>
#include <optional>

static Point2D busPosition = {0.0f, 0.0f};
static double routeDistance = 0.0;

static std::size_t nextRoutePoint = 1;
constexpr float busSpeed = 0.20f;
constexpr double openDuration = 10.0;
constexpr double doorDuration = 0.8;
constexpr double stopDuration = openDuration + 2.0 * doorDuration;
constexpr double timeEpsilon = 1e-9;
static bool busStopped = true;
static double stopTimeRemaining = stopDuration;
static int nextStation = 1;
constexpr int maxPassengers = 50;
static std::deque<int> passengers;
static int nextPassengerId = 0;
constexpr double walkDuration = 2.6;
constexpr double threshold = 0.39;
static std::optional<PassengerWalk> walk;
static double walkStart = 0.0;
static bool crossed = false;

static bool inspectorOnBoard = false;
static int totalFines = 0;
static std::mt19937 randomGenerator(std::random_device{}());

void initializeBus()
{
    busPosition = stationPositions[0];
    routeDistance = 0.0;
    nextRoutePoint = 1;
    busStopped = true;
    stopTimeRemaining = stopDuration;
    nextStation = 1;
    passengers.clear();
    nextPassengerId = 0;
    walk.reset();
    inspectorOnBoard = false;
    totalFines = 0;
}

static void startWalk(int id, bool inspector, bool entering)
{
    walk = PassengerWalk{id, inspector, entering, 0.f};
    stopTimeRemaining = std::max(stopTimeRemaining, walkDuration + doorDuration);
    walkStart = std::min(stopTimeRemaining, stopDuration - doorDuration);
    crossed = false;
}

static void updateWalk()
{
    if (!walk || stopTimeRemaining > walkStart + timeEpsilon) return;

    const double elapsed = std::max(0.0, walkStart - stopTimeRemaining);
    const double progress = elapsed / walkDuration;
    walk->progress = static_cast<float>(progress);
    const double crossingTime = walk->entering ? threshold : 1.0 - threshold;
    if (!crossed && progress >= crossingTime) {
        crossed = true;
        if (walk->inspector) {
            inspectorOnBoard = walk->entering;
            if (!inspectorOnBoard) {
                std::uniform_int_distribution<int> fines(0, static_cast<int>(passengers.size()));
                totalFines += fines(randomGenerator);
            }
        } else if (walk->entering) {
            passengers.push_back(walk->id);
        } else {
            passengers.pop_front();
        }
    }
    if (elapsed + timeEpsilon >= walkDuration) walk.reset();
}

void updateBus(double deltaTime)
{
    const auto& points = getRoutePoints();

    if (points.size() < 2 || deltaTime <= 0.0)
    {
        return;
    }

    double remainingTime = deltaTime;

    while (remainingTime > 0.0)
    {
        if (busStopped)
        {
            if (remainingTime < stopTimeRemaining)
            {
                stopTimeRemaining -= remainingTime;
                updateWalk();
                return;
            }

            remainingTime -= stopTimeRemaining;
            stopTimeRemaining = 0.0;
            updateWalk();
            busStopped = false;
            continue;
        }

        const Point2D& target = points[nextRoutePoint];

        float dx = target.x - busPosition.x;
        float dy = target.y - busPosition.y;
        float distance = std::sqrt(dx * dx + dy * dy);

        double timeToTarget = distance / busSpeed;
        // Računamo samo dio kadra u kojem autobus prelazi put.
        routeDistance += busSpeed * std::min(remainingTime, timeToTarget);

        if (timeToTarget <= remainingTime)
        {
            busPosition = target;
            remainingTime -= timeToTarget;

            bool arrivedAtStation = nextRoutePoint == getStationRoutePoint(nextStation);
            nextRoutePoint = (nextRoutePoint + 1) % points.size();

            if (arrivedAtStation)
            {
                busStopped = true;
                stopTimeRemaining = stopDuration;
                if (inspectorOnBoard)
                    startWalk(-1, true, false);

                nextStation = (nextStation + 1) % stationCount;
            }
        }
        else
        {
            float ratio = static_cast<float>(busSpeed * remainingTime / distance);

            busPosition.x += dx * ratio;
            busPosition.y += dy * ratio;

            remainingTime = 0.0;
        }
    }
}

double getRouteDistance()
{
    return routeDistance;
}

Point2D getBusPosition()
{
    return busPosition;
}

bool isBusStopped()
{
    return busStopped;
}

float getDoorOpening()
{
    if (!busStopped) return 0.0f;
    const double elapsed = stopDuration - stopTimeRemaining;
    const double t = std::clamp(std::min(elapsed, stopTimeRemaining) / doorDuration, 0.0, 1.0);
    return static_cast<float>(t * t * (3.0 - 2.0 * t));
}

bool areDoorsOpen()
{
    return busStopped && stopTimeRemaining <= stopDuration - doorDuration + timeEpsilon &&
           stopTimeRemaining > doorDuration + timeEpsilon;
}

const PassengerWalk* getPassengerWalk()
{
    return walk && stopTimeRemaining <= walkStart + timeEpsilon ? &*walk : nullptr;
}

int getPassengerCount()
{
    return static_cast<int>(passengers.size()) + (inspectorOnBoard ? 1 : 0);
}

static bool canStartWalk()
{
    return areDoorsOpen() && !walk && !inspectorOnBoard;
}

void addPassenger()
{
    if (canStartWalk() && getPassengerCount() < maxPassengers)
        startWalk(nextPassengerId++, false, true);
}

void removePassenger()
{
    if (canStartWalk() && !passengers.empty())
        startWalk(passengers.front(), false, false);
}

void boardInspector()
{
    if (canStartWalk() && getPassengerCount() < maxPassengers)
        startWalk(-1, true, true);
}

bool isInspectorOnBoard()
{
    return inspectorOnBoard;
}

int getTotalFines()
{
    return totalFines;
}
