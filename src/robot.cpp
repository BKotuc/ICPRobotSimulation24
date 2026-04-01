/**
 * @file robot.cpp
 * @author Patrik Frustok, Branislav Kotuc
 * @brief This file contains the implementation of the Robot class, which represents a robot in a simulated environment.
 * @date 2024-04-18
 *
 */

#include "robot.h"

Robot::Robot(double x, double y, double orientation, double radius, double detectionLength, double angle, bool rotationDirection)
    : x_(x), y_(y), orientation_(orientation), movingForward_(false), radius_(radius), detectionLength_(detectionLength), angle_(angle), rotationDirection_(rotationDirection) {}

double Robot::getX() const
{
    return x_;
}

void Robot::setX(double x)
{
    x_ = x;
}

double Robot::getY() const
{
    return y_;
}

void Robot::setY(double y)
{
    y_ = y;
}

double Robot::getOrientation() const
{
    return orientation_;
}

void Robot::setOrientation(double orientation)
{
    orientation_ = orientation;
}

void Robot::setMovingForward(bool movingForward)
{
    movingForward_ = movingForward;
}

bool Robot::isMovingForward() const
{
    return movingForward_;
}

bool Robot::isSelected() const
{
    return selected_;
}

void Robot::setSelected(bool selected)
{
    selected_ = selected;
}

double Robot::getRadius() const
{
    return radius_;
}

void Robot::setRadius(double radius)
{
    radius_ = radius;
}

double Robot::getDetectionLength() const
{
    return detectionLength_;
}

void Robot::setDetectionLength(double detectionLength)
{
    detectionLength_ = detectionLength;
}

double Robot::getAngle() const
{
    return angle_;
}

void Robot::setAngle(double angle)
{
    angle_ = angle;
}

bool Robot::getDirectionOfRotation() const
{
    return rotationDirection_;
}

void Robot::setDirectionOfRotation(bool direction)
{
    rotationDirection_ = direction;
}
