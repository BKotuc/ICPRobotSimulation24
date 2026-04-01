/**
 * @file rendererwidget.h
 * @author Patrik Frustok, Branislav Kotuc
 * @brief Contains the implementation of the RendererWidget class, which provides functionality for
 *        visualizing and interacting with the simulation environment.
 * @date 2024-04-18
 */
#ifndef RENDERERWIDGET_H
#define RENDERERWIDGET_H

#include "arena.h"
#include "proximitysensor.h"
#include <QWidget>
#include <QPainter>
#include <QKeyEvent>
#include <QtMath>
#include <QTimer>
#include <QMouseEvent>

class RendererWidget : public QWidget
{
    Q_OBJECT
public:
    /**
     * @brief Constructor for a RendererWidget object.
     *
     * Initializes the widget with the given arena dimensions and sets up event handling.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param parent The parent widget.
     * @param arenaWidth The width of the arena.
     * @param arenaHeight The height of the arena.
     */
    explicit RendererWidget(QWidget *parent = nullptr, int arenaWidth = 0, int arenaHeight = 0);

    /**
     * @brief Sets the arena for visualization.
     *
     * This method sets the arena and its dimensions to be visualized in the widget.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param arena A pointer to the Arena object.
     * @param width The width of the arena.
     * @param height The height of the arena.
     */
    void setArena(Arena *arena, int width, int height);

    /**
     * @brief Starts autonomous movement.
     *
     * This method creates and starts a timer to update the position of the robots periodically.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param defaultSpeed The default speed of autonomous movement.
     */
    void startAutonomousMovement(int defaultSpeed);

    /**
     * @brief Stops autonomous movement.
     *
     * This method stops the timer responsible for updating the position of the robots.
     *
     * @author Patrik Frustok, Branislav Kotuc
     */
    void stopAutonomousMovement();

    /**
     * @brief Resumes autonomous movement.
     *
     * This method resumes the timer at the same speed as before pausing.
     *
     * @author Branislav Kotuc
     */
    void resumeAutonomousMovement();

    /**
     * @brief Updates the arena by moving robots and handling collisions.
     *
     * If the arena is not null, this method updates the position of each robot
     * based on its orientation and velocity. It also checks for collisions between
     * robots and obstacles using proximity sensors and adjusts their movement and velocity accordingly.
     * Finally, it triggers a redraw to update the visualization.
     *
     * @author Branislav Kotuc
     */
    void updateArena();

    /**
     * @brief Initializes the robots in the arena for autonomous movement.
     *
     * If the arena is not null, this method sets the movement direction of each robot
     * to forward and initializes proximity sensors for collision detection.
     *
     * @author Branislav Kotuc
     */
    void initializeRobots();

    /**
     * @brief Sets the mode for adding a new robot.
     *
     * @author Branislav Kotuc
     * @param enabled If true, enables the mode for adding a new robot; otherwise, disables it.
     */
    void setAddRobotMode(bool enabled);

    /**
     * @brief Gets the currently active robot.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @return A pointer to the active robot.
     */
    Robot *getActiveRobot() const;

signals:
    /**
     * @brief Signal emitted when a request to add a robot at a specific position with a given orientation is made.
     *
     * @author Branislav Kotuc
     * @param position The position where the robot is requested to be added.
     * @param orientation The orientation of the robot when added.
     * @param radius The radius of the robot to be added.
     * @param detectionLength The offset of the robot's sensor for detecting collisions.
     * @param angle The angle of rotation when the robot is detecting a collision.
     * @param rotationDirection The direction of rotation when the robot is detecting a collision.
     */
    void addRobotRequested(const QPointF &position, double orientation, double radius, double detectionLength, double angle, bool rotationDirection);

public slots:
    /**
     * @brief Sets the simulation speed.
     *
     * This slot method calculates the timer interval based on the speed value provided as input.
     * It stops the timer, sets the new interval, and restarts the timer.
     *
     * @author Branislav Kotuc
     * @param speed The simulation speed value.
     */
    void setSimulationSpeed(int speed);

    /**
     * @brief Removes the selected obstacle from the arena.
     *
     * If there is a selected obstacle and the arena is not null, this method removes
     * the selected obstacle from the arena and updates the visualization to reflect
     * the removal.
     *
     * @author Patrik Frustok
     */
    void removeSelectedObstacle();

