/**
 * @file arena.h
 * @author Patrik Frustok, Branislav Kotuc
 * @brief This file defines the implementation of the Arena class, which represents
 *        the environment where robots operate. It includes methods to add and remove
 *        obstacles and robots, as well as to retrieve information about the arena
 *        such as its width and height.
 * @date 2024-04-18
 */

#ifndef ARENA_H
#define ARENA_H

#include <vector>
#include "obstacle.h"
#include "robot.h"

class Arena
{
public:
    /**
     * @brief Constructor for the Arena object
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param width The width of the constructed arena
     * @param height The height of the constructed arena
     */
    Arena(int width, int height);

    /**
     * @brief Adds a new obstacle to the arena.
     *
     * This method adds the specified obstacle to the arena,
     * making it part of the environment where robots operate.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param obstacle The obstacle to be added to the arena.
     */
    void addObstacle(Obstacle obstacle);

    /**
     * @brief Removes the selected obstacle from the arena.
     *
     * This method loops through the obstacles in the arena to find the selected one.
     * Once found, it removes the obstacle from the vector of obstacles.
     *
     * @author Patrik Frustok
     */
    void removeSelectedObstacle();

    /**
     * @brief Removes the selected robot from the arena.
     *
     * This method loops through the robots in the arena to find the selected one.
     * Once found, it removes the robot from the vector of robots.
     *
     * @author Patrik Frustok
     */
    void removeSelectedRobot();

    /**
     * @brief Adds a new robot to the arena.
     *
     * This method adds a new robot to the vector of robots in the arena.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param robot The robot to be added to the arena.
     */
    void addRobot(Robot robot);

    /**
     * @brief Retrieves a reference to the vector of obstacles in the arena.
     *
     * This method returns a reference to the vector containing all obstacles
     * present in the arena. Modifying this vector will directly affect the
     * obstacles within the arena.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @return A reference to the vector of obstacles in the arena.
     */
    std::vector<Obstacle> &getObstacles();

    /**
     * @brief Retrieves a reference to the vector of robots in the arena
     * @author Patrik Frustok, Branislav Kotuc
     * @return A reference to the vector of robots in the arena
     */
    std::vector<Robot> &getRobots();

    /**
     * @brief Retrieves the width of the arena.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @return The width of the arena.
     */
    int getWidth() const;

    /**
     * @brief Retrieves the height of the arena
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @return The height of the arena
     */
    int getHeight() const;

    /**
     * @brief Sets the width of the arena
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param width The width of the arena to be set
     */
    void setWidth(int width);

    /**
     * @brief Sets the height of the arena
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param height The height of the arena to be set
     */
    void setHeight(int height);

private:
    /**
     * @brief The width of the arena.
     *
     */
    int width_;

    /**
     * @brief The height of the arena.
     *
     */
    int height_;

    /**
     * @brief Vector containing the obstacles in the arena.
     *
     */
    std::vector<Obstacle> obstacles_;

    /**
     * @brief Vector containing the robots in the arena.
     *
     */
    std::vector<Robot> robots_;
};

#endif // ARENA_H
