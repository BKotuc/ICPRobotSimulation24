/**
 * @file simulationexporter.cpp
 * @author Branislav Kotuc
 * @brief Contains the implementation of the SimulationExporter class,
 *        which provides functionality to export and import simulation data to and from JSON format.
 * @date 2024-04-18
 */

#include "simulationexporter.h"

bool SimulationExporter::exportToJson(const QString &directory, const QString &filename, Arena *arena)
{
    // Create a JSON object to store simulation data
    QJsonObject jsonObject;

    // Add arena size to JSON object
    QJsonObject arenaSizeObject;
    arenaSizeObject["width"] = arena->getWidth();
    arenaSizeObject["height"] = arena->getHeight();
    jsonObject["arenaSize"] = arenaSizeObject;

    // Add obstacle parameters to JSON object
    QJsonArray obstacleArray;
    for (const Obstacle &obstacle : arena->getObstacles())
    {
        QJsonObject obstacleObject;
        obstacleObject["x"] = obstacle.getX();
        obstacleObject["y"] = obstacle.getY();
        obstacleObject["width"] = obstacle.getWidth();
        obstacleObject["height"] = obstacle.getHeight();
        obstacleArray.append(obstacleObject);
    }
    jsonObject["obstacles"] = obstacleArray;

    // Add robot parameters to JSON object
    QJsonArray robotArray;
    for (const Robot &robot : arena->getRobots())
    {
        QJsonObject robotObject;
        robotObject["x"] = robot.getX();
        robotObject["y"] = robot.getY();
        robotObject["orientation"] = robot.getOrientation();
        robotObject["radius"] = robot.getRadius();
        robotObject["detectionLength"] = robot.getDetectionLength();
        robotObject["angle"] = robot.getAngle();
        robotObject["rotationDirection"] = robot.getDirectionOfRotation();
        robotArray.append(robotObject);
    }
    jsonObject["robots"] = robotArray;

    // Construct the file path including the specified directory and filename
    QString filePath = QDir(directory).filePath(filename);

    // Write JSON object to file
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly))
    {
        std::cout << "Failed to open file for writing: " << qPrintable(file.errorString()) << std::endl;
        return false;
    }

    QJsonDocument jsonDoc(jsonObject);
    file.write(jsonDoc.toJson());
    file.close();

    return true;
}

bool SimulationExporter::importFromJson(const QString &filePath, Arena *arena, int &arenaWidth, int &arenaHeight)
{
    // Open the JSON file
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
    {
        std::cout << "Failed to open file for reading" << std::endl;
        return false;
    }

    // Read the JSON document from the file
    QByteArray jsonData = file.readAll();
    file.close();

    // Parse the JSON document
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
    if (jsonDoc.isNull())
    {
        std::cout << "Failed to parse JSON document" << std::endl;
        return false;
    }

    // Extract arena size
    QJsonObject jsonObject = jsonDoc.object();
    QJsonObject arenaSizeObject = jsonObject["arenaSize"].toObject();
    arenaWidth = arenaSizeObject["width"].toInt();
    arenaHeight = arenaSizeObject["height"].toInt();

    // Create the arena with the extracted size
    *arena = Arena(arenaWidth, arenaHeight);

    // Extract obstacle data
    QJsonArray obstacleArray = jsonObject["obstacles"].toArray();
    for (const QJsonValue &obstacleValue : obstacleArray)
    {
        QJsonObject obstacleObject = obstacleValue.toObject();
        int x = obstacleObject["x"].toInt();
        int y = obstacleObject["y"].toInt();
        int width = obstacleObject["width"].toInt();
        int height = obstacleObject["height"].toInt();
        arena->addObstacle(Obstacle(x, y, width, height));
    }

    // Extract robot data
    QJsonArray robotArray = jsonObject["robots"].toArray();
    for (const QJsonValue &robotValue : robotArray)
    {
        QJsonObject robotObject = robotValue.toObject();
        double x = robotObject["x"].toDouble();
        double y = robotObject["y"].toDouble();
        double orientation = robotObject["orientation"].toDouble();
        double radius = robotObject["radius"].toDouble();
        double detectionLength = robotObject["detectionLength"].toDouble();
        double angle = robotObject["angle"].toDouble();
        bool rotationDirection = robotObject["rotationDirection"].toBool();
        arena->addRobot(Robot(x, y, orientation, radius, detectionLength, angle, rotationDirection));
    }

    return true;
}
