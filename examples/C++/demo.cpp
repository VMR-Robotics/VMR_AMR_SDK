#include <unistd.h>

#include <iostream>
#include <string>
#include <thread>

#include "../../include/VmrSDKApi.h"

void relocateRobot(VMR_Handle handle, double x, double y, double theta);
void sendForwardTwist(VMR_Handle handle, double speed, int duration_ms);
void startMapping(VMR_Handle handle, const std::string& map_name);
void stopMapping(VMR_Handle handle, int wait_seconds);
std::string sendMoveTask(VMR_Handle handle, double x, double y, double theta);

// ================= 回调函数定义 (用于获取状态) =================

// 1. 获取激光数据回调
void onLaserScan(const VmrLaserScan& scan) {
  // 这里为了演示只打印点云数量，实际使用中可以处理 scan.ranges 和
  // scan.intensities
  std::cout << "[回调-激光] 收到激光数据，点云数量: " << scan.laser_scan.size()
            << std::endl;
}

// 2. 获取定位状态回调
void onLocationStatus(const VmrLocationInfo& loc) {
  // status: 0-正常, 1-重定位失败, 2-打滑, 6-重定位中
  std::cout << "[回调-定位] 坐标(x,y): (" << loc.x << ", " << loc.y
            << ") 角度: " << loc.theta << " 状态码: " << loc.status
            << std::endl;
}

// 3. 获取里程计状态回调
void onOdometry(const VmrOdomInfo& odom) {
  std::cout << "[回调-里程计] 坐标(x,y): (" << odom.x << ", " << odom.y
            << ") 线速度: " << odom.vx << "m/s" << std::endl;
}

// 4. 获取电池状态回调
void onBatteryStatus(const VmrBatteryInfo& bat) {
  std::cout << "[回调-电池] 电量占比: " << bat.percentage
            << " 电压: " << bat.voltage << "V" << std::endl;
}

// 5. 获取顶升状态回调
void onLiftStatus(const VmrLiftInfo& lift) {
  std::cout << "[回调-顶升] 当前高度: " << lift.height << "mm" << std::endl;
}

// 6. 获取IMU状态回调状态
void onImuStatus(const VmrImuInfo& imu_data) {
  std::cout << "[回调-IMU] 时间戳:" << imu_data.timestamp_ns
            << " IMU类型:" << imu_data.type
            << " 姿态四元数 x:" << imu_data.orientation.x
            << "y:" << imu_data.orientation.y << "z:" << imu_data.orientation.z
            << "w:" << imu_data.orientation.w
            << "角速度 x:" << imu_data.angular_velocity.x
            << " y:" << imu_data.angular_velocity.y
            << " z:" << imu_data.angular_velocity.z << "线加速度x："
            << imu_data.linear_acceleration.x
            << "y:" << imu_data.angular_velocity.y
            << "z:" << imu_data.angular_velocity.z << std::endl;
}

// 7.获取状态异常回调
void onExceptionStatus(const VmrRobotException& exception_data) {
  // std::cout<< "[回调-异常状态]
  // 时间戳:"<<exception_data.timestamp_ns<<"异常列表："<<exception_data.exceptions<<std::endl;
  std::cout << "[回调-异常状态] 时间戳:" << exception_data.timestamp_ns
            << "异常列表：" << std::endl;
  for (const auto& ex : exception_data.exceptions) {
    std::cout << "  模块: " << ex.module << " 异常码: " << ex.code << std::endl;
  }
}

// 8. 获取导航状态回调
void onMoveStatus(const VmrMoveStatus& st) {
  std::cout << "[回调-导航状态] move_state: " << st.move_state
            << " remaining_time: " << st.remaining_time << std::endl;
  std::cout << "当前路径点数量: " << st.cur_path.size() << std::endl;
  for (size_t i = 0; i < st.cur_path.size(); ++i) {
    std::cout << "  路径点 " << i << ": (x: " << st.cur_path[i].x << ", y: " << st.cur_path[i].y << " ) " << std::endl;
  }
}

// ================= 主程序 =================

void sendForwardTwist(VMR_Handle handle, double speed, int duration_ms) {
  VmrTwistInfo twist;
  twist.linear.x = 0.0;
  twist.linear.y = 0.0;
  twist.angular.z = 0.00;

  twist.linear.x = speed;

  std::cout << "下发速度: 前进 " << speed << " m/s, 持续 "
            << duration_ms / 1000.0 << " 秒..." << std::endl;

  int loop_count = duration_ms / 100;
  for (int i = 0; i < loop_count; ++i) {
    VMR_setRobotTwist(handle, twist);
    usleep(30000);  // 30ms
  }

  twist.linear.x = 0.0;
  std::cout << "停止机器人..." << std::endl;
  VMR_setRobotTwist(handle, twist);
}

void relocateRobot(VMR_Handle handle, double x, double y, double theta) {
  VmrRelocateInfo relocate;
  relocate.timestamp_ns = static_cast<uint64_t>(std::time(nullptr));
  relocate.x = x;
  relocate.y = y;
  relocate.theta = theta;
  VMR_relocate(handle, relocate);
  std::cout << "-----开始重定位-----" << std::endl;
}

void startMapping(VMR_Handle handle, const std::string& map_name) {
  VMR_startMapping(handle, map_name.c_str());
  std::cout << "-----开始建图-----" << std::endl;
}

