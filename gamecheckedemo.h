#ifndef GAMECHECKEDEMO_H
#define GAMECHECKEDEMO_H

#include <QString>
#include <vector>
#include "hardwareinfo.h"
#include "gamedatabase.h"
#include "requirementchecker.h"

/**
 * @class GameCheckDemo
 * @brief Demonstration class showing how to use the game requirements checker system
 *
 * This class provides example usage of the backend system without requiring a full GUI.
 * It can be used for testing and demonstrating the compatibility checking functionality.
 */
class GameCheckDemo
{
public:
    GameCheckDemo();
    ~GameCheckDemo() = default;

    // Main demo method
    void runDemo();

    // Individual demo methods
    void demonstrateHardwareDetection();
    void demonstrateGameDatabase();
    void demonstrateCompatibilityCheck();
    void demonstrateMultipleGames();

    // Utility
    void printSeparator(const QString& title = "");

private:
    HardwareInfo hardwareInfo;
    std::vector<QString> testGames = {
        "Cyberpunk 2077",
        "Resident Evil 2 Remake",
        "Resident Evil 3 Remake",
        "Resident Evil 4 Remake",
        "The Elder Scrolls V: Skyrim",
        "Where Winds Meet",
        "Elden Ring",
        "The Last of Us Part I",
        "The Last of Us Part II"
    };
};

#endif // GAMECHECKEDEMO_H
