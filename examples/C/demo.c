#include "../../include/VmrSDK_C.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

// ================= 回调函数定义 (用于获取状态) =================

// 1. 获取激光数据回调
void onLaserScan(const VmrLaserScan_C* scan) {
    if (scan) {
        printf("[回调-激光] 收到激光数据，点云数量: %u, FrameID: %s\n", 
               scan->point_count, scan->frame_id);
    }
}

// 2. 获取定位状态回调
void onLocationStatus(const VmrLocationInfo_C* loc) {
    if (loc) {
        printf("[回调-定位] 坐标(x,y): (%.3f, %.3f) 角度: %.3f 状态码: %d\n", 
               loc->x, loc->y, loc->theta, loc->status);
    }
}

// 3. 获取里程计状态回调
void onOdometry(const VmrOdomInfo_C* odom) {
    if (odom) {
        printf("[回调-里程计] 坐标(x,y): (%.3f, %.3f) 线速度: %.3fm/s\n", 
               odom->x, odom->y, odom->vx);
    }
}

// 4. 获取电池状态回调
void onBatteryStatus(const VmrBatteryInfo_C* bat) {
    if (bat) {
        printf("[回调-电池] 电量: %.1f%% 电压: %.2fV SN: %s\n", 
               bat->percentage, bat->voltage, bat->serial_number);
    }
}

// 5. 获取顶升状态回调
void onLiftStatus(const VmrLiftInfo_C* lift) {
    if (lift) {
        printf("[回调-顶升] 当前高度: %dmm\n", lift->height);
    }
}

// 6. 获取IMU状态回调
void onImuStatus(const VmrImuInfo_C* imu_data) {
    if (imu_data) {
        printf("[回调-IMU] 时间戳:%lu 类型:%d 角速度(x,y,z): (%.2f, %.2f, %.2f)\n",
               imu_data->timestamp_ns, imu_data->type,
               imu_data->angular_velocity.x, 
               imu_data->angular_velocity.y, 
               imu_data->angular_velocity.z);
    }
}

// 7. 获取异常回调
void onExceptionStatus(const VmrRobotException_C* exception_data) {
    if (exception_data) {
        printf("[回调-异常状态] 时间戳:%lu 异常数量：%u\n", 
               exception_data->timestamp_ns, exception_data->count);
    }
}

// ================= 辅助函数封装 =================

void sendForwardTwist(VMR_Handle handle, double speed, int duration_ms) {
    VmrTwistInfo_C twist = {0}; // 初始化为0
    
    // 设置速度
    twist.linear.x = speed;

    printf("下发速度: 前进 %.2f m/s, 持续 %.2f 秒...\n", speed, duration_ms / 1000.0);

    int loop_count = duration_ms / 100;
    for(int i = 0; i < loop_count; ++i) {
        VMR_setRobotTwist(handle, &twist);
        usleep(100000); // 100ms
    }

    // 停止
    twist.linear.x = 0.0;
    printf("停止机器人...\n");
    VMR_setRobotTwist(handle, &twist);
}

void relocateRobot(VMR_Handle handle, double x, double y, double theta) {
    VmrRelocateInfo_C relocate;
    relocate.timestamp_ns = (uint64_t)time(NULL);
    relocate.x = (float)x;
    relocate.y = (float)y;
    relocate.theta = (float)theta;

    char task_id[64] = {0};
    int ret = VMR_relocate(handle, &relocate, task_id, sizeof(task_id));
    if (ret == 0) {
        printf("-----开始重定位成功 (TaskID: %s)-----\n", task_id);
    } else {
        printf("-----开始重定位失败-----\n");
    }
}

void startMapping(VMR_Handle handle, const char* map_name) {
    char task_id[64] = {0};
    int ret = VMR_startMapping(handle, map_name, task_id, sizeof(task_id));
    if (ret == 0) {
        printf("-----开始建图成功 (TaskID: %s)-----\n", task_id);
    } else {
        printf("-----开始建图失败-----\n");
    }
}

void sendMoveTask(VMR_Handle handle, double x, double y, double theta) {
    VmrPose_C pose;
    pose.x = x;
    pose.y = y;
    pose.theta = theta;

    char task_id[64] = {0};
    int ret = VMR_moveTasks(handle, &pose, task_id, sizeof(task_id));
    
    if (ret == 0) {
        printf("下发导航任务成功 返回的ID为：%s\n", task_id);
    } else {
        printf("下发导航任务失败\n");
    }
}

// ================= 主程序 =================

int main() {
    printf("正在初始化 SDK...\n");
    int init_res = VMR_init("/home/yankun/code/SDK/config/vmr_sdk.ini"); 
    printf("init_res: %d\n", init_res);

    if (init_res != 0) { 
        fprintf(stderr, "连接机器人失败，请检查网络或配置。\n");
        return -1; // 根据需要决定是否退出
    }

    // 2. 创建句柄
    VMR_Handle handle = VMR_Handle_Create();
    printf("句柄创建成功: %d\n", handle);

    // 3. 注册回调函数
    printf("正在注册回调函数...\n");
    VMR_registerLaserCallback(handle, onLaserScan);       // 注册激光
    VMR_registerLocationCallback(handle, onLocationStatus); // 注册定位
    VMR_registerOdomCallback(handle, onOdometry);         // 注册里程计
    VMR_registerBatteryCallback(handle, onBatteryStatus);   // 注册电池
    VMR_registerLiftCallback(handle, onLiftStatus);         // 注册顶升    
    VMR_registerImuCallback(handle,  onImuStatus);       // 注册IMU
    VMR_registerExceptionCallback(handle, onExceptionStatus); // 注册异常

    printf("回调注册完成，正在监听数据...\n");

    sleep(2);

    // 4. 功能测试区域 (根据需要取消注释)
    
    // --- 测试速度控制 ---
    // char task_id[64] = {0};
    // int ret = VMR_enableSdkCtrlSpeed(handle, true, task_id, sizeof(task_id));
    // printf("\n--- 开始测试速度控制 ---\n");
    // sendForwardTwist(handle, 0.2, 3000); 
    // int ret = VMR_enableSdkCtrlSpeed(handle, false, task_id, sizeof(task_id));

    // --- 测试重定位 ---
    // relocateRobot(handle, 5.97, 9.25, 0.974);

    // --- 测试开始建图 ---
    // startMapping(handle, "test_map");
    // sleep(10);
    // char stop_tid[64];
    // VMR_stopMapping(handle, stop_tid, 64);

    // --- 测试下发到点 ---
    // sendMoveTask(handle, 0.517, 0.968, 1.484);
    //--------------------------测试定距移动-------------------------------
    //  VMR_moveRelative(handle, 0.1, -90.0,task_id, sizeof(task_id));
    
    //--------------------------测试原地旋转-------------------------------
    //  VMR_rotateInPlace(handle, -90.0,task_id, sizeof(task_id));
    // 6. 销毁资源
    printf("准备销毁资源...\n");
    VMR_Handle_Destroy(handle);
    printf("资源已销毁\n");
    return 0;
}