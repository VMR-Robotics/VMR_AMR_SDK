#include "../../include/VmrSDK_C.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

// ================= Callback Function Definitions (for status acquisition) =================

// 1. Laser data callback
void onLaserScan(const VmrLaserScan_C* scan) {
    if (scan) {
        // In actual use, scan->ranges and scan->intensities can be processed
        printf("[Callback-Laser] Received laser data, number of points: %u, FrameID: %s\n", 
               scan->point_count, scan->frame_id);
    }
}

// 2. Localization status callback
void onLocationStatus(const VmrLocationInfo_C* loc) {
    // status: 0-Normal, 1-Relocalization failed, 2-Slippage, 6-Relocalizing
    if (loc) {
        printf("[Callback-Localization] Coordinates(x,y): (%.3f, %.3f) Angle: %.3f Status code: %d\n", 
               loc->x, loc->y, loc->theta, loc->status);
    }
}

// 3. Odometry status callback
void onOdometry(const VmrOdomInfo_C* odom) {
    if (odom) {
        printf("[Callback-Odometry] Coordinates(x,y): (%.3f, %.3f) Linear velocity: %.3fm/s\n", 
               odom->x, odom->y, odom->vx);
    }
}

// 4. Battery status callback
void onBatteryStatus(const VmrBatteryInfo_C* bat) {
    if (bat) {
        printf("[Callback-Battery] Power level: %.1f%% Voltage: %.2fV SN: %s\n", 
               bat->percentage, bat->voltage, bat->serial_number);
    }
}

// 5. Lift status callback
void onLiftStatus(const VmrLiftInfo_C* lift) {
    if (lift) {
        printf("[Callback-Lift] Current height: %dmm\n", lift->height);
    }
}

// 6. IMU status callback
void onImuStatus(const VmrImuInfo_C* imu_data) {
    if (imu_data) {
        printf("[Callback-IMU] Timestamp:%lu Type:%d AngVel(x,y,z): (%.2f, %.2f, %.2f)\n",
               imu_data->timestamp_ns, imu_data->type,
               imu_data->angular_velocity.x, 
               imu_data->angular_velocity.y, 
               imu_data->angular_velocity.z);
    }
}

// 7. Exception status callback
void onExceptionStatus(const VmrRobotException_C* exception_data) {
    if (exception_data) {
        printf("[Callback-Exception Status] Timestamp:%lu Exception count: %u\n", 
               exception_data->timestamp_ns, exception_data->count);
    }
}

// ================= Helper Functions =================

void sendForwardTwist(VMR_Handle handle, double speed, int duration_ms) {
    VmrTwistInfo_C twist = {0}; // Initialize to 0
    
    // Set linear velocity x
    twist.linear.x = (float)speed;

    printf("Issuing speed command: Move forward at %.2f m/s, duration %.2f seconds...\n", 
           speed, duration_ms / 1000.0);

    int loop_count = duration_ms / 100;
    for (int i = 0; i < loop_count; ++i) {
        VMR_setRobotTwist(handle, &twist);
        usleep(100000); // 100ms
    }

    // Stop
    twist.linear.x = 0.0f;
    printf("Stopping the robot...\n");
    VMR_setRobotTwist(handle, &twist);
}

void relocateRobot(VMR_Handle handle, double x, double y, double theta) {
    VmrRelocateInfo_C relocate;
    relocate.timestamp_ns = (uint64_t)time(NULL);
    relocate.x = (float)x;
    relocate.y = (float)y;
    relocate.theta = (float)theta;

    char task_id[64] = {0};
    printf("----- Starting relocalization -----\n");
    int ret = VMR_relocate(handle, &relocate, task_id, sizeof(task_id));
    if (ret == 0) {
        printf("Relocalization task started (TaskID: %s)\n", task_id);
    } else {
        printf("Failed to start relocalization task\n");
    }
}

void startMapping(VMR_Handle handle, const char* map_name) {
    char task_id[64] = {0};
    printf("----- Starting mapping -----\n");
    int ret = VMR_startMapping(handle, map_name, task_id, sizeof(task_id));
    if (ret == 0) {
        printf("Mapping started (TaskID: %s)\n", task_id);
    } else {
        printf("Failed to start mapping\n");
    }
}

void stopMapping(VMR_Handle handle, int wait_seconds) {
    char task_id[64] = {0};
    int ret = VMR_stopMapping(handle, task_id, sizeof(task_id));
    if (ret == 0) {
        printf("Mapping stopped (TaskID: %s)\n", task_id);
    } else {
        printf("Failed to stop mapping\n");
    }

    printf("Continuing to monitor data for %d seconds...\n", wait_seconds);
    sleep(wait_seconds);
}

void sendMoveTask(VMR_Handle handle, double x, double y, double theta) {
    VmrPose_C pose;
    pose.x = x;
    pose.y = y;
    pose.theta = theta;

    char task_id[64] = {0};
    int ret = VMR_moveTasks(handle, &pose, task_id, sizeof(task_id));
    
    if (ret == 0) {
        printf("Point-to-point movement task issued successfully. Returned ID: %s\n", task_id);
    } else {
        printf("Failed to issue movement task\n");
    }
}

// ================= Main Program =================

int main() {
    printf("Initializing SDK...\n");
    // Please update the path to your actual configuration file
    int init_res = VMR_init("/home/fr1511b/src/hontai/config/vmr_sdk.ini"); 
    printf("init_res: %d\n", init_res);

    if (init_res != 0) { 
        fprintf(stderr, "Failed to connect to the robot. Please check the network or configuration.\n");
        return -1; // Uncomment to exit on failure
    }

    // 2. Create handle
    VMR_Handle handle = VMR_Handle_Create();
    printf("Handle created successfully: %d\n", handle);

    // 3. Register callback functions (start acquiring data)
    printf("Registering callback functions...\n");
    VMR_registerLaserCallback(handle, onLaserScan);       // Register laser callback
    VMR_registerLocationCallback(handle, onLocationStatus); // Register localization callback
    VMR_registerOdomCallback(handle, onOdometry);         // Register odometry callback
    VMR_registerBatteryCallback(handle, onBatteryStatus);   // Register battery callback
    VMR_registerLiftCallback(handle, onLiftStatus);         // Register lift callback    
    VMR_registerImuCallback(handle,  onImuStatus);        // Register IMU callback
    VMR_registerExceptionCallback(handle, onExceptionStatus); // Register exception callback

    printf("Callback registration completed, monitoring data...\n");

    sleep(2);

    // 4. Functional Testing Area (Uncomment as needed)
    
    // --- Test Speed Control ---
    // char task_id[64] = {0};
    // int ret = VMR_enableSdkCtrlSpeed(handle, true, task_id, sizeof(task_id));
    // printf("\n--- Starting speed control test ---\n");
    // sendForwardTwist(handle, 0.2, 3000); 
    // int ret = VMR_enableSdkCtrlSpeed(handle, false, task_id, sizeof(task_id));

    // --- Test Relocalization ---
    // relocateRobot(handle, 5.97, 9.25, 0.974);

    // --- Test Mapping ---
    // startMapping(handle, "test_map");
    // sleep(10);
    // stopMapping(handle, 3);

    // --- Test Switch Map ---
    // char map_tid[64];
    // VMR_changeMap(handle, "test_map1", map_tid, 64);

    // --- Test Move Task ---
    // sendMoveTask(handle, 0.517, 0.968, 1.484);

    // 6. Destroy resources
    printf("Destroying resources...\n");
    VMR_Handle_Destroy(handle);
    printf("Resources destroyed.\n");

    return 0;
}