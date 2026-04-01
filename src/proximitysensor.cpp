/**
 * @file proximitysensor.cpp
 * @author Branislav Kotuc
 * @brief This file contains the implementation of the ProximitySensor class, which
 *        simulates a proximity sensor used for detecting collisions with obstacles,
 *        other robots, and arena boundaries.
 * @date 2024-04-18
 */

#include "proximitysensor.h"

ProximitySensor::ProximitySensor(Robot &robot) : robot_(robot){};

bool ProximitySensor::detectCollision(Robot &robot, std::vector<Obstacle> &obstacles, std::vector<Robot> &otherRobots, Arena *arena)
{
    // Get robot position and orientation
    double robotX = robot.getX();
    double robotY = robot.getY();
    double robotOrientation = robot.getOrientation();

    // Calculate sensor length and width
    sensorLength_ = robot.getDetectionLength();
    sensorWidth_ = robot.getRadius() * 1.75;

    // Calculate sensor vertices relative to the robot's position and orientation
    double sensorCenterX = robotX + sensorLength_ * cos(-robotOrientation);
    double sensorCenterY = robotY + sensorLength_ * sin(-robotOrientation);

    // Calculate sensor vertices based on the number of vertices
    const int numVertices = 9; // Odd numbers for it to work nicely
    sensorVerticesX_.clear();
    sensorVerticesY_.clear();
    for (int i = 0; i < numVertices; ++i)
    {
        double angle = robotOrientation + (i - numVertices / 2) * (M_PI / (numVertices - 1)); // Distribute vertices evenly
        double vertexX = sensorCenterX + sensorWidth_ * cos(-angle);
        double vertexY = sensorCenterY + sensorWidth_ * sin(-angle);
        sensorVerticesX_.push_back(vertexX);
        sensorVerticesY_.push_back(vertexY);
    }

    // Check for collisions with arena boundaries
    for (int i = 0; i < numVertices; ++i)
    {
        if (sensorVerticesX_[i] < 0 || sensorVerticesX_[i] >= arena->getWidth() || sensorVerticesY_[i] < 0 || sensorVerticesY_[i] >= arena->getHeight())
        {
            return true; // Collision with arena boundary detected
        }
    }

    // Check for collisions with obstacles
    for (Obstacle &obstacle : obstacles)
    {
        for (int i = 0; i < numVertices; ++i)
        {
            if (obstacle.containsPoint(sensorVerticesX_[i], sensorVerticesY_[i]))
            {
                return true; // Collision detected with obstacle
            }
        }
    }

    // Check for collisions with other robots
    for (Robot &otherRobot : otherRobots)
    {
        // Avoid self-collision
        if (&otherRobot == &robot)
            continue;

        // Check if any vertex of the sensor lies within the other robot's bounding box
        double otherRobotX = otherRobot.getX() + 5; // Adjusted to make the detection faster
        double otherRobotY = otherRobot.getY() + 5; // Adjusted to make the detection faster
        for (int i = 0; i < numVertices; ++i)
        {
            if (sensorVerticesX_[i] >= otherRobotX - sensorWidth_ && sensorVerticesX_[i] <= otherRobotX + sensorWidth_ &&
                sensorVerticesY_[i] >= otherRobotY - sensorWidth_ && sensorVerticesY_[i] <= otherRobotY + sensorWidth_)
            {
                return true; // Collision detected with other robot
            }
        }
    }

    return false; // No collision detected
}