std::string sendMoveTask(VMR_Handle handle, double x, double y,
                         double theta) {
  VmrPose pose;
  pose.x = x;
  pose.y = y;
  pose.theta = theta;
  std::string task_id = VMR_moveTasks(handle, pose);
  std::cout << "下发任务成功 返回的ID为：" << task_id << std::endl;
  return task_id;
}

bool checekTaskFinished(VMR_Handle handle, const std::string& task_id) {
  VmrTaskResult result = VMR_checkTaskStatus(handle, task_id.c_str());
  if (result.task_result == -1) {
    std::cout << "任务 " << task_id << " 执行中..." << std::endl;
    return false;
  } else {
    if (result.task_result == 0) {
      std::cout << "任务 " << task_id << " 执行成功!" << std::endl;
    } else {
      std::cout << "任务 " << task_id
                << " 执行失败，错误码: " << result.task_result << std::endl;
    }
    return true;
  }
}

int WaitTaskFinished(VMR_Handle handle, const std::string& task_id) {
  VmrTaskResult result;
  while (true) {
    result = VMR_checkTaskStatus(handle, task_id.c_str());
    if (result.task_result == -1) {
      std::cout << "任务 " << task_id << " 执行中..." << std::endl;
      sleep(1);
    } else {
      if (result.task_result == 0) {
        std::cout << "任务 " << task_id << " 执行成功!" << std::endl;
        break;
      } else {
        std::cout << "任务 " << task_id
                  << " 执行失败，错误码: " << result.task_result << std::endl;
        break;
      }
    }
  }
  return result.task_result;
}

int main() {
  std::cout << "正在初始化 SDK..." << std::endl;
  int init_res = VMR_init("192.168.14.91", 9000,"/home/yankun/code/SDK/examples/C++/build/vmr_sdk.log");
  std::cout << "init_res:" << init_res << std::endl;

  if (init_res != 0) {
    std::cerr << "连接机器人失败，请检查网络或配置。" << std::endl;
    return -1;  // 根据需要决定是否退出
  }
  // 2. 创建句柄
  VMR_Handle handle = VMR_Handle_Create();
  std::cout << "句柄创建成功: " << handle << std::endl;
  // 3. 注册回调函数 (开始获取数据)
  std::cout << "正在注册回调函数..." << std::endl;
  // VMR_registerLaserCallback(handle, onLaserScan);       // 注册激光
  // VMR_registerLocationCallback(handle, onLocationStatus); // 注册定位
  // VMR_registerOdomCallback(handle, onOdometry);         // 注册里程计
  // VMR_registerBatteryCallback(handle, onBatteryStatus);   // 注册电池
  // VMR_registerLiftCallback(handle, onLiftStatus);         // 注册顶升
  // VMR_registerImuCallback(handle,  onImuStatus);       //注册IMU
  // VMR_registerExceptionCallback(handle, onExceptionStatus);  // 注册异常
  VMR_registerMoveStatusCallback(handle, onMoveStatus);         // 注册导航状态

  std::cout << "回调注册完成，正在监听数据..." << std::endl;

  // sleep(1);
  // std::string  task_id;
  // 4. 下发速度控制
  //  开启SDK控制速度
  // std::cout <<  VMR_enableSdkCtrlSpeed(handle, true);
  //  std::cout << "\n--- 开始测试速度控制 ---" << std::endl;
  // sendForwardTwist(handle, -0.02, 300000); // 以0.02m/s前进3秒
  //  //关闭SDK控制速度
  //  std::cout <<  VMR_enableSdkCtrlSpeed(handle, false);
  //  sleep(1);
  // //----------------------------测试重定位---------------------
  // relocateRobot(handle, 5.97, 9.25, 0.974);

  //std::cout << VMR_changeMap(handle, "diaoyu0101");
  // //---------------------------测试开始建图----------------------------
  //VMR_startMapping(handle,"aaaaaaaatk");

  //sleep(10);

  // //---------------------------测试停止建图----------------------------
  //VMR_stopMapping(handle);

  // VMR_changeMap(handle, "test_map1");

  // //--------------------------测试下发到点-------------------------------
  //auto task_id =  sendMoveTask(handle, 1.64, -1.39, 0);
  // int task_result = WaitTaskFinished(handle, task_id);

  //--------------------------测试定距移动-------------------------------
  //auto task_id = VMR_moveRelative(handle, 1, 0.0);
  sleep(1);
  //VMR_cancelTask(handle, task_id.c_str());
  // int task_result = WaitTaskFinished(handle, task_id);
  //--------------------------测试原地旋转-------------------------------
  //auto  task_id =  VMR_controlShelfRotate(handle, -90.0);
  //int task_result = WaitTaskFinished(handle, task_id);
  //  6. 销毁资源
  VmrNavTask task;
  task.target_pose.x = 5.0222;
  task.target_pose.y = -1.411;
  task.target_pose.theta = 0;
  task.move_mode = VmrMoveMode::MOVE_MODE_BACKWARD;
  task.forbid_rotation_on_start = true;
  VMR_moveTasks(handle, task);
  // 7. 打开关闭继电器
  //VMR_controlRelay(handle, true); // 打开继电器
   sleep(2); 
  // VMR_controlRelay(handle, false); // 关闭继电器
  //VMR_Handle_Destroy(handle);
  sleep(10000);
  std::cout << "销毁资源" << std::endl;

  sleep(10000);
}
