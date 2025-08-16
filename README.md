# C/C++ 跨平台時間取得函式比較工具

這個專案展示了在不同作業系統和編程語言標準中取得當前時間的各種方法，並將結果進行格式化對齊輸出。

## 功能特色

- 展示 **C 標準庫** 時間函式：`time()`, `clock()`, `ctime()`, `localtime()`, `gmtime()`
- 展示 **C++ 標準庫** (std::chrono) 時間函式：`system_clock`, `steady_clock`, `high_resolution_clock`
- 展示 **POSIX** 時間函式：`gettimeofday()`, `clock_gettime()`
- 展示 **Windows** 特定 API：`GetSystemTime()`, `GetLocalTime()`, `QueryPerformanceCounter()`, `GetTickCount64()`
- 展示 **macOS** 特定 API：`mach_absolute_time()`
- 自動偵測當前平台並顯示適用的時間函式
- 格式化對齊的表格輸出
- 跨平台編譯支援

## 支援平台

- **macOS** (使用 Clang)
- **Linux** (使用 GCC)
- **Windows** (使用 MSVC，理論上支援，未完全測試)

## 編譯要求

- CMake 3.26 或更高版本
- C++20 支援的編譯器
- 支援的編譯器：
  - GCC 13+ (Linux)
  - Clang 12+ (macOS)
  - MSVC 2019+ (Windows)

## 編譯與執行

### macOS

使用 CMake Presets 進行配置和編譯：

```bash
# ARM64 架構 (Apple Silicon)
# Debug 版本
cmake --preset macos-arm64-debug
cmake --build --preset build-on-macos-arm64-debug
./build/macos-arm64/Debug/bin/getcurrenttimecomparison

# Release 版本
cmake --preset macos-arm64-release
cmake --build --preset build-on-macos-arm64-release
./build/macos-arm64/Release/bin/getcurrenttimecomparison

# x64 架構 (Intel)
# Debug 版本
cmake --preset macos-x64-debug
cmake --build --preset build-on-macos-x64-debug
./build/macos-x64/Debug/bin/getcurrenttimecomparison

# Release 版本
cmake --preset macos-x64-release
cmake --build --preset build-on-macos-x64-release
./build/macos-x64/Release/bin/getcurrenttimecomparison
```

### Linux (Ubuntu 24.04)

使用 Docker 進行跨平台編譯：

```bash
# 建立 Docker 容器並編譯
docker build -t time-comparison .

# ARM64 架構編譯
docker run --rm -v $(pwd):/app/get-current-time-comparison time-comparison bash -c \
  "cmake --preset ubuntu-arm64v8-release && cmake --build --preset build-on-ubuntu-arm64v8-release"

# 執行 ARM64 版本
docker run --rm -v $(pwd):/app/get-current-time-comparison time-comparison \
  /app/get-current-time-comparison/build/ubuntu-arm64v8/Release/bin/getcurrenttimecomparison

# AMD64 架構編譯
docker run --rm -v $(pwd):/app/get-current-time-comparison time-comparison bash -c \
  "cmake --preset ubuntu-amd64-release && cmake --build --preset build-on-ubuntu-amd64-release"

# 執行 AMD64 版本
docker run --rm -v $(pwd):/app/get-current-time-comparison time-comparison \
  /app/get-current-time-comparison/build/ubuntu-amd64/Release/bin/getcurrenttimecomparison
```

### Windows

使用 CMake Presets 進行配置和編譯：

```cmd
REM x64 架構
REM Debug 版本
cmake --preset win-x64-debug
cmake --build --preset build-on-win-x64-debug
.\build\win-x64\Debug\bin\getcurrenttimecomparison.exe

REM Release 版本
cmake --preset win-x64-release
cmake --build --preset build-on-win-x64-release
.\build\win-x64\Release\bin\getcurrenttimecomparison.exe
```

## 輸出範例

```text
=====================================================================
                C/C++ 跨平台時間取得函式比較工具
=====================================================================

C 標準庫時間函式
===========================================
方法名稱                  時間值                               描述                              狀態
time()                    1755361163                          Unix timestamp (秒)              ✓
clock()                   8168                                處理器時間 (clock ticks)         ✓
ctime()                   Sun Aug 17 00:19:23 2025            本地時間字串格式                  ✓
localtime()               2025-08-17 00:19:23                 本地時間 (可格式化)              ✓
gmtime()                  2025-08-16 16:19:23 UTC             UTC 時間                         ✓

C++ 標準庫時間函式 (std::chrono)
===========================================================
方法名稱                  時間值                               描述                              狀態
std::chrono::system_clock 2025-08-17 00:19:23                 系統時鐘 (可調整)                ✓
std::chrono::steady_clock 2472778028632583 ns                 穩定時鐘 (單調遞增)              ✓
std::chrono::high_resolution_clock 2472778028635541 ns        高解析度時鐘                      ✓

POSIX 時間函式
======================================
方法名稱                  時間值                               描述                              狀態
gettimeofday()            1755361163.187507                   微秒精度時間                      ✓
clock_gettime(REALTIME)   1755361163.187512000                實時時鐘 (納秒精度)              ✓
clock_gettime(MONOTONIC)  2472760.428281000                   單調時鐘 (納秒精度)              ✓

Windows 時間函式
========================================
方法名稱                  時間值                               描述                              狀態
GetSystemTime()           N/A                                 Windows API (不支援)             ✗
GetLocalTime()            N/A                                 Windows API (不支援)             ✗
QueryPerformanceCounter() N/A                                 Windows API (不支援)             ✗
GetTickCount64()          N/A                                 Windows API (不支援)             ✗

macOS 時間函式
======================================
方法名稱                  時間值                               描述                              狀態
mach_absolute_time()      590737.414775s                      Mach 絕對時間                     ✓
mach_approximate_time()   實作中...                           Mach 近似時間                     ✗

=====================================================================
注意事項：
✓ 表示該函式在當前平台可用並成功執行
✗ 表示該函式在當前平台不可用或執行失敗
=====================================================================
```

