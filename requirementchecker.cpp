#include "requirementchecker.h"
#include "gamedatabase.h"

// ============ ComponentMismatch Implementation ============

QString ComponentMismatch::getComponentName() const
{
    switch (component) {
        case Component::CPU:
            return "CPU";
        case Component::GPU:
            return "GPU";
        case Component::RAM:
            return "System RAM";
        case Component::VRAM:
            return "Video RAM (VRAM)";
        case Component::DISK_SPACE:
            return "Disk Space";
        default:
            return "Unknown Component";
    }
}

QString ComponentMismatch::getDescription() const
{
    return QString("%1 - Your system: %2, Required: %3")
        .arg(getComponentName(), systemValue, requiredValue);
}

// ============ CompatibilityResult Implementation ============

CompatibilityResult::CompatibilityResult()
    : status(CompatibilityStatus::GAME_NOT_FOUND), gameTitle("")
{
}

QString CompatibilityResult::getStatusString() const
{
    switch (status) {
        case CompatibilityStatus::MEETS_RECOMMENDED:
            return "MEETS RECOMMENDED REQUIREMENTS";
        case CompatibilityStatus::MEETS_MINIMUM_NOT_RECOMMENDED:
            return "MEETS MINIMUM REQUIREMENTS (Lower Graphics Needed)";
        case CompatibilityStatus::DOES_NOT_MEET_MINIMUM:
            return "DOES NOT MEET MINIMUM REQUIREMENTS";
        case CompatibilityStatus::GAME_NOT_FOUND:
            return "GAME NOT FOUND IN DATABASE";
        default:
            return "UNKNOWN STATUS";
    }
}

QString CompatibilityResult::getSummary() const
{
    return QString("Game: %1\nStatus: %2")
        .arg(gameTitle, getStatusString());
}

QString CompatibilityResult::getDetailedReport() const
{
    QString report = QString("=== COMPATIBILITY REPORT ===\n");
    report += QString("Game: %1\n").arg(gameTitle);
    report += QString("Overall Status: %1\n\n").arg(getStatusString());

    if (status == CompatibilityStatus::GAME_NOT_FOUND) {
        report += "The game was not found in the database.";
        return report;
    }

    if (!minimumMismatches.empty()) {
        report += "--- MINIMUM REQUIREMENT ISSUES ---\n";
        for (const auto& mismatch : minimumMismatches) {
            report += mismatch.getDescription() + "\n";
        }
        report += "\n";
    } else {
        report += "✓ All minimum requirements are met!\n\n";
    }

    if (!recommendedMismatches.empty()) {
        report += "--- RECOMMENDED REQUIREMENT ISSUES ---\n";
        report += "(These components don't meet recommended specs. Lower graphics settings in-game)\n";
        for (const auto& mismatch : recommendedMismatches) {
            report += mismatch.getDescription() + "\n";
        }
    } else {
        report += "✓ All recommended requirements are met! (Best performance)\n";
    }

    return report;
}

// ============ RequirementChecker Implementation ============

RequirementChecker::RequirementChecker(const HardwareInfo& hardwareInfo)
    : hardware(hardwareInfo)
{
}

CompatibilityResult RequirementChecker::checkGameRequirements(const QString& gameTitle)
{
    auto& database = GameDatabase::getInstance();
    auto game = database.findGameByTitleCI(gameTitle);

    if (!game) {
        CompatibilityResult result;
        result.setStatus(CompatibilityResult::CompatibilityStatus::GAME_NOT_FOUND);
        result.setGameTitle(gameTitle);
        return result;
    }

    return checkGameRequirements(game);
}

CompatibilityResult RequirementChecker::checkGameRequirements(const std::shared_ptr<GameEntry>& game)
{
    CompatibilityResult result;
    result.setGameTitle(game->getTitle());

    std::vector<ComponentMismatch> minimumMismatches;
    std::vector<ComponentMismatch> recommendedMismatches;

    const auto& requirements = game->getRequirements();

    // Check minimum requirements
    bool meetsMinimum = checkMinimumRequirements(requirements, minimumMismatches);
    
    // Check recommended requirements
    bool meetsRecommended = checkRecommendedRequirements(requirements, recommendedMismatches);

    // Determine status
    CompatibilityResult::CompatibilityStatus status;
    if (!meetsMinimum) {
        status = CompatibilityResult::CompatibilityStatus::DOES_NOT_MEET_MINIMUM;
    } else if (meetsRecommended) {
        status = CompatibilityResult::CompatibilityStatus::MEETS_RECOMMENDED;
    } else {
        status = CompatibilityResult::CompatibilityStatus::MEETS_MINIMUM_NOT_RECOMMENDED;
    }

    result.setStatus(status);

    // Add mismatches to result
    for (const auto& mismatch : minimumMismatches) {
        result.addMinimumMismatch(mismatch);
    }
    for (const auto& mismatch : recommendedMismatches) {
        result.addRecommendedMismatch(mismatch);
    }

    return result;
}

