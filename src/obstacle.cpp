/**
 * @file obstacle.cpp
 * @author Patrik Frustok, Branislav Kotuc
 * @brief This file contains the implementation of the Obstacle class, which represents
 *        a rectangular obstacle in the arena. It includes methods to retrieve and set
 *        the position and dimensions of the obstacle, as well as to check if a point
 *        lies within the obstacle's bounding box.
 * @date 2024-04-18
 */

#include "obstacle.h"

Obstacle::Obstacle(int x, int y, int width, int height)
    : x_(x), y_(y), width_(width), height_(height) {}

int Obstacle::getX() const
{
    return x_;
}

int Obstacle::getY() const
{
    return y_;
}

int Obstacle::getWidth() const
{
    return width_;
}

int Obstacle::getHeight() const
{
    return height_;
}

bool Obstacle::containsPoint(double x, double y)
{
    // Check if the given point lies within the bounding box of the obstacle
    if (x >= x_ && x <= x_ + width_ && y >= y_ && y <= y_ + height_)
    {
        return true; // Point is within the bounding box
    }
    return false; // Point is outside the bounding box
}

bool Obstacle::isSelected() const
{
    return selected_;
}

void Obstacle::setSelected(bool selected)
{
    selected_ = selected;
}