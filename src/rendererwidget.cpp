/**
 * @file rendererwidget.cpp
 * @author Patrik Frustok, Branislav Kotuc
 * @brief Contains the implementation of the RendererWidget class, which provides functionality for
 *        visualizing and interacting with the simulation environment.
 * @date 2024-04-18
 */

#include "rendererwidget.h"
#include "proximitysensor.h"

RendererWidget::RendererWidget(QWidget *parent, int arenaWidth, int arenaHeight)
    : QWidget(parent), arenaWidth_(arenaWidth), arenaHeight_(arenaHeight), arena_(nullptr)
{
    setFixedSize(arenaWidth_, arenaHeight_); // Set the fixed size of the widget

    timer_ = new QTimer(this);
    connect(timer_, &QTimer::timeout, this, &RendererWidget::updateArena);                           // Timer for updating the arena in set intervals
    connect(this, &RendererWidget::addRobotRequested, this, &RendererWidget::handleAddRobotRequest); // addRobotButton helper
}

void RendererWidget::setArena(Arena *arena, int width, int height)
{
    arena_ = arena;
    arenaWidth_ = width;
    arenaHeight_ = height;
    setFixedSize(arenaWidth_, arenaHeight_); // Set the fixed size of the arena
    update();                                // Trigger a redraw
}

void RendererWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    // Draw arena outline
    painter.drawRect(0, 0, width() - 1, height() - 1);

    // Check if arena has been initialized before attempting to render it
    if (arena_ != nullptr)
    {
        // Draw obstacles
        painter.setBrush(Qt::gray);
        for (Obstacle &obstacle : arena_->getObstacles())
        {
            painter.drawRect(obstacle.getX(), obstacle.getY(), obstacle.getWidth(), obstacle.getHeight());
        }

        for (size_t i = 0; i < arena_->getRobots().size(); ++i)
        {
            painter.setBrush(Qt::green);
            Robot &robot = arena_->getRobots()[i];
            ProximitySensor &sensor = proximitySensors_[i];

            // Draw robot circle using it's radius
            QPointF center(robot.getX(), robot.getY());
            double radius = robot.getRadius();
            painter.drawEllipse(center, radius, radius);

            // Draw orientation line
            double orientation = robot.getOrientation();
            double lineEndX = center.x() + radius * cos(-orientation);
            double lineEndY = center.y() + radius * sin(-orientation);
            painter.drawLine(center, QPointF(lineEndX, lineEndY));

            // Draw sensor polygon
            painter.setBrush(Qt::red);
            QVector<QPointF> sensorVertices;
            for (size_t j = 0; j < sensor.sensorVerticesX_.size(); ++j)
            {
                sensorVertices.push_back(QPointF(sensor.sensorVerticesX_[j], sensor.sensorVerticesY_[j]));
            }
            painter.drawPolygon(sensorVertices);
        }
    }

    // Outline the selected robot
    if (activeRobot_ != nullptr)
    {
        double radius = activeRobot_->getRadius(); // Get the current radius of the active robot
        double diameter = radius * 2.0;            // Calculate the diameter

        // Calculate the bounding rectangle based on the radius
        QRectF boundingRect(activeRobot_->getX() - radius, activeRobot_->getY() - radius, diameter, diameter);

        painter.setPen(QPen(Qt::red, 3));  // Set the outline color and thickness
        painter.setBrush(Qt::NoBrush);     // No fill color
        painter.drawEllipse(boundingRect); // Draw outline around the robot using the calculated bounding rectangle
    }

    if (selectedObstacle_ != nullptr)
    {
        painter.setPen(QPen(Qt::red, 3)); // Set the outline color and thickness
        painter.setBrush(Qt::NoBrush);    // No fill color
        painter.drawRect(selectedObstacle_->getX(), selectedObstacle_->getY(),
                         selectedObstacle_->getWidth(), selectedObstacle_->getHeight()); // Draw outline around the robot
    }

    // Call the base class implementation
    QWidget::paintEvent(event);
}

