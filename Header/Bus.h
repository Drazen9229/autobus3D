#pragma once
#include "Route.h"

void initializeBus();
Point2D getBusPosition();
double getRouteDistance();
void updateBus(double deltaTime);
bool isBusStopped();
float getDoorOpening();
bool areDoorsOpen();
int getPassengerCount();
void addPassenger();
void removePassenger();

void boardInspector();
bool isInspectorOnBoard();
int getTotalFines();

struct PassengerWalk {
    int id;
    bool inspector;
    bool entering;
    float progress;
};

const PassengerWalk* getPassengerWalk();
