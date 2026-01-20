#include "../../include/VmrSDKApi.h"
#include <iostream>
#include <string>
#include <thread>
#include <unistd.h>
void relocateRobot(VMR_Handle handle, double x, double y, double theta);
void sendForwardTwist(VMR_Handle handle, double speed, int duration_ms);
void startMapping(VMR_Handle handle, const std::string &map_name);
void stopMapping(VMR_Handle handle, int wait_seconds);
std::string sendMoveTask(VMR_Handle handle, double x, double y, double theta);
// ================= Callback Function Definitions (for status acquisition)
// =================
// 1. Laser data callback
void onLaserScan(const VmrLaserScan &scan) {
  // For demonstration purposes, only the number of point clouds is printed
  // here; in actual use, scan.ranges and scan.intensities can be processed
  std::cout << "[Callback-Laser] Received laser data, number of point clouds: "
            << scan.laser_scan.size() << std::endl;
}
// 2. Localization status callback
void onLocationStatus(const VmrLocationInfo &loc) {
  // status: 0-Normal, 1-Relocalization failed, 2-Slippage, 6-Relocalizing
  std::cout << "[Callback-Localization] Coordinates(x,y): (" << loc.x << ", "
            << loc.y << ") Angle: " << loc.theta
            << " Status code: " << loc.status << std::endl;
}
// 3. Odometry status callback
void onOdometry(const VmrOdomInfo &odom) {
  std::cout << "[Callback-Odometry] Coordinates(x,y): (" << odom.x << ", "
            << odom.y << ") Linear velocity: " << odom.vx << "m/s" << std::endl;
}
// 4. Battery status callback
void onBatteryStatus(const VmrBatteryInfo &bat) {
  std::cout << "[Callback-Battery] Power level: " << bat.percentage
            << "% Voltage: " << bat.voltage << "V" << std::endl;
}
// 5. Lift status callback
void onLiftStatus(const VmrLiftInfo &lift) {
  std::cout << "[Callback-Lift] Current height: " << lift.height << "mm"
            << std::endl;
}
// 6. IMU status callback
void onImuStatus(const VmrImuInfo &imu_data) {
  std::cout << "[Callback-IMU] Timestamp:" << imu_data.timestamp_ns
            << " IMU type:" << imu_data.type
            << " Attitude quaternion x:" << imu_data.orientation.x
            << "y:" << imu_data.orientation.y << "z:" << imu_data.orientation.z
            << "w:" << imu_data.orientation.w
            << " Angular velocity x:" << imu_data.angular_velocity.x
            << " y:" << imu_data.angular_velocity.y
            << " z:" << imu_data.angular_velocity.z
            << " Linear acceleration x:" << imu_data.linear_acceleration.x
            << "y:" << imu_data.angular_velocity.y
            << "z:" << imu_data.angular_velocity.z << std::endl;
}
// 7. Exception status callback
void onExceptionStatus(const VmrRobotException &exception_data) {
  // std::cout<< "[Callback-Exception Status]
  // Timestamp:"<<exception_data.timestamp_ns<<" Exception
  // list:"<<exception_data.exceptions<<std::endl;
  std::cout << "[Callback-Exception Status] Timestamp:"
            << exception_data.timestamp_ns << " Exception list:" << std::endl;
}
// ================= Main Program =================
int main() {
  // 1. Initialize SDK
  // Pass the configuration file path; if an empty string "" is passed, it will
  // connect to 127.0.0.1:9000 by default
  std::cout << "Initializing SDK..." << std::endl;
  int init_res = VMR_init("/home/yankun/code/SDK/config/vmr_sdk.ini");
  std::cout << "init_res:" << init_res << std::endl;
  if (init_res != 0) {
    std::cerr << "Failed to connect to the robot. Please check the network or "
                 "configuration."
              << std::endl;
    return -1;// Decide whether to exit as needed
  }
  // 2. Create handle
  VMR_Handle handle = VMR_Handle_Create();
  std::cout << "Handle created successfully: " << handle << std::endl;
  // 3. Register callback functions (start acquiring data)
  std::cout << "Registering callback functions..." << std::endl;
  VMR_registerLaserCallback(handle, onLaserScan); // Register laser callback
  VMR_registerLocationCallback(
      handle, onLocationStatus); // Register localization callback
  VMR_registerOdomCallback(handle, onOdometry); // Register odometry callback
  VMR_registerBatteryCallback(handle,
                              onBatteryStatus);   // Register battery callback
  VMR_registerLiftCallback(handle, onLiftStatus); // Register lift callback
  VMR_registerImuCallback(handle, onImuStatus);   // Register IMU callback
  VMR_registerExceptionCallback(
      handle, onExceptionStatus); // Register exception callback
  std::cout << "Callback registration completed, monitoring data..."
            << std::endl;
  // Pause for 2 seconds to observe the callback data output to the console
  //sleep(2);
  // 4. Issue speed control command
  //  strart SDK control Speed
  //  std::cout <<  VMR_enableSdkCtrlSpeed(handle, true);
  // std::cout << "\n--- Starting speed control test ---" << std::endl;
  // sendForwardTwist(handle, 0.02, 3000); // Move forward at 0.2m/s for 3 seconds
  //  stop SDK control Speed
  //  std::cout <<  VMR_enableSdkCtrlSpeed(handle, false);
  //---------------------------- Test relocalization ---------------------
  //relocateRobot(handle, 5.97, 9.25, 0.974);

  //--------------------------- Test start mapping ----------------------------
  //VMR_startMapping(handle, "test_map");
  //startMapping(handle, "test_map");

  //-------------------------- Test stop mapping ----------------------------
  //stopMapping(handle, 3);

  //-------------------------- Test switch map ---------------------------------
  //VMR_changeMap(handle, "test_map1");

  //-------------------------- Test issue point-to-point movement task
  //sendMoveTask(handle, 0.517, 0.968, 1.484);

  // 6. Destroy resources
  //VMR_Handle_Destroy(handle);
  //std::cout << "Resources destroyed" << std::endl;
  sleep(1);
}
void sendForwardTwist(VMR_Handle handle, double speed, int duration_ms) {
  VmrTwistInfo twist;
  twist.linear.x = 0.0;
  twist.linear.y = 0.0;
  twist.linear.z = 0.0;
  twist.angular.x = 0.0;
  twist.angular.y = 0.0;
  twist.angular.z = 0.0;
  twist.linear.x = speed;
  std::cout << "Issuing speed command: Move forward at " << speed
            << " m/s, duration " << duration_ms / 1000.0 << " seconds..."
            << std::endl;
  int loop_count = duration_ms / 100;
  for (int i = 0; i < loop_count; ++i) {
    VMR_setRobotTwist(handle, twist);
    usleep(100000); // 100ms
  }
  twist.linear.x = 0.0;
  std::cout << "Stopping the robot..." << std::endl;
  VMR_setRobotTwist(handle, twist);
}
void relocateRobot(VMR_Handle handle, double x, double y, double theta) {
  VmrRelocateInfo relocate;
  relocate.timestamp_ns = static_cast<uint64_t>(std::time(nullptr));
  relocate.x = x;
  relocate.y = y;
  relocate.theta = theta;
  VMR_relocate(handle, relocate);
  std::cout << "----- Starting relocalization -----" << std::endl;
}
void startMapping(VMR_Handle handle, const std::string &map_name) {
  VMR_startMapping(handle, map_name.c_str());
  std::cout << "----- Starting mapping -----" << std::endl;
}
void stopMapping(VMR_Handle handle, int wait_seconds) {
  VMR_stopMapping(handle);
  std::cout << "\nMapping completed, continuing to monitor data for "
            << wait_seconds << " seconds..." << std::endl;
  sleep(wait_seconds);
}
std::string sendMoveTask(VMR_Handle handle, double x, double y, double theta) {
  VmrPose pose;
  pose.x = x;
  pose.y = y;
  pose.theta = theta;
  std::string task_id = VMR_moveTasks(handle, pose);
  std::cout << "Point-to-point movement task issued successfully. Returned ID: "
            << task_id << std::endl;
  return task_id;
}

