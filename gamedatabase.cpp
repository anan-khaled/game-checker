#include "gamedatabase.h"

GameDatabase& GameDatabase::getInstance()
{
    static GameDatabase instance;
    return instance;
}

void GameDatabase::addGame(const std::shared_ptr<GameEntry>& game)
{
    if (game) {
        games[game->getTitle()] = game;
    }
}

std::shared_ptr<GameEntry> GameDatabase::findGameByTitle(const QString& title) const
{
    auto it = games.find(title);
    
    if (it != games.end()) {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<GameEntry> GameDatabase::findGameByTitleCI(const QString& title) const
{
    QString lowerTitle = title.toLower();
    for (const auto& pair : games) {
        if (pair.first.toLower() == lowerTitle) {
            return pair.second;
        }
    }
    return nullptr;
}

void GameDatabase::initializeDefaultGames()
{
    // Clear existing games
    games.clear();

    // ============ CYBERPUNK 2077 ============
    {
        auto game = std::make_shared<GameEntry>("Cyberpunk 2077");
        
        // Minimum Requirements
        game->getRequirements().minimumRequirements.cpuModel = "Intel Core i5-7600K / AMD Ryzen 5 1600";
        game->getRequirements().minimumRequirements.minCores = 4;
        game->getRequirements().minimumRequirements.minThreads = 4;
        game->getRequirements().minimumRequirements.minRam = 8192;
        game->getRequirements().minimumRequirements.minVram = 3072;
        game->getRequirements().minimumRequirements.minDiskSpace = 160000;
        game->getRequirements().minimumRequirements.gpuModel = "NVIDIA GeForce GTX 1060 / AMD Radeon RX 580";
        
        // Recommended Requirements
        game->getRequirements().recommendedRequirements.cpuModel = "Intel Core i7-10700K / AMD Ryzen 5 3600";
        game->getRequirements().recommendedRequirements.minCores = 8;
        game->getRequirements().recommendedRequirements.minThreads = 16;
        game->getRequirements().recommendedRequirements.minRam = 20480;
        game->getRequirements().recommendedRequirements.minVram = 8192;
        game->getRequirements().recommendedRequirements.minDiskSpace = 160000;
        game->getRequirements().recommendedRequirements.gpuModel = "NVIDIA GeForce RTX 2080 Ti / AMD Radeon RX 5700 XT";
        
        addGame(game);
    }

    // ============ RESIDENT EVIL 2 REMAKE ============
    {
        auto game = std::make_shared<GameEntry>("Resident Evil 2 Remake");
        
        // Minimum Requirements
        game->getRequirements().minimumRequirements.cpuModel = "Intel Core i5-7000 / AMD Ryzen 5 1500X";
        game->getRequirements().minimumRequirements.minCores = 4;
        game->getRequirements().minimumRequirements.minThreads = 4;
        game->getRequirements().minimumRequirements.minRam = 8192;
        game->getRequirements().minimumRequirements.minVram = 2048;
        game->getRequirements().minimumRequirements.minDiskSpace = 65000;
        game->getRequirements().minimumRequirements.gpuModel = "NVIDIA GeForce GTX 960 / AMD Radeon RX 470";
        
        // Recommended Requirements
        game->getRequirements().recommendedRequirements.cpuModel = "Intel Core i7-8700K / AMD Ryzen 5 2700X";
        game->getRequirements().recommendedRequirements.minCores = 6;
        game->getRequirements().recommendedRequirements.minThreads = 12;
        game->getRequirements().recommendedRequirements.minRam = 16384;
        game->getRequirements().recommendedRequirements.minVram = 6144;
        game->getRequirements().recommendedRequirements.minDiskSpace = 65000;
        game->getRequirements().recommendedRequirements.gpuModel = "NVIDIA GeForce RTX 2070 / AMD Radeon RX Vega 56";
        
        addGame(game);
    }

    // ============ RESIDENT EVIL 3 REMAKE ============
    {
        auto game = std::make_shared<GameEntry>("Resident Evil 3 Remake");
        
        // Minimum Requirements
        game->getRequirements().minimumRequirements.cpuModel = "Intel Core i5-7000 / AMD Ryzen 5 1500X";
        game->getRequirements().minimumRequirements.minCores = 4;
        game->getRequirements().minimumRequirements.minThreads = 4;
        game->getRequirements().minimumRequirements.minRam = 8192;
        game->getRequirements().minimumRequirements.minVram = 2048;
        game->getRequirements().minimumRequirements.minDiskSpace = 100000;
        game->getRequirements().minimumRequirements.gpuModel = "NVIDIA GeForce GTX 960 / AMD Radeon RX 470";
        
        // Recommended Requirements
        game->getRequirements().recommendedRequirements.cpuModel = "Intel Core i7-8700K / AMD Ryzen 5 2700X";
        game->getRequirements().recommendedRequirements.minCores = 6;
        game->getRequirements().recommendedRequirements.minThreads = 12;
        game->getRequirements().recommendedRequirements.minRam = 16384;
        game->getRequirements().recommendedRequirements.minVram = 6144;
        game->getRequirements().recommendedRequirements.minDiskSpace = 100000;
        game->getRequirements().recommendedRequirements.gpuModel = "NVIDIA GeForce RTX 2070 / AMD Radeon RX Vega 56";
        
        addGame(game);
    }

    // ============ RESIDENT EVIL 4 REMAKE ============
    {
        auto game = std::make_shared<GameEntry>("Resident Evil 4 Remake");
        
        // Minimum Requirements
        game->getRequirements().minimumRequirements.cpuModel = "Intel Core i7-10700 / AMD Ryzen 5 3600";
        game->getRequirements().minimumRequirements.minCores = 6;
        game->getRequirements().minimumRequirements.minThreads = 12;
        game->getRequirements().minimumRequirements.minRam = 16384;
        game->getRequirements().minimumRequirements.minVram = 4096;
        game->getRequirements().minimumRequirements.minDiskSpace = 140000;
        game->getRequirements().minimumRequirements.gpuModel = "NVIDIA GeForce RTX 2060 / AMD Radeon RX 5700";
        
        // Recommended Requirements
        game->getRequirements().recommendedRequirements.cpuModel = "Intel Core i9-10900K / AMD Ryzen 9 3900X";
        game->getRequirements().recommendedRequirements.minCores = 10;
        game->getRequirements().recommendedRequirements.minThreads = 20;
        game->getRequirements().recommendedRequirements.minRam = 32768;
        game->getRequirements().recommendedRequirements.minVram = 10240;
        game->getRequirements().recommendedRequirements.minDiskSpace = 140000;
        game->getRequirements().recommendedRequirements.gpuModel = "NVIDIA GeForce RTX 3080 / AMD Radeon RX 6800 XT";
        
        addGame(game);
    }

    // ============ THE ELDER SCROLLS V: SKYRIM ============
    {
        auto game = std::make_shared<GameEntry>("The Elder Scrolls V: Skyrim");
        
        // Minimum Requirements
        game->getRequirements().minimumRequirements.cpuModel = "Intel Core i5-750 / AMD Phenom II X4";
        game->getRequirements().minimumRequirements.minCores = 2;
        game->getRequirements().minimumRequirements.minThreads = 2;
        game->getRequirements().minimumRequirements.minRam = 4096;
        game->getRequirements().minimumRequirements.minVram = 512;
        game->getRequirements().minimumRequirements.minDiskSpace = 20000;
        game->getRequirements().minimumRequirements.gpuModel = "NVIDIA GeForce 8600 / AMD Radeon HD 4650";
        
        // Recommended Requirements
        game->getRequirements().recommendedRequirements.cpuModel = "Intel Core i7-970 / AMD FX-8350";
        game->getRequirements().recommendedRequirements.minCores = 4;
        game->getRequirements().recommendedRequirements.minThreads = 8;
        game->getRequirements().recommendedRequirements.minRam = 8192;
        game->getRequirements().recommendedRequirements.minVram = 2048;
        game->getRequirements().recommendedRequirements.minDiskSpace = 20000;
        game->getRequirements().recommendedRequirements.gpuModel = "NVIDIA GeForce GTX 570 / AMD Radeon HD 5970";
        
        addGame(game);
    }

    // ============ WHERE WINDS MEET ============
    {
        auto game = std::make_shared<GameEntry>("Where Winds Meet");
        
        // Minimum Requirements
        game->getRequirements().minimumRequirements.cpuModel = "Intel Core i5-8400 / AMD Ryzen 5 2600";
        game->getRequirements().minimumRequirements.minCores = 6;
        game->getRequirements().minimumRequirements.minThreads = 6;
        game->getRequirements().minimumRequirements.minRam = 12288;
        game->getRequirements().minimumRequirements.minVram = 4096;
        game->getRequirements().minimumRequirements.minDiskSpace = 120000;
        game->getRequirements().minimumRequirements.gpuModel = "NVIDIA GeForce GTX 1070 / AMD Radeon RX Vega 56";
        
        // Recommended Requirements
        game->getRequirements().recommendedRequirements.cpuModel = "Intel Core i7-10700K / AMD Ryzen 5 3600X";
        game->getRequirements().recommendedRequirements.minCores = 8;
        game->getRequirements().recommendedRequirements.minThreads = 16;
        game->getRequirements().recommendedRequirements.minRam = 32768;
        game->getRequirements().recommendedRequirements.minVram = 10240;
        game->getRequirements().recommendedRequirements.minDiskSpace = 120000;
        game->getRequirements().recommendedRequirements.gpuModel = "NVIDIA GeForce RTX 3070 / AMD Radeon RX 6700 XT";
        
        addGame(game);
    }

    // ============ ELDEN RING ============
    {
        auto game = std::make_shared<GameEntry>("Elden Ring");
        
        // Minimum Requirements
        game->getRequirements().minimumRequirements.cpuModel = "Intel Core i5-8400 / AMD Ryzen 5 2600";
        game->getRequirements().minimumRequirements.minCores = 6;
        game->getRequirements().minimumRequirements.minThreads = 6;
        game->getRequirements().minimumRequirements.minRam = 12288;
        game->getRequirements().minimumRequirements.minVram = 2048;
        game->getRequirements().minimumRequirements.minDiskSpace = 61000;
        game->getRequirements().minimumRequirements.gpuModel = "NVIDIA GeForce GTX 1060 / AMD Radeon RX 580";
        
        // Recommended Requirements
        game->getRequirements().recommendedRequirements.cpuModel = "Intel Core i7-10700K / AMD Ryzen 5 3600X";
        game->getRequirements().recommendedRequirements.minCores = 8;
        game->getRequirements().recommendedRequirements.minThreads = 16;
        game->getRequirements().recommendedRequirements.minRam = 16384;
        game->getRequirements().recommendedRequirements.minVram = 8192;
        game->getRequirements().recommendedRequirements.minDiskSpace = 61000;
        game->getRequirements().recommendedRequirements.gpuModel = "NVIDIA GeForce RTX 2080 TI / AMD Radeon RX 5700 XT";
        
        addGame(game);
    }

    // ============ THE LAST OF US PART I ============
    {
        auto game = std::make_shared<GameEntry>("The Last of Us Part I");
        
        // Minimum Requirements
        game->getRequirements().minimumRequirements.cpuModel = "Intel Core i5-9400 / AMD Ryzen 5 2600";
        game->getRequirements().minimumRequirements.minCores = 6;
        game->getRequirements().minimumRequirements.minThreads = 6;
        game->getRequirements().minimumRequirements.minRam = 16384;
        game->getRequirements().minimumRequirements.minVram = 4096;
        game->getRequirements().minimumRequirements.minDiskSpace = 130000;
        game->getRequirements().minimumRequirements.gpuModel = "NVIDIA GeForce GTX 1660 / AMD Radeon RX 5600 XT";
        
        // Recommended Requirements
        game->getRequirements().recommendedRequirements.cpuModel = "Intel Core i7-10700K / AMD Ryzen 5 5600X";
        game->getRequirements().recommendedRequirements.minCores = 8;
        game->getRequirements().recommendedRequirements.minThreads = 16;
        game->getRequirements().recommendedRequirements.minRam = 32768;
        game->getRequirements().recommendedRequirements.minVram = 12288;
        game->getRequirements().recommendedRequirements.minDiskSpace = 130000;
        game->getRequirements().recommendedRequirements.gpuModel = "NVIDIA GeForce RTX 3080 Ti / AMD Radeon RX 6900 XT";
        
        addGame(game);
    }

    // ============ THE LAST OF US PART II ============
    {
        auto game = std::make_shared<GameEntry>("The Last of Us Part II");
        
        // Minimum Requirements
        game->getRequirements().minimumRequirements.cpuModel = "Intel Core i5-9400 / AMD Ryzen 5 2600";
        game->getRequirements().minimumRequirements.minCores = 6;
        game->getRequirements().minimumRequirements.minThreads = 6;
        game->getRequirements().minimumRequirements.minRam = 16384;
        game->getRequirements().minimumRequirements.minVram = 4096;
        game->getRequirements().minimumRequirements.minDiskSpace = 150000;
        game->getRequirements().minimumRequirements.gpuModel = "NVIDIA GeForce GTX 1660 / AMD Radeon RX 5600 XT";
        
        // Recommended Requirements
        game->getRequirements().recommendedRequirements.cpuModel = "Intel Core i7-10700K / AMD Ryzen 5 5600X";
        game->getRequirements().recommendedRequirements.minCores = 8;
        game->getRequirements().recommendedRequirements.minThreads = 16;
        game->getRequirements().recommendedRequirements.minRam = 32768;
        game->getRequirements().recommendedRequirements.minVram = 12288;
        game->getRequirements().recommendedRequirements.minDiskSpace = 150000;
        game->getRequirements().recommendedRequirements.gpuModel = "NVIDIA GeForce RTX 3080 Ti / AMD Radeon RX 6900 XT";
        
        addGame(game);
    }
}
