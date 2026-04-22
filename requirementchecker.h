#ifndef REQUIREMENTCHECKER_H
#define REQUIREMENTCHECKER_H

#include <QString>
#include <vector>
#include "hardwareinfo.h"
#include "gameentry.h"

/**
 * @class ComponentMismatch
 * @brief Represents a hardware component that doesn't meet requirements
 */
class ComponentMismatch
{
public:
    enum class Component {
        CPU,
        GPU,
        RAM,
        VRAM,
        DISK_SPACE
    };

    ComponentMismatch(Component comp, const QString& systemVal, const QString& requiredVal)
        : component(comp), systemValue(systemVal), requiredValue(requiredVal) {}

    Component component;
    QString systemValue;
    QString requiredValue;

    QString getComponentName() const;
    QString getDescription() const;
};

/**
 * @class CompatibilityResult
 * @brief Encapsulates the result of checking game compatibility with system hardware
 */
class CompatibilityResult
{
public:
    enum class CompatibilityStatus {
        MEETS_RECOMMENDED,           // Meets both minimum and recommended
        MEETS_MINIMUM_NOT_RECOMMENDED, // Meets minimum but not recommended
        DOES_NOT_MEET_MINIMUM,       // Doesn't meet minimum
        GAME_NOT_FOUND               // Game not in database
    };

    CompatibilityResult();
    ~CompatibilityResult() = default;

    // Setters
    void setStatus(CompatibilityStatus status) { this->status = status; }
    void setGameTitle(const QString& title) { gameTitle = title; }
    void addMinimumMismatch(const ComponentMismatch& mismatch) { minimumMismatches.push_back(mismatch); }
    void addRecommendedMismatch(const ComponentMismatch& mismatch) { recommendedMismatches.push_back(mismatch); }

    // Getters
    CompatibilityStatus getStatus() const { return status; }
    const QString& getGameTitle() const { return gameTitle; }
    const std::vector<ComponentMismatch>& getMinimumMismatches() const { return minimumMismatches; }
    const std::vector<ComponentMismatch>& getRecommendedMismatches() const { return recommendedMismatches; }

    // Utility methods
    QString getStatusString() const;
    QString getSummary() const;
    QString getDetailedReport() const;
    bool hasIssues() const { return !minimumMismatches.empty() || !recommendedMismatches.empty(); }

private:
    CompatibilityStatus status;
    QString gameTitle;
    std::vector<ComponentMismatch> minimumMismatches;
    std::vector<ComponentMismatch> recommendedMismatches;
};

/**
 * @class RequirementChecker
 * @brief Checks if system hardware meets game requirements
 */
class RequirementChecker
{
public:
    RequirementChecker(const HardwareInfo& hardwareInfo);
    ~RequirementChecker() = default;

    // Main checking method
    CompatibilityResult checkGameRequirements(const QString& gameTitle);
    CompatibilityResult checkGameRequirements(const std::shared_ptr<GameEntry>& game);

private:
    const HardwareInfo& hardware;

    // Helper checking methods
    bool checkMinimumRequirements(const GameRequirements& requirements,
                                   std::vector<ComponentMismatch>& mismatches);
    bool checkRecommendedRequirements(const GameRequirements& requirements,
                                       std::vector<ComponentMismatch>& mismatches);

    // Component-specific checks
    bool checkCpu(const GameRequirementSet& requirements, std::vector<ComponentMismatch>& mismatches);
    bool checkGpu(const GameRequirementSet& requirements, std::vector<ComponentMismatch>& mismatches);
    bool checkRam(const GameRequirementSet& requirements, std::vector<ComponentMismatch>& mismatches);
    bool checkVram(const GameRequirementSet& requirements, std::vector<ComponentMismatch>& mismatches);
    bool checkDiskSpace(const GameRequirementSet& requirements, std::vector<ComponentMismatch>& mismatches);
};

#endif // REQUIREMENTCHECKER_H