bool RequirementChecker::checkMinimumRequirements(const GameRequirements& requirements,
                                                   std::vector<ComponentMismatch>& mismatches)
{
    bool allMet = true;

    allMet &= checkCpu(requirements.minimumRequirements, mismatches);
    allMet &= checkGpu(requirements.minimumRequirements, mismatches);
    allMet &= checkRam(requirements.minimumRequirements, mismatches);
    allMet &= checkVram(requirements.minimumRequirements, mismatches);
    allMet &= checkDiskSpace(requirements.minimumRequirements, mismatches);

    return allMet;
}

bool RequirementChecker::checkRecommendedRequirements(const GameRequirements& requirements,
                                                       std::vector<ComponentMismatch>& mismatches)
{
    bool allMet = true;

    allMet &= checkCpu(requirements.recommendedRequirements, mismatches);
    allMet &= checkGpu(requirements.recommendedRequirements, mismatches);
    allMet &= checkRam(requirements.recommendedRequirements, mismatches);
    allMet &= checkVram(requirements.recommendedRequirements, mismatches);
    allMet &= checkDiskSpace(requirements.recommendedRequirements, mismatches);

    return allMet;
}

bool RequirementChecker::checkCpu(const GameRequirementSet& requirements, 
                                   std::vector<ComponentMismatch>& mismatches)
{
    // Check core count
    if (hardware.getCpuInfo().cores < requirements.minCores) {
        ComponentMismatch mismatch(
            ComponentMismatch::Component::CPU,
            QString::number(hardware.getCpuInfo().cores) + " Cores",
            QString::number(requirements.minCores) + " Cores"
        );
        mismatches.push_back(mismatch);
        return false;
    }
    return true;
}

bool RequirementChecker::checkGpu(const GameRequirementSet& requirements,
                                   std::vector<ComponentMismatch>& mismatches)
{
    // For GPU, we just check if the system has a GPU
    // A more sophisticated approach could check GPU performance tiers
    if (hardware.getGpuInfo().name.contains("Unknown")) {
        ComponentMismatch mismatch(
            ComponentMismatch::Component::GPU,
            "Unknown/Integrated",
            requirements.gpuModel
        );
        mismatches.push_back(mismatch);
        return false;
    }
    return true;
}

bool RequirementChecker::checkRam(const GameRequirementSet& requirements,
                                   std::vector<ComponentMismatch>& mismatches)
{
    if (hardware.getSystemMemory().totalRam < requirements.minRam) {
        ComponentMismatch mismatch(
            ComponentMismatch::Component::RAM,
            QString::number(hardware.getSystemMemory().totalRam >> 10) + " GB",
            QString::number(requirements.minRam >> 10) + " GB"
        );
        mismatches.push_back(mismatch);
        return false;
    }
    return true;
}

bool RequirementChecker::checkVram(const GameRequirementSet& requirements,
                                    std::vector<ComponentMismatch>& mismatches)
{
    if (hardware.getGpuInfo().vram < requirements.minVram) {
        ComponentMismatch mismatch(
            ComponentMismatch::Component::VRAM,
            QString::number(hardware.getGpuInfo().vram >> 10) + " GB",
            QString::number(requirements.minVram >> 10) + " GB"
        );
        mismatches.push_back(mismatch);
        return false;
    }
    return true;
}

bool RequirementChecker::checkDiskSpace(const GameRequirementSet& requirements,
                                         std::vector<ComponentMismatch>& mismatches)
{
    if (hardware.getDiskInfo().freeSpace < requirements.minDiskSpace) {
        ComponentMismatch mismatch(
            ComponentMismatch::Component::DISK_SPACE,
            QString::number(hardware.getDiskInfo().freeSpace >> 10) + " GB",
            QString::number(requirements.minDiskSpace >> 10) + " GB"
        );
        mismatches.push_back(mismatch);
        return false;
    }
    return true;
}
