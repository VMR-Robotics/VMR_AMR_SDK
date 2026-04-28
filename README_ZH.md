# VMR SDK 开发者文档

[English Documentation](README.md)

**VMR SDK** 是一套专为自主移动机器人（AMR）设计的高性能开发套件，提供了从底层控制到上层应用的全套接口，支持数据交互、运动控制、建图定位及状态监控等功能。

---

## 目录

* [一、环境与目录结构](#一环境与目录结构)
* [二、快速开始](#二快速开始)
* [三、配置说明](#三配置说明)
* [四、API 接口概览](#四api-接口概览)
* [五、核心开发流程](#五核心开发流程)
* [六、常见问题与排查](#六常见问题与排查)

---

## 一、环境与目录结构

### 1. 开发环境

* **操作系统**：Linux (推荐 Ubuntu 18.04 / 20.04 / 22.04)
* **架构支持**：x86_64, ARM64 (aarch64)
* **编译器**：GCC/G++ (需支持 **C++17** 标准，参考 `CMakeLists.txt`)
* **依赖库**：Boost (system, filesystem)

### 2. SDK 目录结构

```text
VMR_AMR_SDK/
├── config/             # 配置文件目录
│   └── vmr_sdk.ini     # SDK 连接与日志配置
├── include/            # 对外头文件目录
│   ├── VmrDefine.h     # C++ 数据结构与枚举定义
│   ├── VmrSDKApi.h     # C++ 核心 API 接口
│   └── VmrSDK_C.h      # C 语言接口 (支持 C/Python/Rust 调用)
├── lib/                # 动态链接库目录
│   ├── x86/            # x86 架构库文件 (libvmr_sdk.so)
│   └── arm64/          # ARM64 架构库文件 (libvmr_sdk.so)
├── examples/           # 示例代码
│   ├── C++/            # C++ 示例工程
│   │   ├── demo.cpp
│   │   └── CMakeLists.txt
│   └── C/              # C 语言示例工程
│       ├── demo.c
│       └── CMakeLists.txt
├── README.md           # 英文说明文档
└── README_ZH.md        # 中文说明文档
```

---

## 二、快速开始

### 1. 编译 SDK 库

```bash
# 1. 创建构建目录
mkdir build && cd build

# 2. 生成构建文件
cmake ..

# 3. 编译
make
```

编译完成后，库文件将输出到 `lib/x86/` 或 `lib/arm64/` 目录。

### 2. 编译示例程序

SDK 提供了基于 CMake 的构建示例。请根据你的机器架构（x86 或 arm64）修改 `examples/CMakeLists.txt` 中的库路径（默认指向 `arm64`）。

```bash
# 1. 进入示例目录
cd VMR_AMR_SDK/examples

# 2. 创建构建目录
mkdir build && cd build

# 3. 生成构建文件
cmake ..

# 4. 编译
make
```

### 3. 运行 Demo

运行前请确保系统能找到动态库，并确认配置文件路径正确。

```bash
# 临时添加库路径 (根据实际架构选择 lib/arm64 或 lib/x86)
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:$(pwd)/../../lib/arm64

# 运行示例 (注意：代码中硬编码了配置文件路径，可能需要修改 demo.cpp 或确保路径存在)
./demo
```

---

## 三、配置说明

配置文件位于 `config/vmr_sdk.ini`，用于指定机器人服务端地址及日志设置。

**`vmr_sdk.ini` 默认内容：**

```ini
[Server]
ip=127.0.0.1        ; 机器人服务端 IP 地址
host=9000           ; 服务端口

[Log]
path=/home/fr1511b/src/hontai/log/vmr_sdk.log ; SDK 运行日志存储路径
```

> **注意**：`VMR_init` 初始化时传入此文件路径。如果传入空字符串 `""`，SDK 将默认连接 `127.0.0.1:9000`。

---

## 四、API 接口概览

### 1. 基础管理

| 接口名称 | 功能描述 |
| --- | --- |
| `VMR_init` | 初始化 SDK，连接机器人 |
| `VMR_Handle_Create` | 创建 SDK 控制句柄 |
| `VMR_Handle_Destroy` | 销毁句柄，释放资源 |

### 2. 任务控制

此类接口会返回 `task_id`，用于后续查询状态或取消任务。

| 接口名称 | 功能描述 | 典型应用 |
| --- | --- | --- |
| `VMR_moveTasks` | 下发目标点移动任务 | 导航到指定坐标 |
| `VMR_relocate` | 下发重定位任务 | 修正机器人在地图中的位置 |
| `VMR_startMapping` | 开始建图 | 创建新环境地图 |
| `VMR_stopMapping` | 停止建图 | 完成并保存地图 |
| `VMR_startMapExtension` | 地图续建/扩展 | 在已有地图基础上继续建图 |
| `VMR_changeMap` | 切换地图 | 多楼层或多区域切换 |
| `VMR_controlLift` | 顶升控制 | 控制顶升机构高度 |
| `VMR_controlShelfRotate` | 货架旋转控制 | 旋转货架到目标角度 (0-360°) |
| `VMR_moveRelative` | 相对直线移动 | 沿指定方向移动 (支持全向移动) |
| `VMR_rotateInPlace` | 原地旋转 | 旋转机器人朝向，位置不变 |

### 3. 数据回调

注册回调函数以实时获取机器人状态。

| 接口名称 | 数据类型 | 描述 |
| --- | --- | --- |
| `VMR_registerLaserCallback` | `VmrLaserScan` | 获取激光雷达点云数据 |
| `VMR_registerLocationCallback` | `VmrLocationInfo` | 获取坐标、角度及定位状态 |
| `VMR_registerOdomCallback` | `VmrOdomInfo` | 获取里程计速度与位姿 |
| `VMR_registerBatteryCallback` | `VmrBatteryInfo` | 获取电量、电压、电流信息 |
| `VMR_registerImuCallback` | `VmrImuInfo` | 获取 IMU 姿态与加速度 |
| `VMR_registerExceptionCallback` | `VmrRobotException` | 获取设备异常报警 |
| `VMR_registerLiftCallback` | `VmrLiftInfo` | 获取顶升机构高度状态 |
| `VMR_registerMoveStatusCallback` | `VmrMoveStatus` | 获取导航运行状态 |

### 4. 实时控制与配置

| 接口名称 | 功能描述 |
| --- | --- |
| `VMR_setRobotTwist` | 实时速度控制 (线速度/角速度) |
| `VMR_setRobotOdometry` | 输入里程计数据 (用于融合定位) |
| `VMR_setLaserScan` | 输入原始激光扫描数据 |
| `VMR_enableSdkCtrlSpeed` | 开启/关闭 SDK 速度控制权限 |
| `VMR_setSpeedFactor` | 设置速度百分比 (0.0 ~ 1.0，相对于最大速度的比例) |
| `VMR_setMaxSpeed` | ~~设置最大速度限制 (m/s)~~ **(已废弃，请使用 VMR_setSpeedFactor)** |
| `VMR_setMaxAcc` | ~~设置最大加速度限制 (m/s²)~~ **(已废弃，请使用 VMR_setSpeedFactor)** |
| `VMR_controlLight` | 灯光控制 (常亮/闪烁/熄灭) |

### 5. 任务管理

| 接口名称 | 功能描述 |
| --- | --- |
| `VMR_checkTaskStatus` | 通过 task_id 查询任务执行结果 |
| `VMR_cancelTask` | 取消正在执行的任务 |

### 6. 继电器控制


示例：

```cpp
VMR_controlRelay(handle, true);  // 打开
VMR_controlRelay(handle, false); // 关闭
```

---

## 五、核心开发流程

### 1. 初始化与资源管理

```cpp
// 初始化 SDK
int ret = VMR_init("./config/vmr_sdk.ini");
if (ret == 0) return -1;

// 创建句柄
VMR_Handle handle = VMR_Handle_Create();

// ... 业务逻辑 ...

// 程序退出前销毁句柄
VMR_Handle_Destroy(handle);
```

### 2. 注册数据回调

建议在创建句柄后立即注册需要的回调，以便第一时间获取状态。

```cpp
void onLocation(const VmrLocationInfo &loc) {
    printf("Robot Pos: x=%.2f, y=%.2f, theta=%.2f, status=%d\n", 
           loc.x, loc.y, loc.theta, loc.status);
}

// 注册
VMR_registerLocationCallback(handle, onLocation);
```

```cpp
void onMoveStatus(const VmrMoveStatus &st) {
    std::cout << "move_state=" << st.move_state
              << " remaining_time=" << st.remaining_time << std::endl;
}
VMR_registerMoveStatusCallback(handle, onMoveStatus);
```

### 3. 任务下发与管理

```cpp
// 下发移动任务
VmrPose target = {1.5, 2.0, 0.0}; // x, y, theta (米, 弧度)
std::string task_id = VMR_moveTasks(handle, target);

if (!task_id.empty()) {
    // 轮询任务状态
    while(true) {
        VmrTaskResult res = VMR_checkTaskStatus(handle, task_id.c_str());
        if (res.task_result == 0) { // 0 表示成功
             std::cout << "任务完成" << std::endl;
             break;
        }
        usleep(100000); // 休眠 100ms
    }
}
```

### 4. 速度控制

```cpp
// 首先启用 SDK 速度控制
std::string ctrl_task = VMR_enableSdkCtrlSpeed(handle, true);

// 然后发送速度指令 (频率需 > 20Hz)
VmrTwistInfo twist;
twist.linear.x = 0.5;   // 线速度 0.5 m/s
twist.angular.z = 0.2;  // 角速度 0.2 rad/s
VMR_setRobotTwist(handle, twist);

// 最后结束 SDK 速度控制
std::string task = VMR_enableSdkCtrlSpeed(handle, false);

```

---

## 六、常见问题与排查

1. **初始化失败 (`VMR_init` 返回 0)**
   * 检查 `vmr_sdk.ini` 路径是否正确。
   * 检查配置文件中的 IP 和端口是否通过 `ping` 或 `telnet` 可达。
   * 确认机器人服务端服务已启动。

2. **编译时报错：Undefined reference**
   * 检查 `CMakeLists.txt` 中是否正确链接了 `libvmr_sdk.so`。
   * 确认链接的库架构（x86/arm64）与当前系统匹配。

3. **运行时报错：error while loading shared libraries**
   * 系统未找到 `.so` 文件。请将 `lib` 目录加入 `LD_LIBRARY_PATH` 环境变量，或将库文件复制到 `/usr/lib` 或 `/usr/local/lib` 下并执行 `ldconfig`。

4. **回调函数未触发**
   * 确保在 `VMR_Handle_Create` 之后且任务开始前注册了回调。
   * 检查回调函数内部是否有阻塞操作（如长耗时循环），这会阻塞 SDK 的数据推送线程。

5. **速度控制不生效**
   * 必须先调用 `VMR_enableSdkCtrlSpeed(handle, true)` 启用 SDK 控制模式。
   * 速度指令发送频率必须 **> 20Hz**。

---

*Copyright © 2023-2026 VMR SDK Team.*
