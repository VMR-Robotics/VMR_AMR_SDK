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
* **Dependencies**: Boost (system, filesystem)

### 2. SDK Directory Structure
```text
VMR_AMR_SDK/
├── config/             # Configuration files
│   └── vmr_sdk.ini     # Server connection & log settings
├── include/            # Public header files
│   ├── VmrDefine.h     # C++ Data structures & enums
│   ├── VmrSDKApi.h     # C++ Core API
│   └── VmrSDK_C.h      # C Interface
├── lib/                # Dynamic libraries
│   ├── x86/            # x86 architecture libs (libvmr_sdk.so)
│   └── arm64/          # ARM64 architecture libs (libvmr_sdk.so)
├── examples/           # Example codes
│   ├── C++/            # C++ Examples
│   │   ├── demo.cpp
│   │   └── CMakeLists.txt
│   └── C/              # C Examples
│       ├── demo.c
│       └── CMakeLists.txt
├── README.md           # English Documentation
└── README_ZH.md        # Chinese Documentation

```

---

## II. Quick Start

### 1. Build the SDK Library

```bash
# 1. Create build directory
mkdir build && cd build

# 2. Generate build files
cmake ..

# 3. Compile
make
```

After compilation, the library files will be output to `lib/x86/` or `lib/arm64/` directory.

### 2. Build the Example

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

### 3. Run the Demo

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

These interfaces return a `task_id` for status querying or cancellation.

| API Name | Description | Typical Usage |
| --- | --- | --- |
| `VMR_moveTasks` | Move to target pose | Navigation to coordinates |
| `VMR_relocate` | Relocalization | Correct robot position on map |
| `VMR_startMapping` | Start mapping | Create a new environment map |
| `VMR_stopMapping` | Stop mapping | Finish and save map |
| `VMR_startMapExtension` | Resume/Extend existing map | Continue mapping from existing map |
| `VMR_changeMap` | Switch map | Multi-floor or multi-area switching |
| `VMR_controlLift` | Lift control | Control lifting mechanism height |
| `VMR_controlShelfRotate` | Shelf rotation control | Rotate shelf to target angle (0-360°) |
| `VMR_moveRelative` | Relative linear movement | Move in a specific direction (omnidirectional support) |
| `VMR_rotateInPlace` | In-place rotation | Rotate robot heading without moving position |

### 3. Data Callbacks

Register callbacks to receive real-time robot status.

| API Name | Data Type | Description |
| --- | --- | --- |
| `VMR_registerLaserCallback` | `VmrLaserScan` | LiDAR point cloud data |
| `VMR_registerLocationCallback` | `VmrLocationInfo` | Coordinates, angle, and localization status |
| `VMR_registerOdomCallback` | `VmrOdomInfo` | Odometry velocity and pose |
| `VMR_registerBatteryCallback` | `VmrBatteryInfo` | Battery level, voltage, current |
| `VMR_registerImuCallback` | `VmrImuInfo` | IMU orientation and acceleration |
| `VMR_registerExceptionCallback` | `VmrRobotException` | Device exception alerts |
| `VMR_registerLiftCallback` | `VmrLiftInfo` | Lift mechanism height status |
| `VMR_registerMoveStatusCallback` | `VmrMoveStatus` | Navigation move status |

### 4. Direct Control & Configuration

| API Name | Description |
| --- | --- |
| `VMR_setRobotTwist` | Real-time velocity control (Linear/Angular) |
| `VMR_setRobotOdometry` | Input odometry data (for fusion localization) |
| `VMR_setLaserScan` | Input raw laser scan data |
| `VMR_enableSdkCtrlSpeed` | Enable/Disable SDK velocity control permission |
| `VMR_setSpeedFactor` | Set speed factor (0.0 ~ 1.0, percentage of max speed) |
| `VMR_setMaxSpeed` | ~~Set maximum speed limit (m/s)~~ **(Deprecated, use VMR_setSpeedFactor)** |
| `VMR_setMaxAcc` | ~~Set maximum acceleration limit (m/s²)~~ **(Deprecated, use VMR_setSpeedFactor)** |
| `VMR_controlLight` | Light control (On/Off/Blink) |

### 5. Task Management

| API Name | Description |
| --- | --- |
| `VMR_checkTaskStatus` | Query task execution result by task_id |
| `VMR_cancelTask` | Cancel a running task |

### 6. Relay Control

Example:
```cpp
VMR_controlRelay(handle, true);  // open
VMR_controlRelay(handle, false); // close
```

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
    printf("Robot Pos: x=%.2f, y=%.2f, theta=%.2f, status=%d\n", 
           loc.x, loc.y, loc.theta, loc.status);
}

// Register
VMR_registerLocationCallback(handle, onLocation);

void onMoveStatus(const VmrMoveStatus &st) {
    std::cout << "move_state=" << st.move_state
              << " remaining_time=" << st.remaining_time << std::endl;
}
VMR_registerMoveStatusCallback(handle, onMoveStatus);

```

### 3. Task Issuance & Monitoring

```cpp
// Issue Move Task
VmrPose target = {1.5, 2.0, 0.0}; // x, y, theta (meters, radians)
std::string task_id = VMR_moveTasks(handle, target);

if (!task_id.empty()) {
    // Poll task status
    while(true) {
        VmrTaskResult res = VMR_checkTaskStatus(handle, task_id.c_str());
        if (res.task_result == 0) { // 0 indicates success
             std::cout << "Task Completed" << std::endl;
             break;
        }
        usleep(100000); // Sleep 100ms
    }
}

```

### 4. Velocity Control

```cpp
// Enable SDK velocity control first
std::string ctrl_task = VMR_enableSdkCtrlSpeed(handle, true);

// Then send velocity commands (frequency > 20Hz required)
VmrTwistInfo twist;
twist.linear.x = 0.5;   // Linear velocity 0.5 m/s
twist.angular.z = 0.2;  // Angular velocity 0.2 rad/s
VMR_setRobotTwist(handle, twist);


std::string ctrl_task = VMR_enableSdkCtrlSpeed(handle, false);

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
   * System cannot find the `.so` file. Add the `lib` directory to `LD_LIBRARY_PATH` or copy the library to `/usr/lib` or `/usr/local/lib` and run `ldconfig`.

4. **Callbacks Not Triggered**
   * Ensure callbacks are registered after `VMR_Handle_Create` and before tasks start.
   * Check for blocking operations (like long loops) inside callback functions, which block the SDK data thread.

5. **Velocity Control Not Working**
   * Must call `VMR_enableSdkCtrlSpeed(handle, true)` first to enable SDK control mode.
   * Velocity commands must be sent at frequency **> 20Hz**.

---

*Copyright © 2023-2026 VMR SDK Team.*
