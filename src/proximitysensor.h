/**
 * @file proximitysensor.h
 * @author Branislav Kotuc
 * @brief This file contains the implementation of the ProximitySensor class, which
 *        simulates a proximity sensor used for detecting collisions with obstacles,
 *        other robots, and arena boundaries.
 * @date 2024-04-18
 */

#ifndef PROXIMITYSENSOR_H
#define PROXIMITYSENSOR_H

#include "obstacle.h"
#include "robot.h"
#include "arena.h"

class ProximitySensor
{
public:
    /**
     * @brief Constructs a ProximitySensor object associated with a given Robot.
     *
     * @author Branislav Kotuc
     * @param robot The Robot to which the proximity sensor is associated.
     */
    ProximitySensor(Robot &robot);

    /**
     * @brief Detects collisions for the proximity sensor associated with a robot.
     *
     * This method calculates the positions of the sensor vertices relative to the robot's position
     * and orientation, and then checks for collisions with arena boundaries, obstacles, and other robots.
     *
     * @author Branislav Kotuc
     * @param robot The robot with which the proximity sensor is associated.
     * @param obstacles A vector containing the obstacles in the arena.
     * @param otherRobots A vector containing other robots in the arena.
     * @param arena A pointer to the arena in which the robot operates.
     * @return True if a collision is detected, otherwise false.
     */
    bool detectCollision(Robot &robot, std::vector<Obstacle> &obstacles, std::vector<Robot> &otherRobots, Arena *arena);

    /**
     * @brief Vector containing the x-coordinates of the sensor vertices.
     *
     */
    std::vector<double> sensorVerticesX_;

    /**
     * @brief Vector containing the y-coordinates of the sensor vertices.
     */
    std::vector<double> sensorVerticesY_;

private:
    /**
     * @brief Width of the proximity sensor.
     *
     */
    double sensorWidth_;

    /**
     * @brief Length of the proximity sensor.
     *
     */
    double sensorLength_;

    /**
     * @brief Reference to the Robot associated with the proximity sensor.
     */
    Robot &robot_;
};
#endif // PROXIMITYSENSOR_H
