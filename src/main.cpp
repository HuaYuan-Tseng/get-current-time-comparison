#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <chrono>
#include <ctime>
#include <vector>
#include <utility>

// C 標準庫
#include <time.h>

// POSIX 支援
#ifdef PLATFORM_LINUX
#    include <sys/time.h>
#    include <unistd.h>
#endif

#ifdef PLATFORM_MACOS
#    include <sys/time.h>
#    include <mach/mach_time.h>
#    include <unistd.h>
#endif

// Windows 支援
#ifdef PLATFORM_WINDOWS
#    include <windows.h>
#    include <sysinfoapi.h>
#endif

// 時間資訊結構
struct TimeInfo {
    std::string methodName;
    std::string timeValue;
    std::string description;
    bool available;

    TimeInfo(const std::string& name,
             const std::string& value,
             const std::string& desc,
             bool avail = true)
        : methodName(name)
        , timeValue(value)
        , description(desc)
        , available(avail)
    {
    }
};

// 格式化輸出函式
void printFormattedOutput(const std::vector<TimeInfo>& timeInfos);
void printSectionHeader(const std::string& sectionName);
std::string formatTimestamp(time_t timestamp);

// C 標準時間函式
std::vector<TimeInfo> getCStandardTimeFunctions();

// C++ 標準時間函式
std::vector<TimeInfo> getCppStandardTimeFunctions();

// POSIX 時間函式
std::vector<TimeInfo> getPosixTimeFunctions();

// Windows 時間函式
std::vector<TimeInfo> getWindowsTimeFunctions();

// macOS 時間函式
std::vector<TimeInfo> getMacOSTimeFunctions();

int main()
{
    std::cout << "====================================================================="
              << std::endl;
    std::cout << "C/C++ 跨平台時間取得函式比較工具" << std::endl;
    std::cout << "====================================================================="
              << std::endl;
    std::cout << std::endl;

    // C 標準時間函式
    printSectionHeader("C 標準庫時間函式");
    auto cStandardTimes = getCStandardTimeFunctions();
    printFormattedOutput(cStandardTimes);

    // C++ 標準時間函式
    printSectionHeader("C++ 標準庫時間函式 (std::chrono)");
    auto cppStandardTimes = getCppStandardTimeFunctions();
    printFormattedOutput(cppStandardTimes);

    // POSIX 時間函式
    printSectionHeader("POSIX 時間函式");
    auto posixTimes = getPosixTimeFunctions();
    printFormattedOutput(posixTimes);

    // Windows 時間函式
    printSectionHeader("Windows 時間函式");
    auto windowsTimes = getWindowsTimeFunctions();
    printFormattedOutput(windowsTimes);

    // macOS 時間函式
    printSectionHeader("macOS 時間函式");
    auto macOSTimes = getMacOSTimeFunctions();
    printFormattedOutput(macOSTimes);

    // 總結資訊
    std::cout << "====================================================================="
              << std::endl;
    std::cout << "注意事項：" << std::endl;
    std::cout << "✓ 表示該函式在當前平台可用並成功執行" << std::endl;
    std::cout << "✗ 表示該函式在當前平台不可用或執行失敗" << std::endl;
    std::cout << "====================================================================="
              << std::endl;

    return 0;
}

// 格式化輸出函式
void printFormattedOutput(const std::vector<TimeInfo>& timeInfos)
{
    const int nameWidth = 30;
    const int valueWidth = 40;
    const int descWidth = 30;
    const int statusWidth = 6;

    // 表頭
    std::cout << std::left << std::setw(nameWidth) << "方法名稱" << std::setw(valueWidth)
              << "時間值" << std::setw(descWidth) << "描述" << std::setw(statusWidth) << "狀態"
              << std::endl;

    std::cout << std::string(nameWidth + valueWidth + descWidth + statusWidth, '-') << std::endl;

    // 輸出每個時間資訊
    for (const auto& info : timeInfos)
    {
        std::string truncatedValue = info.timeValue;
        if (truncatedValue.length() > valueWidth - 1)
        {
            truncatedValue = truncatedValue.substr(0, valueWidth - 4) + "...";
        }

        std::string truncatedDesc = info.description;
        if (truncatedDesc.length() > descWidth - 1)
        {
            truncatedDesc = truncatedDesc.substr(0, descWidth - 4) + "...";
        }

        std::cout << std::left << std::setw(nameWidth) << info.methodName << std::setw(valueWidth)
                  << truncatedValue << std::setw(descWidth) << truncatedDesc
                  << std::setw(statusWidth) << (info.available ? "✓" : "✗") << std::endl;
    }

    std::cout << std::endl;
}

// 印出分類標題
void printSectionHeader(const std::string& sectionName)
{
    std::cout << "\n" << sectionName << std::endl;
    std::cout << std::string(sectionName.length() + 20, '=') << std::endl;
}

