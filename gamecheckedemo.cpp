#include "gamecheckedemo.h"
#include <iostream>

GameCheckDemo::GameCheckDemo()
{
    // Detect hardware information
    hardwareInfo.detectHardware();
}

void GameCheckDemo::runDemo()
{
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "   GAME REQUIREMENTS CHECKER - DEMONSTRATION" << std::endl;
    std::cout << std::string(60, '=') << "\n" << std::endl;

    // Run demonstrations
    demonstrateHardwareDetection();
    demonstrateGameDatabase();
    demonstrateCompatibilityCheck();
    demonstrateMultipleGames();

    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "   DEMONSTRATION COMPLETE" << std::endl;
    std::cout << std::string(60, '=') << "\n" << std::endl;
}

void GameCheckDemo::demonstrateHardwareDetection()
{
    printSeparator("SYSTEM HARDWARE DETECTION");

    std::cout << "\n=== DETECTED HARDWARE ===" << std::endl;
    std::cout << "CPU: " << hardwareInfo.getCpuDescription().toStdString() << std::endl;
    std::cout << "GPU: " << hardwareInfo.getGpuDescription().toStdString() << std::endl;
    std::cout << "RAM: " << hardwareInfo.getRamDescription().toStdString() << std::endl;
    std::cout << "Disk: " << hardwareInfo.getDiskDescription().toStdString() << std::endl;
    std::cout << std::endl;
}

void GameCheckDemo::demonstrateGameDatabase()
{
    printSeparator("GAME DATABASE");

    auto& database = GameDatabase::getInstance();
    database.initializeDefaultGames();

    std::cout << "\nTotal games in database: " << database.getGameCount() << std::endl;
    std::cout << "\nAvailable games:" << std::endl;

    const auto& games = database.getAllGames();
    for (const auto& pair : games) {
        std::cout << "  - " << pair.second->getTitle().toStdString() << std::endl;
    }
    std::cout << std::endl;
}

void GameCheckDemo::demonstrateCompatibilityCheck()
{
    printSeparator("SINGLE GAME COMPATIBILITY CHECK");

    auto& database = GameDatabase::getInstance();
    RequirementChecker checker(hardwareInfo);

    // Check a specific game
    QString testGame = "Cyberpunk 2077";
    std::cout << "\nChecking: " << testGame.toStdString() << std::endl;

    auto result = checker.checkGameRequirements(testGame);

    std::cout << "\n" << result.getDetailedReport().toStdString() << std::endl;
}

void GameCheckDemo::demonstrateMultipleGames()
{
    printSeparator("CHECKING ALL GAMES");

    auto& database = GameDatabase::getInstance();
    RequirementChecker checker(hardwareInfo);

    std::cout << "\nRunning compatibility check for all games...\n" << std::endl;

    for (const auto& gameName : testGames) {
        auto result = checker.checkGameRequirements(gameName);

        std::cout << "Game: " << result.getGameTitle().toStdString() << std::endl;
        std::cout << "Status: " << result.getStatusString().toStdString() << std::endl;

        if (result.hasIssues()) {
            std::cout << "Issues found:" << std::endl;

            const auto& minimumMismatches = result.getMinimumMismatches();
            if (!minimumMismatches.empty()) {
                std::cout << "  [MINIMUM REQUIREMENTS NOT MET]" << std::endl;
                for (const auto& mismatch : minimumMismatches) {
                    std::cout << "    - " << mismatch.getDescription().toStdString() << std::endl;
                }
            }

            const auto& recommendedMismatches = result.getRecommendedMismatches();
            if (!recommendedMismatches.empty()) {
                std::cout << "  [RECOMMENDED REQUIREMENTS NOT MET]" << std::endl;
                for (const auto& mismatch : recommendedMismatches) {
                    std::cout << "    - " << mismatch.getDescription().toStdString() << std::endl;
                }
            }
        } else {
            std::cout << "No issues - all requirements met!" << std::endl;
        }

        std::cout << std::endl;
    }
}

void GameCheckDemo::printSeparator(const QString& title)
{
    if (title.isEmpty()) {
        std::cout << "\n" << std::string(60, '-') << "\n" << std::endl;
    } else {
        std::cout << "\n" << std::string(60, '-') << std::endl;
        std::cout << title.toStdString() << std::endl;
        std::cout << std::string(60, '-') << "\n" << std::endl;
    }
}
