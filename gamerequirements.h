#ifndef GAMEREQUIREMENTS_H
#define GAMEREQUIREMENTS_H

#include <QString>

/**
 * @class GameRequirementSet
 * @brief Stores a set of game requirements (minimum or recommended)
 */
class GameRequirementSet
{
public:
    GameRequirementSet() = default;
    ~GameRequirementSet() = default;

    // Hardware specifications
    QString cpuModel;
    int minCores;
    int minThreads;
    
    long long minRam;              // in MB
    long long minVram;             // in MB
    long long minDiskSpace;        // in MB
    QString gpuModel;

    bool isValid() const {
        return !cpuModel.isEmpty() && minRam > 0 && minVram > 0;
    }
};

/**
 * @class GameRequirements
 * @brief Encapsulates minimum and recommended requirements for a game
 */
class GameRequirements
{
public:
    GameRequirements() = default;
    ~GameRequirements() = default;

    GameRequirementSet minimumRequirements;
    GameRequirementSet recommendedRequirements;

    QString getMinimumCpuDescription() const;
    QString getMinimumGpuDescription() const;
    QString getMinimumRamDescription() const;
    QString getMinimumDiskDescription() const;

    QString getRecommendedCpuDescription() const;
    QString getRecommendedGpuDescription() const;
    QString getRecommendedRamDescription() const;
    QString getRecommendedDiskDescription() const;
};

#endif // GAMEREQUIREMENTS_H