void RendererWidget::mousePressEvent(QMouseEvent *event)
{
    if (arena_ == nullptr)
    {
        return;
    }

    // Iterate over obstacles to check if any obstacle was clicked
    bool obstacleClicked = false;
    for (Obstacle &obstacle : arena_->getObstacles())
    {
        QRect obstacleRect(obstacle.getX(), obstacle.getY(), obstacle.getWidth(), obstacle.getHeight());
        if (obstacleRect.contains(event->pos()))
        {
            selectedObstacle_ = &obstacle; // Set the clicked obstacle as the selected obstacle
            selectedObstacle_->setSelected(true);
            obstacleClicked = true;
            break; // Exit the loop since we found the clicked obstacle
        }
    }

    // If no obstacle was clicked, clear the selected obstacle
    if (!obstacleClicked)
    {
        if (selectedObstacle_)
        {
            selectedObstacle_->setSelected(false);
        }
        selectedObstacle_ = nullptr;
    }

    // Iterate over robots to check if any robot was clicked
    bool robotClicked = false;
    for (Robot &robot : arena_->getRobots())
    {
        double radius = robot.getRadius(); // Get the radius of the robot
        double diameter = radius * 2.0;    // Calculate the diameter

        // Calculate the bounding rectangle based on the radius
        QRectF robotRect(robot.getX() - radius, robot.getY() - radius, diameter, diameter);
        if (robotRect.contains(event->pos()))
        {
            if (activeRobot_ != nullptr && activeRobot_ != &robot)
            {
                // If there was an active robot and it's not the same as the clicked robot,
                // make the previously active robot autonomous again
                activeRobot_->setMovingForward(true);
                activeRobot_->setSelected(false);
            }
            activeRobot_ = &robot; // Set the clicked robot as the active robot
            activeRobot_->setSelected(true);
            robotClicked = true;
            break; // Exit the loop since we found the clicked robot
        }
    }

    // If no robot was clicked, deactivate the active robot
    if (!robotClicked)
    {
        if (activeRobot_ != nullptr)
        {
            // If there was an active robot and no robot was clicked,
            // make the previously active robot autonomous again
            activeRobot_->setMovingForward(true);
            activeRobot_->setSelected(false);
        }
        activeRobot_ = nullptr;
    }

    if (addRobotMode_)
    {
        initialClickPos_ = event->pos(); // Record the initial click position
        robotAdded_ = false;
    }

    // Call the base class implementation
    QWidget::mousePressEvent(event);
    update(); // Trigger a redraw to visually indicate the active robot or no active robot
}

void RendererWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (addRobotMode_ && event->buttons() & Qt::LeftButton)
    {
        // Calculate the direction from the initial click position to the current position
        QPointF currentPos = event->pos();
        double deltaX = currentPos.x() - initialClickPos_.x();
        double deltaY = currentPos.y() - initialClickPos_.y();
        deltaY = -deltaY;
        MouseDragOrientation_ = atan2(deltaY, deltaX); // Calculate orientation angle

        // Ensure the orientation is within [0, 2 * PI)
        if (MouseDragOrientation_ < 0)
        {
            MouseDragOrientation_ += 2 * M_PI;
        }
    }

    // Call the base class implementation
    QWidget::mouseMoveEvent(event);
}

void RendererWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (addRobotMode_ && event->button() == Qt::LeftButton)
    {
        double radius = 20.0;          // Default radius for robots
        double detectionLength = 35.0; // Default detection length for robots
        double angle = 25.0;           // Default angle of rotation for the robots
        bool rotationDirection = true; // Default direction of rotation for the robots

        // Emit a signal to add a robot at the initial click position with the calculated orientation
        emit addRobotRequested(initialClickPos_, MouseDragOrientation_, radius, detectionLength, angle, rotationDirection);
        robotAdded_ = true;
    }
    else
    {
        // Call the base class implementation
        QWidget::mouseReleaseEvent(event);
    }
}

void RendererWidget::setSimulationSpeed(int speed)
{
    // Calculate the timer interval based on the speed value
    currentSpeed_ = 100 - speed * 4;
    // Stop the timer
    timer_->stop();
    // Set the new interval
    timer_->start(currentSpeed_);
}

void RendererWidget::startAutonomousMovement(int defaultSpeed)
{
    // Create and start a timer to update the position of the robots periodically
    connect(timer_, &QTimer::timeout, this, &RendererWidget::updateArena);
    currentSpeed_ = defaultSpeed;
    timer_->start(defaultSpeed);
}

void RendererWidget::stopAutonomousMovement()
{
    // Stop the timer
    timer_->stop();
}

void RendererWidget::resumeAutonomousMovement()
{
    // Resume the timer at the same speed as before pausing
    timer_->start(currentSpeed_);
}

void RendererWidget::removeSelectedObstacle()
{
    if (selectedObstacle_ && arena_)
    {
        arena_->removeSelectedObstacle(); // Call the removeSelectedObstacle function from the Arena class
        selectedObstacle_ = nullptr;
        update(); // Update to reflect the removal
    }
}

