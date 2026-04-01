/**
 * @file arena.cpp
 * @author Patrik Frustok, Branislav Kotuc
 * @brief This file defines the implementation of the Arena class, which represents
 *        the environment where robots operate. It includes methods to add and remove
 *        obstacles and robots, as well as to retrieve information about the arena
 *        such as its width and height.
 * @date 2024-04-18
 */

#include "arena.h"

Arena::Arena(int width, int height) : width_(width), height_(height) {}

void Arena::addObstacle(Obstacle obstacle)
{
    obstacles_.push_back(obstacle);
}

void Arena::addRobot(Robot robot)
{
    robots_.push_back(robot);
}

std::vector<Obstacle> &Arena::getObstacles()
{
    return obstacles_;
}

std::vector<Robot> &Arena::getRobots()
{
    return robots_;
}

int Arena::getWidth() const
{
    return width_;
}

int Arena::getHeight() const
{
    return height_;
}

void Arena::setWidth(int width)
{
    width_ = width;
}

void Arena::setHeight(int height)
{
    height_ = height;
}

void Arena::removeSelectedObstacle()
{
    // Loop through obstacles to find the selected one
    for (auto it = obstacles_.begin(); it != obstacles_.end(); ++it)
    {
        if (it->isSelected())
        {
            obstacles_.erase(it); // Remove the obstacle
            break;                // Stop the loop after removing the obstacle
        }
    }
}

void Arena::removeSelectedRobot()
{
    // Loop through robots to find the selected one
    for (auto it = robots_.begin(); it != robots_.end(); ++it)
    {
        if (it->isSelected())
        {
            robots_.erase(it); // Remove the robot
            break;             // Stop the loop after removing the robot
        }
    }
}