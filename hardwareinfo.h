#ifndef HARDWAREINFO_H
#define HARDWAREINFO_H

#include <QString>
#include <map>

/**
 * @class HardwareInfo
 * @brief Detects and stores system hardware specifications
 *
 * This class automatically detects system hardware components including
 * CPU, GPU, RAM, disk space, and VRAM information.
 */
class HardwareInfo
{
public:
    enum class GpuVendor {
        NVIDIA,
        AMD,
        INTEL,
        UNKNOWN
    };

    struct GpuInfo {
        QString name;
        GpuVendor vendor;
        long long vram;  // in MB
        bool isDedicated;
    };

    struct CpuInfo {
        QString name;
        int cores;
        int threads;
        double baseClock;  // in GHz
    };

    struct SystemMemory {
        long long totalRam;      // in MB
        long long availableRam;  // in MB
    };

    struct DiskInfo {
        long long totalSpace;     // in MB
        long long freeSpace;      // in MB
    };

    HardwareInfo();
    ~HardwareInfo() = default;

    // Hardware detection methods
    void detectHardware();

    // Getters
    const CpuInfo& getCpuInfo() const { return cpuInfo; }
    const GpuInfo& getGpuInfo() const { return gpuInfo; }
    const SystemMemory& getSystemMemory() const { return systemMemory; }
    const DiskInfo& getDiskInfo() const { return diskInfo; }

    // String representations
    QString getCpuDescription() const;
    QString getGpuDescription() const;
    QString getRamDescription() const;
    QString getDiskDescription() const;

private:
    CpuInfo cpuInfo;
    GpuInfo gpuInfo;
    SystemMemory systemMemory;
    DiskInfo diskInfo;

    // Platform-specific detection methods
    void detectCpuInfo();
    void detectGpuInfo();
    void detectMemoryInfo();
    void detectDiskInfo();

    GpuVendor parseGpuVendor(const QString& gpuName);
};

#endif // HARDWAREINFO_H
