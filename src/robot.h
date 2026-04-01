/**
 * @file robot.h
 * @author Patrik Frustok, Branislav Kotuc
 * @brief This file contains the implementation of the Robot class, which represents a robot in a simulated environment.
 * @date 2024-04-18
 */

#ifndef ROBOT_H
#define ROBOT_H

#include <QtMath>

class Robot
{
public:
    /**
     * @brief Constructor for a new Robot object with the specified position and orientation.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param x The x-coordinate of the robot's position.
     * @param y The y-coordinate of the robot's position.
     * @param orientation The orientation of the robot.
     * @param radius The radius of the robot's body.
     * @param detectionLength The robot's proximity sensor offset length.
     * @param angle The angle of rotation when the robot is detecting a collision.
     * @param rotationDirection The direction of rotation when the robot is detecting a collision.
     */
    Robot(double x, double y, double orientation, double radius, double detectionLength, double angle, bool rotationDirection);

    /**
     * @brief Gets the x-coordinate of the robot's position.
     * @author Patrik Frustok, Branislav Kotuc
     * @return The x-coordinate of the robot's position.
     */
    double getX() const;

    /**
     * @brief Sets the x-coordinate of the robot's position.
     * @author Patrik Frustok, Branislav Kotuc
     * @param x The new x-coordinate of the robot's position.
     */
    void setX(double x);

    /**
     * @brief Gets the y-coordinate of the robot's position.
     * @author Patrik Frustok, Branislav Kotuc
     * @return The y-coordinate of the robot's position.
     */
    double getY() const;

    /**
     * @brief Sets the y-coordinate of the robot's position.
     * @author Patrik Frustok, Branislav Kotuc
     * @param y The new y-coordinate of the robot's position.
     */
    void setY(double y);

    /**
     * @brief Gets the orientation of the robot in radians.
     * @author Patrik Frustok, Branislav Kotuc
     * @return The robot's orientation in radians.
     */
    double getOrientation() const;

    /**
     * @brief Sets the orientation of a robot.
     * @author Patrik Frustok, Branislav Kotuc
     * @param orientation The new orientation of the robot.
     */
    void setOrientation(double orientation);

    /**
     * @brief Sets the flag indicating whether the robot is moving forward.
     * @author Patrik Frustok, Branislav Kotuc
     * @param movingForward True if the robot is moving forward, false otherwise.
     */
    void setMovingForward(bool movingForward);

    /**
     * @brief Checks if the robot is moving forward.
     * @author Patrik Frustok, Branislav Kotuc
     * @return True if the robot is moving forward, false otherwise.
     */
    bool isMovingForward() const;

    /**
     * @brief Checks if the robot is selected.
     * @author Patrik Frustok
     * @return True if the robot is selected, false otherwise.
     */
    bool isSelected() const;

    /**
     * @brief Sets the flag indicating whether the robot is selected.
     * @author Patrik Frustok
     * @param movingForward True if the robot is selected, false otherwise.
     */
    void setSelected(bool selected);

    /**
     * @brief Gets the radius of the robot's body.
     * @author Branislav Kotuc
     * @return The radius of the robot's body.
     */
    double getRadius() const;

    /**
     * @brief Sets the radius of the robot's body.
     * @author Branislav Kotuc
     * @param radius The new radius of the robot's body.
     */
    void setRadius(double radius);

    /**
     * @brief Gets the detection length of the robot's proximity sensor.
     * @author Branislav Kotuc
     * @return The detection length of the robot's proximity sensor.
     */
    double getDetectionLength() const;

    /**
     * @brief Sets the detection length of the robot's proximity sensor.
     * @author Branislav Kotuc
     * @param detectionLength The new detection length of the robot's proximity sensor.
     */
    void setDetectionLength(double detectionLength);

    /**
     * @brief Gets the angle of rotation for when a robot is detecting a collision.
     * @author Branislav Kotuc
     * @return double The angle of rotation when a robot is detecting a collision.
     */
    double getAngle() const;

    /**
     * @brief Sets the angle of rotation for when a robot is detecting a collision.
     * @author Branislav Kotuc
     * @param angle The new angle of rotation for the robot's collision avoidance.
     */
    void setAngle(double angle);

    /**
     * @brief Gets the direction of rotation for when a robot is detecting a collision.
     * @author Branislav Kotuc
     * @return False for counterclockwise rotation, True for clockwise rotation.
     */
    bool getDirectionOfRotation() const;

    /**
     * @brief Sets the direction of rotation for when a robot is detecting a collision.
     * @author Branislav Kotuc
     * @param direction The new direction of rotation for the robot's collision avoidance.
     * False for counterclockwise rotation, True for clockwise rotation
     */
    void setDirectionOfRotation(bool direction);

private:
    /**
     * @brief The x-coordinate of the robot's position.
     */
    double x_;

    /**
     * @brief The y-coordinate of the robot's position.
     */
    double y_;

    /**
     * @brief The orientation of the robot in radians.
     */
    double orientation_;

    /**
     * @brief Indicates whether the robot is moving forward.
     */
    bool movingForward_;

    /**
     * @brief Indicates whether the robot is selected.
     *
     * Defaults to false.
     */
    bool selected_ = false;

    /**
     * @brief The radius of the robot's body.
     *
     * Defaults to 20.0.
     */
    double radius_ = 20.0;

    /**
     * @brief The detection length of the robot's proximity sensor.
     *
     * Defaults to 35.0.
     */
    double detectionLength_ = 35.0;

    /**
     * @brief The angle of ratation when detecting a collision.
     *
     * Defaults to 25.0.
     */
    double angle_ = 25.0;

    /**
     * @brief The direction of robot's rotation when detecting a collision.
     *
     * False = counter clockwise rotation.
     * True = clockwise rotation.
     *
     * Defaults to true.
     */
    bool rotationDirection_ = true;
};

#endif // ROBOT_H
