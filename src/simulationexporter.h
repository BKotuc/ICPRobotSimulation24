/**
 * @file simulationexporter.h
 * @author Branislav Kotuc
 * @brief Contains the implementation of the SimulationExporter class,
 *        which provides functionality to export and import simulation data to and from JSON format.
 * @date 2024-04-18
 */

#ifndef SIMULATIONEXPORTER_H
#define SIMULATIONEXPORTER_H

#include "arena.h"
#include <QString>
#include "qjsonarray.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QDir>
#include <iostream>

class SimulationExporter
{
public:
    /**
     * @brief Exports the simulation data to a JSON file.
     *
     * This method exports the arena size, obstacle parameters, and robot parameters to a JSON file.
     *
     * @author Branislav Kotuc
     * @param directory The directory where the JSON file will be saved.
     * @param filename The name of the JSON file.
     * @param arena A pointer to the Arena object containing the simulation data.
     * @return true if the export operation is successful, false otherwise.
     */
    bool exportToJson(const QString &directory, const QString &filename, Arena *arena);

    /**
     * @brief Imports simulation data from a JSON file.
     *
     * This method imports the arena size, obstacle parameters, and robot parameters from a JSON file.
     *
     * @author Branislav Kotuc
     * @param filePath The path to the JSON file.
     * @param arena A pointer to the Arena object where the imported simulation data will be stored.
     * @param arenaWidth The width of the arena.
     * @param arenaHeight The height of the arena.
     * @return true if the import operation is successful, false otherwise.
     */
    bool importFromJson(const QString &filePath, Arena *arena, int &arenaWidth, int &arenaHeight);
};

#endif // SIMULATIONEXPORTER_H
