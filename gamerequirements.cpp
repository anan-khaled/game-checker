#include "gamerequirements.h"

QString GameRequirements::getMinimumCpuDescription() const
{
    return QString("CPU: %1 (%2 Cores)")
        .arg(minimumRequirements.cpuModel)
        .arg(minimumRequirements.minCores);
}

QString GameRequirements::getMinimumGpuDescription() const
{
    return QString("GPU: %1")
        .arg(minimumRequirements.gpuModel);
}

QString GameRequirements::getMinimumRamDescription() const
{
    return QString("RAM: %1 MB")
        .arg(minimumRequirements.minRam);
}

QString GameRequirements::getMinimumDiskDescription() const
{
    return QString("Storage: %1 MB")
        .arg(minimumRequirements.minDiskSpace);
}

QString GameRequirements::getRecommendedCpuDescription() const
{
    return QString("CPU: %1 (%2 Cores)")
        .arg(recommendedRequirements.cpuModel)
        .arg(recommendedRequirements.minCores);
}

QString GameRequirements::getRecommendedGpuDescription() const
{
    return QString("GPU: %1")
        .arg(recommendedRequirements.gpuModel);
}

QString GameRequirements::getRecommendedRamDescription() const
{
    return QString("RAM: %1 MB")
        .arg(recommendedRequirements.minRam);
}

QString GameRequirements::getRecommendedDiskDescription() const
{
    return QString("Storage: %1 MB")
        .arg(recommendedRequirements.minDiskSpace);
}
