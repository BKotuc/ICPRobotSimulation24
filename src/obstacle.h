/**
 * @file obstacle.h
 * @author Patrik Frustok, Branislav Kotuc
 * @brief This file contains the implementation of the Obstacle class, which represents
 *        a rectangular obstacle in the arena. It includes methods to retrieve and set
 *        the position and dimensions of the obstacle, as well as to check if a point
 *        lies within the obstacle's bounding box.
 * @date 2024-04-18
 */

#ifndef OBSTACLE_H
#define OBSTACLE_H

class Obstacle
{
public:
    /**
     * @brief Constructor for a new Obstacle object with the specified position and dimensions.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param x The x-coordinate of the top-left corner of the obstacle.
     * @param y The y-coordinate of the top-left corner of the obstacle.
     * @param width The width of the obstacle.
     * @param height The height of the obstacle.
     */
    Obstacle(int x, int y, int width, int height);

    /**
     * @brief Checks if the obstacle is selected.
     *
     * @author Patrik Frustok
     * @return true if the obstacle is selected, false otherwise.
     */
    bool isSelected() const;

    /**
     * @brief Sets the selection status of the obstacle.
     *
     * @author Patrik Frustok
     * @param selected true to select the obstacle, false to deselect it.
     */
    void setSelected(bool selected);

    /**
     * @brief Retrieves the x-coordinate of the top-left corner of the obstacle.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @return The x-coordinate.
     */
    int getX() const;

    /**
     * @brief Retrieves the y-coordinate of the top-left corner of the obstacle.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @return The y-coordinate.
     */
    int getY() const;

    /**
     * @brief Retrieves the width of the obstacle.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @return The width of the obstacle.
     */
    int getWidth() const;

    /**
     * @brief Retrieves the height of the obstacle.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @return The height of the obstacle.
     */
    int getHeight() const;

    /**
     * @brief Checks if a given point lies within the bounding box of the obstacle.
     *
     * @author Branislav Kotuc
     * @param x The x-coordinate of the point.
     * @param y The y-coordinate of the point.
     * @return true if the point is inside the obstacle's bounding box, false otherwise.
     */
    bool containsPoint(double x, double y);

private:
    /**
     * @brief The x-coordinate of the top-left corner of the obstacle.
     *
     */
    int x_;

    /**
     * @brief The y-coordinate of the top-left corner of the obstacle.
     *
     */
    int y_;

    /**
     * @brief The width of the obstacle.
     *
     */
    int width_;

    /**
     * @brief The height of the obstacle.
     *
     */
    int height_;

    /**
     * @brief Indicates whether the obstacle is selected or not.
     *
     */
    bool selected_;
};

#endif // OBSTACLE_H
