/**
 * @file robotjoystick.cpp
 * @author Branislav Kotuc
 * @brief This file contains the implementation of the RobotJoystick class, which provides
 *        a graphical user interface element for controlling orientation using mouse input.
 *        It allows the user to interactively set the orientation by dragging within the
 *        circular region of the joystick.
 * @date 2024-04-22
 */

#include "robotjoystick.h"

RobotJoystick::RobotJoystick(QWidget *parent) : QWidget(parent), dragging_(false)
{
    setFixedSize(100, 100);                       // Set the fixed size of the joystick widget
    center_ = QPointF(width() / 2, height() / 2); // Initialize the center of the joystick
    dragPos_ = center_;                           // Initialize the dragging position to the center
}

void RobotJoystick::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw the outline of the joystick
    painter.setPen(QPen(Qt::black, 1.5));
    painter.drawEllipse(0, 0, width(), height());

    // Draw the orientation line if dragging
    if (dragging_)
    {
        // Calculate the direction from the center to the dragging position
        QPointF direction = dragPos_ - center_;
        // Ensure the line intersects with the circumference of the circle
        qreal distance = qSqrt(direction.x() * direction.x() + direction.y() * direction.y());
        if (distance > 0)
        {
            direction /= distance;                                  // Normalize the vector
            QPointF endPoint = center_ + direction * (width() / 2); // Calculate the endpoint on the circumference
            painter.drawLine(center_, endPoint);                    // Draw the line from the center to the circumference
        }
    }
    // Call the base class implementation
    QWidget::paintEvent(event);
}

void RobotJoystick::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        dragging_ = true;
        // Update the dragging position
        updateDragPosition(event->pos());
        update();
    }
    // Call the base class implementation
    QWidget::mousePressEvent(event);
}

void RobotJoystick::mouseMoveEvent(QMouseEvent *event)
{
    if (dragging_)
    {
        // Update the dragging position
        updateDragPosition(event->pos());
        update();
    }
    // Call the base class implementation
    QWidget::mouseMoveEvent(event);
}

void RobotJoystick::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        dragging_ = false;
        // Reset the dragging position to the center
        dragPos_ = center_;
        update();
    }
    // Call the base class implementation
    QWidget::mouseReleaseEvent(event);
}

void RobotJoystick::updateDragPosition(const QPointF &pos)
{
    // Calculate the distance from the center to the dragging position
    QPointF diff = pos - center_;
    qreal distance = qSqrt(diff.x() * diff.x() + diff.y() * diff.y());

    // Ensure the dragging position stays within the boundary of the circle
    if (distance <= width() / 2)
    {
        dragPos_ = pos;
    }
    else
    {
        // Calculate the point on the circumference of the circle
        QPointF direction = diff / distance;
        dragPos_ = center_ + direction * (width() / 2);
    }

    // Calculate the orientation based on the position of the dragging point relative to the center
    double orientation = atan2(dragPos_.y() - center_.y(), dragPos_.x() - center_.x());
    emit orientationChanged(orientation);
}