void RendererWidget::removeSelectedRobot()
{
    if (activeRobot_ && arena_)
    {
        arena_->removeSelectedRobot(); // Call the removeSelectedObstacle function from the Arena class
        activeRobot_ = nullptr;
        update(); // Update to reflect the removal
    }
}

void RendererWidget::updateArena()
{
    if (arena_ != nullptr)
    {
        // Store the robots in a vector
        std::vector<Robot> &robots = arena_->getRobots();

        // Iterate over each robot and update its position based on orientation
        for (size_t i = 0; i < robots.size(); ++i)
        {
            Robot &robot = robots[i];
            double velocity = 5.0; // Initial velocity for each robot
            double angle = robot.getAngle();
            if (robot.isMovingForward())
            {
                // Check for collisions between proximity sensors and obstacles
                ProximitySensor &sensor = proximitySensors_[i];

                // Controlled robot should stop moving when detecting collisions
                if (&robot == activeRobot_ && sensor.detectCollision(robot, arena_->getObstacles(), robots, arena_))
                {
                    robot.setMovingForward(false);
                }

                // Autonomous robots should dodge the collision
                if (robot.isMovingForward() && sensor.detectCollision(robot, arena_->getObstacles(), robots, arena_))
                {
                    if (robot.getDirectionOfRotation())
                        angle = angle * (-1);

                    if (angle < 10.0)
                    {
                        velocity = 0.5;
                    }
                    else
                    {
                        velocity = 1.0;
                    }

                    robot.setOrientation(robot.getOrientation() + angle * M_PI / 180);
                }

                // Calculate the change in position based on velocity and orientation
                double deltaX = velocity * cos(robot.getOrientation());
                double deltaY = velocity * sin(robot.getOrientation());
                deltaY = -deltaY; // Fix the rotation

                // Update the robot's position
                robot.setX(robot.getX() + deltaX);
                robot.setY(robot.getY() + deltaY);
            }
        }

        // Trigger a redraw to update the visualization
        update();
    }
}

void RendererWidget::initializeRobots()
{
    if (arena_ != nullptr)
    {
        std::vector<Robot> &robots = arena_->getRobots();
        for (Robot &robot : robots)
        {
            robot.setMovingForward(true);
            proximitySensors_.push_back(ProximitySensor(robot));
        }
    }
}

void RendererWidget::setAddRobotMode(bool enabled)
{
    addRobotMode_ = enabled;
}

void RendererWidget::handleAddRobotRequest(const QPointF &position, double orientation, double radius, double detectionLength, double angle, bool rotationDirection)
{
    if (arena_ != nullptr)
    {
        // Check if the clicked position is not inside any obstacles
        bool insideObstacle = false;
        for (Obstacle &obstacle : arena_->getObstacles())
        {
            if (obstacle.containsPoint(position.x(), position.y()))
            {
                insideObstacle = true;
                break;
            }
        }
        // Ensure the position is within the arena bounds and not inside an obstacle
        if (position.x() >= 0 && position.x() < arenaWidth_ && position.y() >= 0 && position.y() < arenaHeight_ && !insideObstacle)
        {
            // Add a new robot at the clicked position
            arena_->addRobot(Robot(position.x(), position.y(), orientation, radius, detectionLength, angle, rotationDirection));

            // Initialize the robot and update the visualization
            initializeRobots();
            update();
        }
    }
}

Robot *RendererWidget::getActiveRobot() const
{
    return activeRobot_;
}

void RendererWidget::stopRobotMovement()
{
    if (activeRobot_)
    {
        activeRobot_->setMovingForward(false); // Stop the active robot
        update();                              // Trigger a redraw
    }
}

void RendererWidget::resumeRobotMovement()
{
    if (activeRobot_ == nullptr)
    {
        return;
    }

    // Check for collisions before resuming movement
    std::vector<Robot> &robots = arena_->getRobots();
    bool collisionDetected = false;
    for (size_t i = 0; i < robots.size(); ++i)
    {
        Robot &robot = robots[i];
        ProximitySensor &sensor = proximitySensors_[i];
        if (&robot == activeRobot_ && sensor.detectCollision(robot, arena_->getObstacles(), robots, arena_))
        {
            collisionDetected = true;
            break;
        }
    }

    // If no collision is detected, resume the robot's movement
    if (!collisionDetected)
    {
        activeRobot_->setMovingForward(true);
    }

    // Trigger a redraw
    update();
}
