/**
 * @file main.cpp
 * @author Patrik Frustok, Branislav Kotuc
 * @brief This file contains the main function for the Robot Simulation application.
 *        It creates the main window, initializes the simulation environment, and
 *        connects various UI elements to their respective functionalities.
 * @date 2024-04-18
 */

#include "rendererwidget.h"
#include "arena.h"
#include "simulationexporter.h"
#include "robotjoystick.h"
#include <QApplication>
#include <QMainWindow>
#include "qboxlayout.h"
#include <QSlider>
#include <QLabel>
#include <QPushButton>
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <iostream>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow mainWindow;
    mainWindow.setWindowTitle("Robot Simulation");

    int arenaWidth = 1;
    int arenaHeight = 1;
    bool simulationPaused = false;
    QString loadedFilePath;
    Arena arena(arenaWidth, arenaHeight);

    // Instance of the RendererWidget class
    RendererWidget *rendererWidget = new RendererWidget(&mainWindow, arenaWidth, arenaHeight);

    // Button for importing JSON data
    QPushButton *importButton = new QPushButton("Import JSON");
    importButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to import the JSON simulation data
    QObject::connect(importButton, &QPushButton::clicked, &mainWindow, [&arena, &rendererWidget, &arenaHeight, &arenaWidth, &mainWindow, &loadedFilePath]()
                     {
        QString filePath = QFileDialog::getOpenFileName(nullptr, "Import JSON", "", "JSON Files (*.json)");
        if (!filePath.isEmpty()) {
            SimulationExporter importer;
            int importedWidth, importedHeight;
            if (importer.importFromJson(filePath, &arena, importedWidth, importedHeight)) {
                arenaWidth = importedWidth; // Update the arena width
                arenaHeight = importedHeight; // Update the arena height
                rendererWidget->setArena(&arena, arenaWidth, arenaHeight);
                rendererWidget->initializeRobots();
                rendererWidget->setFocus();
                rendererWidget->update();

                // Store the loaded JSON file path
                loadedFilePath = filePath;

                // Adjust the size of the control layout
                QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(mainWindow.centralWidget()->layout());
                if (layout) {
                    layout->invalidate();
                    layout->activate();
                }
                mainWindow.adjustSize();
                std::cout << "JSON simulation file loaded successfully!" << std::endl;

            } else {
                std::cout << "Failed to import simulation data from JSON file" << std::endl;
            }
        } });

    // Button for reloading the simulation from the loaded JSON file
    QPushButton *reloadButton = new QPushButton("Reload Simulation");
    reloadButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to reload the simulation from the loaded JSON file
    QObject::connect(reloadButton, &QPushButton::clicked, &mainWindow, [&arena, &rendererWidget, &arenaHeight, &arenaWidth, &mainWindow, &loadedFilePath]()
                     {
                         if (!loadedFilePath.isEmpty()) {
                             SimulationExporter importer;
                             int importedWidth, importedHeight;
                             if (importer.importFromJson(loadedFilePath, &arena, importedWidth, importedHeight)) {
                                 arenaWidth = importedWidth; // Update the arena width
                                 arenaHeight = importedHeight; // Update the arena height
                                 rendererWidget->setArena(&arena, arenaWidth, arenaHeight);
                                 rendererWidget->initializeRobots();
                                 rendererWidget->setFocus();
                                 rendererWidget->update();

                                 // Adjust the size of the control layout
                                 QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(mainWindow.centralWidget()->layout());
                                 if (layout) {
                                     layout->invalidate();
                                     layout->activate();
                                 }
                                 mainWindow.adjustSize();
                                 std::cout << "Simulation reloaded successfully!" << std::endl;

                             } else {
                                 std::cout << "Failed to reload simulation from JSON file" << std::endl;
                             }
                         } else {
                             std::cout << "No JSON file loaded yet. Please load a JSON file first." << std::endl;
                         } });

    // Button for exporting JSON data
    QPushButton *exportButton = new QPushButton("Export JSON");
    exportButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to export simulation data to JSON
    QObject::connect(exportButton, &QPushButton::clicked, &mainWindow, [&arena, &simulationPaused]()
                     {
        QString filePath = QFileDialog::getSaveFileName(nullptr, "Export JSON", "", "JSON Files (*.json)");
        if (!simulationPaused) {
            QMessageBox::warning(nullptr, "Export Error", "Please pause the simulation before exporting.");
            return;
        }

        if (!filePath.isEmpty()) {
            SimulationExporter exporter;
            if (exporter.exportToJson(QFileInfo(filePath).absolutePath(), QFileInfo(filePath).fileName(), &arena)) {
                std::cout << "Simulation data exported successfully!" << std::endl;
            } else {
                std::cout << "Failed to export simulation data" << std::endl;
            }
        } });

    // Button for setting arena width and height
    QPushButton *setArenaSizeButton = new QPushButton("Set Arena Size");
    setArenaSizeButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to set arena width and height
    QObject::connect(setArenaSizeButton, &QPushButton::clicked, &mainWindow, [&arena, &rendererWidget, &mainWindow]()
                     {
        bool ok;
        int newWidth = QInputDialog::getInt(nullptr, "Set Arena Width", "Enter new width:", arena.getWidth(), 1, 10000, 1, &ok);
        if (!ok) return; // Return if the user cancels the input

        int newHeight = QInputDialog::getInt(nullptr, "Set Arena Height", "Enter new height:", arena.getHeight(), 1, 10000, 1, &ok);
        if (!ok) return; // Return if the user cancels the input

        // Set the new arena size
        arena.setWidth(newWidth);
        arena.setHeight(newHeight);
        rendererWidget->setArena(&arena, newWidth, newHeight);
        rendererWidget->initializeRobots();
        rendererWidget->setFocus();
        rendererWidget->update();

        // Adjust the size of the layout
        QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(mainWindow.centralWidget()->layout());
        if (layout) {
            layout->invalidate();
            layout->activate();
        }

        mainWindow.adjustSize(); });

    // Button for adding robots
    QPushButton *addRobotButton = new QPushButton("Add Robot");
    addRobotButton->setCheckable(true); // Make the button toggleable
    addRobotButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to toggle "Add Robot" mode
    QObject::connect(addRobotButton, &QPushButton::toggled, &mainWindow, [&rendererWidget](bool checked)
                     {
                         rendererWidget->setAddRobotMode(checked); // Set the "Add Robot" mode in the visualization widget
                     });

    // Button for removing robots
    QPushButton *removeRobotButton = new QPushButton("Remove Robot");
    removeRobotButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to remove robot
    QObject::connect(removeRobotButton, &QPushButton::clicked, rendererWidget, &RendererWidget::removeSelectedRobot);

    // Button for adding obstacle
    QPushButton *addObstacleButton = new QPushButton("Add Obstacle");
    addObstacleButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to add obstacle
    QObject::connect(addObstacleButton, &QPushButton::clicked, &mainWindow, [&arena, &rendererWidget]()
                     {
        bool ok;
        // Get x coordinate of the obstacle from user input
        int x = QInputDialog::getInt(nullptr, "Add Obstacle", "X Coordinate:", 0, 0, 10000, 1, &ok);
        if (!ok) return; // Return if the user cancels the input

        // Get y coordinate of the obstacle from user input
        int y = QInputDialog::getInt(nullptr, "Add Obstacle", "Y Coordinate:", 0, 0, 10000, 1, &ok);
        if (!ok) return; // Return if the user cancels the input

        // Get width of the obstacle from user input
        int width = QInputDialog::getInt(nullptr, "Add Obstacle", "Width:", 50, 1, 10000, 1, &ok);
        if (!ok) return; // Return if the user cancels the input

        // Get height of the obstacle from user input
        int height = QInputDialog::getInt(nullptr, "Add Obstacle", "Height:", 50, 1, 10000, 1, &ok);
        if (!ok) return; // Return if the user cancels the input

        // Add the obstacle to the arena
        arena.addObstacle(Obstacle(x, y, width, height));

        // Update visualization
        rendererWidget->update(); });

    // Button for removing obstacle
    QPushButton *removeObstacleButton = new QPushButton("Remove Obstacle");
    removeObstacleButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to remove obstacle
    QObject::connect(removeObstacleButton, &QPushButton::clicked, rendererWidget, &RendererWidget::removeSelectedObstacle);

    // Button for pausing the simulation
    QPushButton *pauseButton = new QPushButton("Pause");
    pauseButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to pause/unpause simulation
    QObject::connect(pauseButton, &QPushButton::clicked, &mainWindow, [&simulationPaused, pauseButton, rendererWidget]()
                     {
        if (simulationPaused) {
            rendererWidget->resumeAutonomousMovement(); // Unpause simulation
            pauseButton->setText("Pause");
        } else {
            rendererWidget->stopAutonomousMovement(); // Pause simulation
            pauseButton->setText("Unpause");
        }

        simulationPaused = !simulationPaused; });

    // Slider for the simulation speed
    QSlider *speedSlider = new QSlider(Qt::Horizontal);
    speedSlider->setMinimum(0);
    speedSlider->setMaximum(25);
    speedSlider->setFocusPolicy(Qt::NoFocus);

    // Label for the slider
    QLabel *speedLabel = new QLabel("Simulation Speed:");

    // Connect slider valueChanged to update button text and set simulation speed
    QObject::connect(speedSlider, &QSlider::valueChanged, &mainWindow, [&simulationPaused, pauseButton, rendererWidget](int value)
                     {
                         if (simulationPaused)
                         {
                             pauseButton->setText("Pause");
                         }

                         simulationPaused = false;                  // Any movement of the slider will resume the simulation
                         rendererWidget->setSimulationSpeed(value); // Set simulation speed corresponding to the slider position
                     });

    // Stop robot button
    QPushButton *stopRobotButton = new QPushButton("Stop Robot");
    stopRobotButton->setFocusPolicy(Qt::NoFocus);

    // Connect the stop robot button
    QObject::connect(stopRobotButton, &QPushButton::clicked, rendererWidget, &RendererWidget::stopRobotMovement);

    // Resume robot button
    QPushButton *resumeRobotButton = new QPushButton("Resume Robot");
    resumeRobotButton->setFocusPolicy(Qt::NoFocus);

    // Connect the resume robot button
    QObject::connect(resumeRobotButton, &QPushButton::clicked, rendererWidget, &RendererWidget::resumeRobotMovement);

    // Instance of the RobotJoystick class
    RobotJoystick *joystick = new RobotJoystick(rendererWidget);

    // Connect the Joystick's orientationChanged signal to update the orientation of the active robot
    QObject::connect(joystick, &RobotJoystick::orientationChanged, rendererWidget, [&rendererWidget](double orientation)
                     {
        // Check if there is an active robot
        if (rendererWidget->getActiveRobot() != nullptr) {
            // Update the orientation of the active robot
            rendererWidget->getActiveRobot()->setOrientation(-orientation);
            rendererWidget->update();
        } });

    // Button for editing robot
    QPushButton *editRobotButton = new QPushButton("Edit Robot");
    editRobotButton->setFocusPolicy(Qt::NoFocus);

    // Connect button click to open dialog for editing robot
    QObject::connect(editRobotButton, &QPushButton::clicked, &mainWindow, [&rendererWidget]()
                     {
                         bool ok;
                         // Get the active robot from the rendererWidget
                         Robot* activeRobot = rendererWidget->getActiveRobot();
                         if (activeRobot) {
                             // Open a dialog to edit the robot's parameters
                             double newRadius = QInputDialog::getDouble(nullptr, "Edit Robot", "Enter new radius:", activeRobot->getRadius(), 0.1, 1000, 1, &ok);
                             if (ok) {
                                 double newDetectionLength = QInputDialog::getDouble(nullptr, "Edit Robot", "Enter sensor's detection length:", activeRobot->getDetectionLength(), 0.1, 1000, 1, &ok);
                                 if (ok) {
                                     double newAngle = QInputDialog::getDouble(nullptr, "Edit Robot", "Enter new angle:", activeRobot->getAngle(), 0.1, 360, 1, &ok);
                                     if (ok) {
                                         // Dropdown menu for direction of rotation
                                         QStringList items;
                                         items << "Clockwise" << "Counter-clockwise";
                                         QString currentDirection = activeRobot->getDirectionOfRotation() ? "Clockwise" : "Counter-clockwise";
                                         bool ok;
                                         QString item = QInputDialog::getItem(nullptr, "Edit Robot", "Select direction of rotation:", items, items.indexOf(currentDirection), false, &ok);
                                         if (ok && !item.isEmpty()) {
                                             bool newDirection = (item == "Clockwise");

                                             // Update the robot's parameters if the user clicked "OK"
                                             activeRobot->setRadius(newRadius);
                                             activeRobot->setDetectionLength(newDetectionLength);
                                             activeRobot->setAngle(newAngle);
                                             activeRobot->setDirectionOfRotation(newDirection);
                                             rendererWidget->update();
                                         }
                                     }
                                 }
                             }
                         } else {
                             // If there is no active robot, display a message
                             QMessageBox::warning(nullptr, "Edit Robot", "No active robot selected.");
                         } });

    // Layout for the obstacle buttons
    QVBoxLayout *obstacleLayout = new QVBoxLayout();
    obstacleLayout->addWidget(addObstacleButton);
    obstacleLayout->addWidget(removeObstacleButton);

    // Layout for the robot buttons
    QVBoxLayout *robotLayout = new QVBoxLayout();
    robotLayout->addWidget(addRobotButton);
    robotLayout->addWidget(removeRobotButton);
    robotLayout->addWidget(stopRobotButton);
    robotLayout->addWidget(resumeRobotButton);
    robotLayout->addWidget(editRobotButton);

    // Layout for the controls
    QHBoxLayout *controlLayout = new QHBoxLayout();
    controlLayout->addWidget(speedLabel);
    controlLayout->addWidget(speedSlider);
    controlLayout->addWidget(pauseButton);
    controlLayout->addLayout(obstacleLayout);
    controlLayout->addLayout(robotLayout);
    controlLayout->addWidget(joystick);

    QHBoxLayout *functionLayout = new QHBoxLayout();
    functionLayout->addWidget(setArenaSizeButton);
    functionLayout->addWidget(importButton);
    functionLayout->addWidget(exportButton);
    functionLayout->addWidget(reloadButton);

    // Layout for the main window
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addLayout(controlLayout);
    layout->addWidget(rendererWidget);
    layout->addLayout(functionLayout);

    // Widget to hold the main layout
    QWidget *centralWidget = new QWidget();
    centralWidget->setLayout(layout);

    // Set central widget of main window
    mainWindow.setCentralWidget(centralWidget);

    // Start the movement of the robots
    rendererWidget->startAutonomousMovement(80);

    mainWindow.show();
    return app.exec();
}