// 輔助函式：格式化時間戳
std::string formatTimestamp(time_t timestamp)
{
    std::stringstream ss;
    struct tm* timeinfo = localtime(&timestamp);
    ss << std::put_time(timeinfo, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

// C 標準時間函式
std::vector<TimeInfo> getCStandardTimeFunctions()
{
    std::vector<TimeInfo> timeInfos;

    // time () 函式
    time_t rawTime = time(NULL);
    timeInfos.emplace_back("time ()", std::to_string(rawTime), "Unix timestamp (秒)");

    // clock () 函式
    clock_t clockTime = clock();
    timeInfos.emplace_back("clock ()", std::to_string(clockTime), "處理器時間 (clock ticks)");

    // ctime () 函式
    char* ctimeStr = ctime(&rawTime);
    if (ctimeStr)
    {
        std::string ctimeResult(ctimeStr);
        ctimeResult.pop_back();  // 移除換行符
        timeInfos.emplace_back("ctime ()", ctimeResult, "本地時間字串格式");
    }

    // localtime () + strftime ()
    struct tm* localTimeInfo = localtime(&rawTime);
    if (localTimeInfo)
    {
        char buffer[100];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localTimeInfo);
        timeInfos.emplace_back("localtime ()", std::string(buffer), "本地時間 (可格式化)");
    }

    // gmtime () + strftime ()
    struct tm* gmtTimeInfo = gmtime(&rawTime);
    if (gmtTimeInfo)
    {
        char buffer[100];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S UTC", gmtTimeInfo);
        timeInfos.emplace_back("gmtime ()", std::string(buffer), "UTC 時間");
    }

    return timeInfos;
}

// C++ 標準時間函式
std::vector<TimeInfo> getCppStandardTimeFunctions()
{
    std::vector<TimeInfo> timeInfos;

    // std::chrono::system_clock
    auto systemNow = std::chrono::system_clock::now();
    auto systemTime = std::chrono::system_clock::to_time_t(systemNow);
    timeInfos.emplace_back("std::chrono::system_clock",
                           formatTimestamp(systemTime),
                           "系統時鐘 (可調整)");

    // std::chrono::steady_clock
    auto steadyNow = std::chrono::steady_clock::now();
    auto steadyDuration = steadyNow.time_since_epoch();
    auto steadyNanoseconds =
        std::chrono::duration_cast<std::chrono::nanoseconds>(steadyDuration).count();
    timeInfos.emplace_back("std::chrono::steady_clock",
                           std::to_string(steadyNanoseconds) + "ns",
                           "穩定時鐘 (單調遞增)");

    // std::chrono::high_resolution_clock
    auto highResNow = std::chrono::high_resolution_clock::now();
    auto highResDuration = highResNow.time_since_epoch();
    auto highResNanoseconds =
        std::chrono::duration_cast<std::chrono::nanoseconds>(highResDuration).count();
    timeInfos.emplace_back("std::chrono::high_resolution_clock",
                           std::to_string(highResNanoseconds) + "ns",
                           "高解析度時鐘");

    return timeInfos;
}

// POSIX 時間函式
std::vector<TimeInfo> getPosixTimeFunctions()
{
    std::vector<TimeInfo> timeInfos;

#if defined(PLATFORM_LINUX) || defined(PLATFORM_MACOS)
    // gettimeofday ()
    struct timeval tv;
    if (gettimeofday(&tv, NULL) == 0)
    {
        std::stringstream ss;
        ss << tv.tv_sec << "." << std::setfill('0') << std::setw(6) << tv.tv_usec;
        timeInfos.emplace_back("gettimeofday ()", ss.str(), "微秒精度時間");
    }
    else
    {
        timeInfos.emplace_back("gettimeofday ()", "N/A", "微秒精度時間", false);
    }

    // clock_gettime () - CLOCK_REALTIME
    struct timespec ts_real;
    if (clock_gettime(CLOCK_REALTIME, &ts_real) == 0)
    {
        std::stringstream ss;
        ss << ts_real.tv_sec << "." << std::setfill('0') << std::setw(9) << ts_real.tv_nsec;
        timeInfos.emplace_back("clock_gettime (REALTIME)", ss.str(), "實時時鐘 (納秒精度)");
    }
    else
    {
        timeInfos.emplace_back("clock_gettime (REALTIME)", "N/A", "實時時鐘 (納秒精度)", false);
    }

    // clock_gettime () - CLOCK_MONOTONIC
    struct timespec ts_mono;
    if (clock_gettime(CLOCK_MONOTONIC, &ts_mono) == 0)
    {
        std::stringstream ss;
        ss << ts_mono.tv_sec << "." << std::setfill('0') << std::setw(9) << ts_mono.tv_nsec;
        timeInfos.emplace_back("clock_gettime (MONOTONIC)", ss.str(), "單調時鐘 (納秒精度)");
    }
    else
    {
        timeInfos.emplace_back("clock_gettime (MONOTONIC)", "N/A", "單調時鐘 (納秒精度)", false);
    }

#    ifdef CLOCK_BOOTTIME
    // clock_gettime () - CLOCK_BOOTTIME (Linux specific)
    struct timespec ts_boot;
    if (clock_gettime(CLOCK_BOOTTIME, &ts_boot) == 0)
    {
        std::stringstream ss;
        ss << ts_boot.tv_sec << "." << std::setfill('0') << std::setw(9) << ts_boot.tv_nsec;
        timeInfos.emplace_back("clock_gettime (BOOTTIME)", ss.str(), "啟動時間 (包含休眠)");
    }
    else
    {
        timeInfos.emplace_back("clock_gettime (BOOTTIME)", "N/A", "啟動時間 (包含休眠)", false);
    }
#    endif

#else
    timeInfos.emplace_back("gettimeofday ()", "N/A", "POSIX 函式 (不支援)", false);
    timeInfos.emplace_back("clock_gettime ()", "N/A", "POSIX 函式 (不支援)", false);
#endif

    return timeInfos;
}

// Windows 時間函式
std::vector<TimeInfo> getWindowsTimeFunctions()
{
    std::vector<TimeInfo> timeInfos;

#ifdef PLATFORM_WINDOWS
    // GetSystemTime ()
    SYSTEMTIME sysTime;
    GetSystemTime(&sysTime);
    std::stringstream ss1;
    ss1 << sysTime.wYear << "-" << std::setfill('0') << std::setw(2) << sysTime.wMonth << "-"
        << std::setfill('0') << std::setw(2) << sysTime.wDay << " " << std::setfill('0')
        << std::setw(2) << sysTime.wHour << ":" << std::setfill('0') << std::setw(2)
        << sysTime.wMinute << ":" << std::setfill('0') << std::setw(2) << sysTime.wSecond << "."
        << std::setfill('0') << std::setw(3) << sysTime.wMilliseconds;
    timeInfos.emplace_back("GetSystemTime ()", ss1.str(), "Windows UTC 系統時間");

    // GetLocalTime ()
    SYSTEMTIME localTime;
    GetLocalTime(&localTime);
    std::stringstream ss2;
    ss2 << localTime.wYear << "-" << std::setfill('0') << std::setw(2) << localTime.wMonth << "-"
        << std::setfill('0') << std::setw(2) << localTime.wDay << " " << std::setfill('0')
        << std::setw(2) << localTime.wHour << ":" << std::setfill('0') << std::setw(2)
        << localTime.wMinute << ":" << std::setfill('0') << std::setw(2) << localTime.wSecond << "."
        << std::setfill('0') << std::setw(3) << localTime.wMilliseconds;
    timeInfos.emplace_back("GetLocalTime ()", ss2.str(), "Windows 本地時間");

    // QueryPerformanceCounter ()
    LARGE_INTEGER frequency, counter;
    if (QueryPerformanceFrequency(&frequency) && QueryPerformanceCounter(&counter))
    {
        double timeInSeconds = static_cast<double>(counter.QuadPart) / frequency.QuadPart;
        timeInfos.emplace_back("QueryPerformanceCounter ()",
                               std::to_string(timeInSeconds) + "s",
                               "高精度計時器");
    }
    else
    {
        timeInfos.emplace_back("QueryPerformanceCounter ()", "N/A", "高精度計時器", false);
    }

    // GetTickCount64 ()
    ULONGLONG tickCount = GetTickCount64();
    timeInfos.emplace_back("GetTickCount64 ()",
                           std::to_string(tickCount) + "ms",
                           "系統啟動時間 (毫秒)");

#else
    timeInfos.emplace_back("GetSystemTime ()", "N/A", "Windows API (不支援)", false);
    timeInfos.emplace_back("GetLocalTime ()", "N/A", "Windows API (不支援)", false);
    timeInfos.emplace_back("QueryPerformanceCounter ()", "N/A", "Windows API (不支援)", false);
    timeInfos.emplace_back("GetTickCount64 ()", "N/A", "Windows API (不支援)", false);
#endif

    return timeInfos;
}

// macOS 時間函式
std::vector<TimeInfo> getMacOSTimeFunctions()
{
    std::vector<TimeInfo> timeInfos;

#ifdef PLATFORM_MACOS
    // mach_absolute_time ()
    uint64_t machTime = mach_absolute_time();

    // 取得時間基準資訊
    mach_timebase_info_data_t timebaseInfo;
    if (mach_timebase_info(&timebaseInfo) == KERN_SUCCESS)
    {
        uint64_t nanoseconds = machTime * timebaseInfo.numer / timebaseInfo.denom;
        double seconds = static_cast<double>(nanoseconds) / 1e9;
        timeInfos.emplace_back("mach_absolute_time ()",
                               std::to_string(seconds) + "s",
                               "Mach 絕對時間");
    }
    else
    {
        timeInfos.emplace_back("mach_absolute_time ()",
                               std::to_string(machTime),
                               "Mach 絕對時間 (原始值)");
    }

    // mach_approximate_time () (如果可用)
    //  注意：這個函式在較新的 macOS 版本中可用
    timeInfos.emplace_back("mach_approximate_time ()", "實作中...", "Mach 近似時間", false);

#else
    timeInfos.emplace_back("mach_absolute_time ()", "N/A", "macOS API (不支援)", false);
    timeInfos.emplace_back("mach_approximate_time ()", "N/A", "macOS API (不支援)", false);
#endif

    return timeInfos;
}
