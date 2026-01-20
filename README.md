# VMR SDK Developer Documentation

[中文文档 (Chinese)](README_ZH.md)

**VMR SDK** is a high-performance development suite designed for Autonomous Mobile Robots (AMR). It provides a full set of interfaces ranging from low-level control to high-level applications, supporting data interaction, motion control, mapping & localization, and status monitoring.

---

## Table of Contents
- [I. Environment & Directory Structure](#i-environment--directory-structure)
- [II. Quick Start](#ii-quick-start)
- [III. Configuration](#iii-configuration)
- [IV. API Overview](#iv-api-overview)
- [V. Core Development Workflow](#v-core-development-workflow)
- [VI. Troubleshooting](#vi-troubleshooting)

---

## I. Environment & Directory Structure

### 1. Requirements
* **OS**: Linux (Ubuntu 18.04 / 20.04 / 22.04 recommended)
* **Architecture**: x86_64, ARM64 (aarch64)
* **Compiler**: GCC/G++ (Must support **C++17** standard, see `CMakeLists.txt`)

### 2. SDK Directory Structure
```text
VMR_AMR_SDK/
├── config/             # Configuration files
│   └── vmr_sdk.ini     # Server connection & log settings
├── include/            # Header files
│   ├── VmrDefine.h     # C++ Data structures
│   ├── VmrSDKApi.h     # C++ Core API
│   └── VmrSDK_C.h      # C Interface (New, for C/Python/Rust)
├── lib/                # Dynamic libraries
│   ├── x86/            # x86 architecture libs
│   └── arm64/          # ARM64 architecture libs (libvmr_sdk.so)
├── examples/           # Example codes
│   ├── C++/            # C++ Examples
│   │   ├── demo.cpp
│   │   └── CMakeLists.txt
│   └── C/              # C Examples
│       ├── demo.c
│       └── CMakeLists.txt
├── README.md           # Chinese Documentation
└── README_EN.md        # English Documentation

```

---

## II. Quick Start

### 1. Build the Example

The SDK includes a CMake-based build example. Please adjust the library path in `examples/CMakeLists.txt` according to your architecture (default points to `arm64`).

```bash
# 1. Enter examples directory
cd VMR_AMR_SDK/examples

# 2. Create build directory
mkdir build && cd build

# 3. Generate build files
cmake ..

# 4. Compile
make

```

### 2. Run the Demo

Ensure the system can locate the dynamic library and the configuration file path is correct before running.

```bash
# Temporarily add library path (Choose lib/arm64 or lib/x86 based on your arch)
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:$(pwd)/../../lib/arm64

# Run the demo 
# Note: The config path is hardcoded in demo.cpp, ensure it matches your environment
./demo

```

---

## III. Configuration

The configuration file is located at `config/vmr_sdk.ini`. It defines the robot server address and log settings.

**Default `vmr_sdk.ini` content:**

```ini
[Server]
ip=127.0.0.1        ; Robot Server IP
host=9000           ; Server Port

[Log]
path=/home/fr1511b/src/hontai/log/vmr_sdk.log ; Log file path

```

> **Note**: Pass this file path to `VMR_init`. If an empty string `""` is passed, the SDK defaults to connecting to `127.0.0.1:9000`.

---

## IV. API Overview

### 1. Basic Management

| API Name | Description |
| --- | --- |
| `VMR_init` | Initialize SDK and connect to robot |
| `VMR_Handle_Create` | Create SDK control handle |
| `VMR_Handle_Destroy` | Destroy handle and release resources |

### 2. Task Control

These interfaces return a `task_id` for status querying or cancellation.<br>
| API Name | Description | Typical Usage |
| --- | --- | --- |
| `VMR_moveTasks` | Move to target pose | Navigation to coordinates |
| `VMR_relocate` | Relocalization | Correct robot position on map |
| `VMR_startMapping` | Start mapping | Create a new environment map |
| `VMR_stopMapping` | Stop mapping | Finish and save map |
| `VMR_changeMap` | Switch map | Multi-floor or multi-area switching |
| `VMR_controlLift` | Lift control | Control lifting mechanism height |

### 3. Data Callbacks

Register callbacks to receive real-time robot status.<br>
| API Name | Data Type | Description |
| --- | --- | --- |
| `VMR_registerLaserCallback` | `VmrScan` | LiDAR point cloud data |
| `VMR_registerLocationCallback` | `VmrLocationInfo` | Coordinates, angle, and status |
| `VMR_registerOdomCallback` | `VmrOdomInfo` | Odometry velocity and pose |
| `VMR_registerBatteryCallback` | `VmrBatteryInfo` | Battery level and voltage |
| `VMR_registerImuCallback` | `VmrImuInfo` | IMU orientation and acceleration |
| `VMR_registerExceptionCallback` | `VmrRobotException` | Device exception alerts |

### 4. Direct Control

| API Name | Description |
| --- | --- |
| `VMR_setRobotTwist` | Real-time velocity control (Linear/Angular) |
| `VMR_controlLight` | Light control (On/Off/Blink) |
| `VMR_controlTwist` | Enable/Disable SDK velocity control permission |

---

## V. Core Development Workflow

### 1. Initialization & Resource Management

```cpp
// Initialize SDK
int ret = VMR_init("./config/vmr_sdk.ini");
if (ret == 0) return -1;

// Create Handle
VMR_Handle handle = VMR_Handle_Create();

// ... Business Logic ...

// Destroy Handle before exit
VMR_Handle_Destroy(handle);

```

### 2. Register Callbacks

It is recommended to register callbacks immediately after creating the handle.

```cpp
void onLocation(const VmrLocationInfo &loc) {
    printf("Robot Pos: x=%.2f, y=%.2f, theta=%.2f\n", loc.x, loc.y, loc.theta);
}

// Register
VMR_registerLocationCallback(handle, onLocation);

```

### 3. Task Issuance & Monitoring

```cpp
// Issue Move Task
VmrPose target = {1.5, 2.0, 0.0}; // x, y, theta
std::string task_id = VMR_moveTasks(handle, target);

if (!task_id.empty()) {
    // Poll task status
    while(true) {
        VmrTaskResult res = VMR_checkTaskStatus(handle, task_id.c_str());
        if (res.task_result == 0) { // 0 usually indicates success, see docs for details
             std::cout << "Task Completed" << std::endl;
             break;
        }
        usleep(100000); // Sleep 100ms
    }
}

```

---

## VI. Troubleshooting

1. **Initialization Failed (`VMR_init` returns 0)**
* Check if `vmr_sdk.ini` path is correct.
* Verify the IP and port in the config file are reachable via `ping` or `telnet`.
* Ensure the robot server service is running.


2. **Compilation Error: Undefined reference**
* Check if `libvmr_sdk.so` is correctly linked in `CMakeLists.txt`.
* Confirm the library architecture (x86/arm64) matches your system.


3. **Runtime Error: error while loading shared libraries**
* System cannot find the `.so` file. Add the `lib` directory to `LD_LIBRARY_PATH` or copy the library to `/usr/lib`.


4. **Callbacks Not Triggered**
* Ensure callbacks are registered after `VMR_Handle_Create` and before tasks start.
* Check for blocking operations (like long loops) inside callback functions, which block the SDK data thread.


---

*Copyright © 2023-2026 VMR SDK Team.*

```
