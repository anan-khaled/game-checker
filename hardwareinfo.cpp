#include "hardwareinfo.h"
#include <QSysInfo>
#include <QString>
#include <windows.h>

// WMI is only available with MSVC
#if defined(_MSC_VER)
    #include <wmi.h>
    #include <comdef.h>
    #pragma comment(lib, "wbemuuid.lib")
    #pragma comment(lib, "ole32.lib")
    #pragma comment(lib, "oleaut32.lib")
#endif

HardwareInfo::HardwareInfo()
    : cpuInfo{"Unknown", 0, 0, 0.0},
      gpuInfo{"Unknown", GpuVendor::UNKNOWN, 0, false},
      systemMemory{0, 0},
      diskInfo{0, 0}
{
}

void HardwareInfo::detectHardware()
{
    detectCpuInfo();
    detectGpuInfo();
    detectMemoryInfo();
    detectDiskInfo();
}

void HardwareInfo::detectCpuInfo()
{
    // Get CPU information from Windows
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        
        wchar_t processorName[256] = {0};
        DWORD size = sizeof(processorName);
        
        if (RegQueryValueExW(hKey, L"ProcessorNameString", nullptr, nullptr, 
            reinterpret_cast<LPBYTE>(processorName), &size) == ERROR_SUCCESS) {
            cpuInfo.name = QString::fromWCharArray(processorName);
        }
        
        RegCloseKey(hKey);
    }

    // Get core and thread count
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    cpuInfo.cores = sysInfo.dwNumberOfProcessors;
    cpuInfo.threads = sysInfo.dwNumberOfProcessors; // Simplified; actual thread count may differ

    cpuInfo.baseClock = 2.4; // Default placeholder
}

void HardwareInfo::detectGpuInfo()
{
#if defined(_MSC_VER)
    // WMI GPU detection (MSVC only)
    // Initialize COM
    HRESULT hres = CoInitializeEx(0, COINIT_MULTITHREADED);
    if (FAILED(hres)) {
        gpuInfo = {"Unknown GPU", GpuVendor::UNKNOWN, 6144, true};
        return;
    }

    // Initialize WMI connection
    IWbemLocator *pLoc = nullptr;
    IWbemServices *pSvc = nullptr;
    IEnumWbemClassObject *pEnumerator = nullptr;
    IWbemClassObject *pclsObj = nullptr;
    VARIANT vtProp;
    long uReturn = 0;

    hres = CoCreateInstance(CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER,
        IID_IWbemLocator, reinterpret_cast<LPVOID *>(&pLoc));

    if (FAILED(hres)) {
        CoUninitialize();
        gpuInfo = {"Unknown GPU", GpuVendor::UNKNOWN, 6144, true};
        return;
    }

    // Connect to WMI
    hres = pLoc->ConnectServer(_bstr_t(L"ROOT\\CIMV2"), nullptr, nullptr, 0, 0, 0, 0, &pSvc);

    if (FAILED(hres)) {
        pLoc->Release();
        CoUninitialize();
        gpuInfo = {"Unknown GPU", GpuVendor::UNKNOWN, 6144, true};
        return;
    }

    // Query for GPU information
    hres = pSvc->ExecQuery(_bstr_t(L"WQL"),
        _bstr_t(L"SELECT Name, AdapterRAM FROM Win32_VideoController"),
        WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &pEnumerator);

    if (!FAILED(hres) && pEnumerator) {
        if (SUCCEEDED(pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn)) && uReturn == 1) {
            // Get GPU name
            if (SUCCEEDED(pclsObj->Get(L"Name", 0, &vtProp, 0, 0))) {
                gpuInfo.name = QString::fromWCharArray(vtProp.bstrVal);
                gpuInfo.vendor = parseGpuVendor(gpuInfo.name);
                VariantClear(&vtProp);
            }

            // Get VRAM
            if (SUCCEEDED(pclsObj->Get(L"AdapterRAM", 0, &vtProp, 0, 0))) {
                unsigned long long vramBytes = 0;
                if (vtProp.vt == VT_BSTR) {
                    vramBytes = wcstoull(vtProp.bstrVal, nullptr, 10);
                } else if (vtProp.vt == VT_I8) {
                    vramBytes = vtProp.llVal;
                } else if (vtProp.vt == VT_UI8) {
                    vramBytes = vtProp.ullVal;
                } else {
                    vramBytes = static_cast<unsigned long long>(vtProp.ulVal);
                }
                gpuInfo.vram = (vramBytes > 0) ? (vramBytes / (1024 * 1024)) : 6144;
                gpuInfo.isDedicated = true;
                VariantClear(&vtProp);
            } else {
                gpuInfo.vram = 6144; // Default if can't detect
            }

            pclsObj->Release();
        }
        pEnumerator->Release();
    }

    pSvc->Release();
    pLoc->Release();
    CoUninitialize();
