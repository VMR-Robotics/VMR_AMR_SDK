## SDK Update v1.2.0

**发布日期**: 2026-01-15
**摘要**: 调整了初始化返回值标准，并增加了速度控制的安全锁模式。

### ⚠️ 破坏性变更 (Breaking Changes)

* **`VMR_init` 返回值变更**
* **旧版本**: 成功返回 `1`
* **新版本**: 成功返回 **`0`**
* **行动**: 请修改代码中的判断逻辑，例如 `if (ret == 0)`。



### 🔄 接口逻辑调整 (Logic Updates)

* **新增速度控制安全锁**
* 下发速度指令前，**必须**显式开启 SDK 控制模式。
* **开启**: `VMR_enableSdkCtrlSpeed(handle, true)`
* **关闭**: `VMR_enableSdkCtrlSpeed(handle, false)`

---

### 📝 迁移示例 (Migration Example)

```cpp
// 1. 初始化判断变更 / Init Check Update
int ret = VMR_init(handle);
if (ret != 0) {  // 以前是 != 1，现在改为 != 0
    printf("Init failed code: %d\n", ret);
    return;
}

// 2. 速度控制变更 / Speed Control Update
// [必须] 先开启 SDK 控制模式 / Must enable first
VMR_enableSdkCtrlSpeed(handle, true);

// [正常] 下发速度 / Send speed
VmrTwistInfo twist;
twist.linear.x = 0.02;  
VMR_setRobotTwist(handle, twist);
// [必须] 结束后关闭 / Disable when done
VMR_enableSdkCtrlSpeed(handle, false);

```


---

### ✨ 新增接口 (New Interfaces - Updated for Omnidirectional)

* **`VMR_moveRelative`**
* **描述**: 相对位移控制（支持全向平移）。使机器人沿指定的角度方向进行直线移动。对于全向机器人，此操作仅改变位置，不改变车体朝向（Heading）。
* **Description**: Relative displacement control (Supports omnidirectional translation). Commands the robot to translate linearly along a specified directional angle. For holonomic robots, this changes the position without rotating the chassis.
* **参数详情**: 距离单位 **m**；角度单位 **deg**（指定移动矢量的方向，0°为正前，正为左，负为右）。
* **Parameter Details**: Distance in **meters**; Angle in **degrees** (defines the direction of the translation vector; 0° for straight ahead, positive for left, negative for right).

* **`VMR_rotateInPlace`**
* **描述**: 姿态（航向角）调整。机器人保持当前坐标不变，仅在原地旋转车体以改变朝向。
* **Description**: Orientation (Yaw) adjustment. The robot maintains its current coordinates and only rotates its chassis to change its heading.
* **参数详情**: 角度单位 **deg**（左正右负）。
* **Parameter Details**: Angle in **degrees** (+ for Left/CCW, - for Right/CW).

* **`VmrNavTask`**
* **描述**: 下发点到点导航任务。根据导航任务配置(控制姿态 是否绕障)，控制机器人移动到目标点位。
* **Description**: Issue point-to-point movement task. Controls the robot to navigate to the target pose according to the navigation task configuration.
* **参数详情**:  **VmrNavTask**。
* **Parameter Details**:  **VmrNavTask**。

## SDK Update v1.2.1
**发布日期**: 2026-02-12
### API 变更 (API Changes)

#### 废弃接口 (Deprecated APIs)
以下接口已废弃，请尽快迁移至新接口：

| 废弃接口 | 替代接口 | 说明 |
|---------|---------|------|
| `VMR_setMaxSpeed` | `VMR_setSpeedFactor` | 设置最大速度改为设置速度百分比 |
| `VMR_setMaxAcc` | `VMR_setSpeedFactor` | 设置最大加速度改为设置速度百分比 |

#### 新增接口 (New API)

**`VMR_setSpeedFactor`**
* **中文描述**: 设置机器人速度百分比因子。通过设置一个 0.0 ~ 1.0 的因子来控制机器人运动速度，其中 1.0 表示 100% 最大速度，0.5 表示 50% 最大速度。
* **Description**: Set robot speed factor (percentage). Controls robot movement speed by setting a factor between 0.0 and 1.0, where 1.0 represents 100% of maximum speed and 0.5 represents 50%.
* **函数签名**: `int VMR_setSpeedFactor(VMR_Handle handle, double factor)`
* **参数**: 
  - `factor`: 速度百分比因子，范围 0.0 ~ 1.0
* **返回值**: 0 表示成功，-1 表示失败
* **示例**:
  ```cpp
  // 设置速度为最大速度的 50%
  VMR_setSpeedFactor(handle, 0.5);
  
  // 恢复全速运行
  VMR_setSpeedFactor(handle, 1.0);
  ```

### 新增功能 (New Features)

#### 顶板旋转控制 (Shelf Rotation Control)

**`VMR_controlShelfRotate`**
* **中文描述**: 控制货架/顶板旋转到指定角度。
* **Description**: Control shelf/top plate rotation to a specified angle.
* **函数签名**: `std::string VMR_controlShelfRotate(VMR_Handle handle, float shelf_rotate_theta)`
* **参数**: 
  - `shelf_rotate_theta`: 目标旋转角度，单位度 (°)，范围 0-360
* **返回值**: 任务 ID 字符串，失败返回空字符串
## SDK Update v1.2.2
**发布日期**: 2026-04-27
### 修复 (Fixes)

* 修复任务下发返回异常 task_id (空格) 的问题
* 修复关闭手动控制速度失败的问题
