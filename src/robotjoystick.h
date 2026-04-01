/**
 * @file robotjoystick.h
 * @author Branislav Kotuc
 * @brief This file contains the implementation of the RobotJoystick class, which provides
 *        a graphical user interface element for controlling orientation using mouse input.
 *        It allows the user to interactively set the orientation by dragging within the
 *        circular region of the joystick.
 * @date 2024-04-22
 */

#ifndef JOYSTICKWIDGET_H
#define JOYSTICKWIDGET_H

#include <QWidget>
#include "qevent.h"
#include <QPainter>
#include <QtMath>

class RobotJoystick : public QWidget
{
    Q_OBJECT
public:
    /**
     * @brief Constructor for the RobotJoystick object.
     *
     * @author Branislav Kotuc
     * @param parent The parent widget to which this joystick widget belongs.
     */
    explicit RobotJoystick(QWidget *parent = nullptr);

    /**
     * @brief Updates the position of the joystick based on the given position.
     *
     * This method calculates the new position of the joystick based on the given position,
     * ensuring that the joystick stays within the boundary of the circle. It also calculates
     * the orientation of the joystick based on its position relative to the center.
     *
     * @author Branislav Kotuc
     * @param pos The new position of the joystick.
     */
    void updateDragPosition(const QPointF &pos);

signals:
    /**
     * @brief Signal emitted when the orientation of the joystick changes.
     *
     * This signal is emitted when the orientation of the joystick changes as a result
     * of user interaction. The new orientation value is provided as a parameter.
     *
     * @author Branislav Kotuc
     * @param orientation The new orientation value, in radians.
     */
    void orientationChanged(double orientation);

protected:
    /**
     * @brief Handles mouse press events for the joystick widget.
     *
     * This method is called when a mouse button is pressed within the joystick widget.
     * If the left mouse button is pressed, it sets the dragging state to true and updates
     * the dragging position based on the event position. It then triggers an update of the
     * widget's appearance.
     *
     * @author Branislav Kotuc
     * @param event A QMouseEvent object representing the mouse press event.
     */
    void mousePressEvent(QMouseEvent *event) override;

    /**
     * @brief Handles mouse move events for the joystick widget.
     *
     * This method is called when the mouse is moved within the joystick widget.
     * If the widget is in a dragging state, it updates the dragging position based
     * on the event position and triggers an update of the widget's appearance.
     *
     * @author Branislav Kotuc
     * @param event A QMouseEvent object representing the mouse move event.
     */
    void mouseMoveEvent(QMouseEvent *event) override;

    /**
     * @brief Handles mouse release events for the joystick widget.
     *
     * This method is called when the left mouse button is released within the
     * joystick widget. It resets the dragging state and dragging position,
     * then triggers an update of the widget's appearance.
     *
     * @author Branislav Kotuc
     * @param event A QMouseEvent object representing the mouse release event.
     */
    void mouseReleaseEvent(QMouseEvent *event) override;

    /**
     * @brief Handles paint events for the joystick widget.
     *
     * This method is called whenever the joystick widget needs to be repainted,
     * such as when it becomes visible or when its appearance needs to be updated.
     * It draws the outline of the joystick and, if dragging, draws the orientation
     * line from the center to the dragging position.
     *
     * @author Branislav Kotuc
     * @param event A QPaintEvent object representing the paint event.
     */
    void paintEvent(QPaintEvent *event) override;

private:
    /**
     * @brief The center point of the joystick.
     *
     */
    QPointF center_;

    /**
     * @brief Flag indicating whether the joystick is currently being dragged.
     *
     */
    bool dragging_;

    /**
     * @brief The position of the joystick while being dragged.
     *
     */
    QPointF dragPos_;
};

#endif // JOYSTICKWIDGET_H