## CMake Presets 配置

本專案使用 CMake Presets 來簡化跨平台編譯過程，支援以下預設配置：

### 可用的 Configure Presets

- **macOS**:
  - `macos-arm64-debug` - macOS ARM64 Debug 版本
  - `macos-arm64-release` - macOS ARM64 Release 版本
  - `macos-x64-debug` - macOS x64 Debug 版本
  - `macos-x64-release` - macOS x64 Release 版本

- **Ubuntu**:
  - `ubuntu-amd64-debug` - Ubuntu AMD64 Debug 版本
  - `ubuntu-amd64-release` - Ubuntu AMD64 Release 版本
  - `ubuntu-arm64v8-debug` - Ubuntu ARM64v8 Debug 版本
  - `ubuntu-arm64v8-release` - Ubuntu ARM64v8 Release 版本

- **Windows**:
  - `win-x64-debug` - Windows x64 Debug 版本
  - `win-x64-release` - Windows x64 Release 版本

### 可用的 Build Presets

對應每個 Configure Preset，都有相應的 Build Preset：

- `build-on-macos-arm64-debug`
- `build-on-macos-arm64-release`
- `build-on-ubuntu-amd64-release`
- `build-on-ubuntu-arm64v8-release`
- `build-on-win-x64-debug`
- `build-on-win-x64-release`
- 等等...

## Docker 支援

本專案包含一個基於 Ubuntu 24.04 的 Dockerfile，提供以下功能：

- 基於 Ubuntu 24.04 最新版本
- 預安裝開發工具：`build-essential`, `cmake`, `gcc`, `g++`
- 設定時區為 Asia/Taipei
- 自動配置語言環境 (en_US.UTF-8)
- 工作目錄設置為 `/app/get-current-time-comparison`

使用 Docker 的好處：

- 確保編譯環境一致性
- 支援跨平台編譯測試
- 無需在本機安裝複雜的開發環境

## 專案結構

```text
get-current-time-comparison/
├── CMakeLists.txt          # CMake 建構配置
├── CMakePresets.json       # CMake 預設配置 (支援多平台)
├── Dockerfile              # Docker 建構檔案 (Ubuntu 22.04)
├── README.md               # 說明文件
├── src/
│   └── main.cpp            # 主程式原始碼
└── build/                  # 建構輸出目錄
    ├── macos-arm64/        # macOS ARM64 建構
    │   ├── Debug/          # Debug 版本
    │   └── Release/        # Release 版本
    ├── macos-x64/          # macOS x64 建構
    │   ├── Debug/          # Debug 版本
    │   └── Release/        # Release 版本
    ├── ubuntu-amd64/       # Ubuntu AMD64 建構
    │   ├── Debug/          # Debug 版本
    │   └── Release/        # Release 版本
    ├── ubuntu-arm64v8/     # Ubuntu ARM64v8 建構
    │   ├── Debug/          # Debug 版本
    │   └── Release/        # Release 版本
    └── win-x64/            # Windows x64 建構
        ├── Debug/          # Debug 版本
        └── Release/        # Release 版本
```

## 技術細節

### C 標準時間函式

- `time()`: 返回自 Unix 紀元以來的秒數
- `clock()`: 返回程序執行時間的時鐘 ticks
- `ctime()`: 將時間轉換為可讀的字串格式
- `localtime()`: 取得本地時間並可進行格式化
- `gmtime()`: 取得 UTC 時間

### C++ 標準時間函式 (std::chrono)

- `system_clock`: 系統範圍的實時時鐘
- `steady_clock`: 穩定的單調時鐘，不會向後調整
- `high_resolution_clock`: 具有最短週期的時鐘

### POSIX 時間函式

- `gettimeofday()`: 取得微秒精度的時間
- `clock_gettime()`: 取得納秒精度的時間，支援多種時鐘類型

### 平台特定 API

- **Windows**: 使用 Win32 API 取得系統時間和高精度計時器
- **macOS**: 使用 Mach 內核時間函式

## 貢獻

歡迎提交 Pull Request 和 Issue 來改進這個專案！

## 授權

MIT License