#else
    // Fallback for MinGW - use defaults (6GB VRAM)
    gpuInfo.name = "Integrated/Discrete GPU";
    gpuInfo.vendor = GpuVendor::UNKNOWN;
    gpuInfo.vram = 6144;  // 6 GB
    gpuInfo.isDedicated = true;
#endif
}

void HardwareInfo::detectMemoryInfo()
{
    MEMORYSTATUSEX memStatus;
    memStatus.dwLength = sizeof(memStatus);

    if (GlobalMemoryStatusEx(&memStatus)) {
        systemMemory.totalRam = memStatus.ullTotalPhys / (1024 * 1024);      // Convert to MB
        systemMemory.availableRam = memStatus.ullAvailPhys / (1024 * 1024);  // Convert to MB
    }
}

void HardwareInfo::detectDiskInfo()
{
    ULARGE_INTEGER freeBytesAvailable, totalNumberOfBytes;
    wchar_t windowsPath[] = L"C:\\";

    if (GetDiskFreeSpaceExW(windowsPath, &freeBytesAvailable, &totalNumberOfBytes, nullptr)) {
        diskInfo.totalSpace = totalNumberOfBytes.QuadPart / (1024 * 1024);      // Convert to MB
        diskInfo.freeSpace = freeBytesAvailable.QuadPart / (1024 * 1024);        // Convert to MB
    }
}

HardwareInfo::GpuVendor HardwareInfo::parseGpuVendor(const QString& gpuName)
{
    QString lowerName = gpuName.toLower();
    
    if (lowerName.contains("nvidia") || lowerName.contains("geforce")) {
        return GpuVendor::NVIDIA;
    } else if (lowerName.contains("amd") || lowerName.contains("radeon")) {
        return GpuVendor::AMD;
    } else if (lowerName.contains("intel")) {
        return GpuVendor::INTEL;
    }
    
    return GpuVendor::UNKNOWN;
}

QString HardwareInfo::getCpuDescription() const
{
    return QString("%1 (%2 Cores, %3 Threads)")
        .arg(cpuInfo.name)
        .arg(cpuInfo.cores)
        .arg(cpuInfo.threads);
}

QString HardwareInfo::getGpuDescription() const
{
    // Ensure VRAM has a valid value
    long long vram = (gpuInfo.vram > 0) ? gpuInfo.vram : 6144;
    
    // Format VRAM in GB if >= 1024 MB, otherwise in MB
    QString vramStr;
    if (vram >= 1024) {
        float vramGb = vram / 1024.0f;
        vramStr = QString::number(vramGb, 'f', 2) + " GB";
    } else {
        vramStr = QString::number(vram) + " MB";
    }
    
    QString gpuName = gpuInfo.name.isEmpty() ? "GPU" : gpuInfo.name;
    return QString("%1 (%2 VRAM)")
        .arg(gpuName)
        .arg(vramStr);
}

QString HardwareInfo::getRamDescription() const
{
    return QString("%1 MB / %2 MB Available")
        .arg(systemMemory.availableRam)
        .arg(systemMemory.totalRam);
}

QString HardwareInfo::getDiskDescription() const
{
    return QString("%1 MB / %2 MB Free")
        .arg(diskInfo.freeSpace)
        .arg(diskInfo.totalSpace);
}