    /**
     * @brief Removes the selected robot from the arena.
     *
     * If there is an active robot and the arena is not null, this method removes
     * the selected robot from the arena and updates the visualization to reflect
     * the removal.
     *
     * @author Patrik Frustok
     */
    void removeSelectedRobot();

    /**
     * @brief Handles the request to add a robot at a specified position with a given orientation.
     *
     * This slot method checks if the clicked position is not inside any obstacles and within the arena bounds.
     * If the conditions are met, it adds a new robot at the specified position with the provided orientation and other default parameters.
     *
     * @author Branislav Kotuc
     * @param position The position where the robot is requested to be added.
     * @param orientation The orientation of the robot when added.
     * @param radius The radius of the robot to be added.
     * @param detectionLength The offset of the robot's sensor for detecting collisions.
     * @param angle The angle of rotation when the robot is detecting a collision.
     * @param rotationDirection The direction of rotation when the robot is detecting a collision.
     *
     */
    void handleAddRobotRequest(const QPointF &position, double orientation, double radius, double detectionLength, double angle, bool rotationDirection);

    /**
     * @brief Stops the movement of the active robot.
     *
     * This slot method stops the movement of the active robot by setting its moving forward status to false.
     * If there is an active robot, its movement is stopped, and the visualization is updated.
     *
     * @author Branislav Kotuc
     */
    void stopRobotMovement();

    /**
     * @brief Resumes the movement of the active robot.
     *
     * This slot method resumes the movement of the active robot if it is not colliding with any obstacles.
     * If there is an active robot and no collision is detected, its movement is resumed, and the visualization is updated.
     *
     * @author Branislav Kotuc
     */
    void resumeRobotMovement();

protected:
    /**
     * @brief Paints the visualization widget.
     *
     * This method handles the painting of the visualization widget, including drawing obstacles, robots, and sensors.
     *
     * @author Branislav Kotuc
     * @param event The paint event.
     */
    void paintEvent(QPaintEvent *event) override;

    /**
     * @brief Handles the mouse press event.
     *
     * This method is called when a mouse button is pressed within the widget. It determines if an obstacle or a robot is clicked,
     * and updates the selected obstacle or active robot accordingly. Additionally, it prepares for adding a new robot if in add robot mode.
     *
     * @author Patrik Frustok, Branislav Kotuc
     * @param event A pointer to the mouse press event.
     */
    void mousePressEvent(QMouseEvent *event) override;

    /**
     * @brief Handles the mouse move event.
     *
     * This method is called when the mouse is moved within the widget. If the widget is in add robot mode and the left mouse button is pressed,
     * it calculates the direction from the initial click position to the current position and updates the orientation angle accordingly.
     *
     * @author Branislav Kotuc
     * @param event A pointer to the mouse move event.
     */
    void mouseMoveEvent(QMouseEvent *event) override;

    /**
     * @brief Handles the mouse release event.
     *
     * This method is called when a mouse button is released within the widget. If the widget is in add robot mode and the left mouse button is released,
     * it emits a signal to add a robot at the initial click position with the calculated orientation and other default parameters.
     *
     * @author Branislav Kotuc
     * @param event A pointer to the mouse release event.
     */
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    /**
     * @brief Width of the arena.
     *
     */
    int arenaWidth_;

    /**
     * @brief Height of the arena.
     *
     */
    int arenaHeight_;

    /**
     * @brief Pointer to the Arena object.
     *
     */
    Arena *arena_;

    /**
     * @brief Pointer to the active robot.
     *
     */
    Robot *activeRobot_ = nullptr;

    /**
     * @brief Pointer to the selected obstacle.
     *
     */
    Obstacle *selectedObstacle_ = nullptr;

    /**
     * @brief Pointer to the QTimer object for timing.
     *
     */
    QTimer *timer_ = nullptr;

    /**
     * @brief Vector storing proximity sensors associated with robots.
     *
     */
    std::vector<ProximitySensor> proximitySensors_;

    /**
     * @brief Current speed of the simulation.
     *
     */
    int currentSpeed_;

    /**
     * @brief Flag indicating whether the add robot mode is enabled.
     *
     */
    bool addRobotMode_ = false;

    /**
     * @brief Initial click position for adding robots.
     *
     */
    QPointF initialClickPos_;

    /**
     * @brief  Flag indicating whether a robot has been added.
     *
     */
    bool robotAdded_ = false;

    /**
     * @brief Orientation angle during mouse drag events.
     *
     */
    double MouseDragOrientation_ = 0.0;
};

#endif // RENDERERWIDGET_H
