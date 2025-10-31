#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <nav_msgs/Odometry.h>
#include <vector>
#include <cmath>

// 全局变量
std::vector<std::vector<double>> goals = {
    {-5.0, -5.0, 0.0, 1.0},
    {-5.0, 5.0, 0.0, 1.0},
    {5.0, -5.0, 0.0, 1.0},
    {5.0, 5.0, 0.0, 1.0},
    {0.0, 0.0, 0.0, 1.0},
};

int current_goal_index = 0; // 当前目标点的索引
geometry_msgs::Pose current_pose; // 当前位姿
bool is_arrive = false; // 是否到达目标点
double dist_to_goal = 99999;

// 函数：发送单个目标点
void sendGoal(const int current_goal_index, ros::Publisher &pub)
{
    geometry_msgs::PoseStamped goal;
    goal.header.frame_id = "map"; // 使用地图坐标系
    goal.header.stamp = ros::Time::now();

    goal.pose.position.x = goals[current_goal_index][0];
    goal.pose.position.y = goals[current_goal_index][1];
    goal.pose.orientation.z = goals[current_goal_index][2];
    goal.pose.orientation.w = goals[current_goal_index][3];

    pub.publish(goal);
    ROS_INFO("Sent goal: x = %f, y = %f", goal.pose.position.x, goal.pose.position.y);
}

// 回调函数：处理里程计信息
void odom_callback(const geometry_msgs::PoseStamped::ConstPtr &msg)
{
    current_pose.position.x = msg->pose.position.x; // 更新当前位姿
    current_pose.position.y = msg->pose.position.y; // 更新当前位姿
    current_pose.position.z = msg->pose.position.z; // 更新当前位姿

    dist_to_goal = std::hypot(
        current_pose.position.x - goals[current_goal_index][0],
        current_pose.position.y - goals[current_goal_index][1]);

    ROS_INFO("current_pose.position.x: %0.2f", current_pose.position.x);
    ROS_INFO("current_pose.position.y: %0.2f", current_pose.position.y);
    ROS_INFO("dist_to_goal: %0.2f", dist_to_goal);
    ROS_INFO("goals[current_goal_index][0]: %0.2f", goals[current_goal_index][0]);
    ROS_INFO("goals[current_goal_index][1]: %0.2f", goals[current_goal_index][1]);

    if (dist_to_goal < 0.5) // 设置距离阈值，比如0.5米
    {
        ROS_INFO("Reached goal: x = %f, y = %f", goals[current_goal_index][0], goals[current_goal_index][1]);
		ROS_INFO("current_pose.position.x: %0.2f", current_pose.position.x);
    ROS_INFO("current_pose.position.y: %0.2f", current_pose.position.y);
    ROS_INFO("dist_to_goal: %0.2f", dist_to_goal);
    ROS_INFO("goals[current_goal_index][0]: %0.2f", goals[current_goal_index][0]);
    ROS_INFO("goals[current_goal_index][1]: %0.2f", goals[current_goal_index][1]);
        is_arrive = true;
    }
}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "send_goals_node");
    ros::NodeHandle nh;

    ros::Publisher goal_pub = nh.advertise<geometry_msgs::PoseStamped>("/move_base_simple/goal", 10);
    ros::Subscriber odom_sub = nh.subscribe("/drone_0_odom_visualization/pose", 1000, odom_callback);
		ros::Rate loop_rate(10);
    while (ros::ok() && current_goal_index < goals.size())
    {
        if (is_arrive)
        {
            current_goal_index++; // 访问下一个目标点
            if (current_goal_index < goals.size())
            {
                ROS_INFO("Moving to next goal...");
                is_arrive = false;
                sendGoal(current_goal_index, goal_pub);
            }
            else
            {
                ROS_INFO("All goals have been reached.");
								return 0;
            }
        }
        else if (current_goal_index == 0)
        {
            // 如果是第一个目标点，直接发送
            ROS_INFO("Sending first goal...  dist_to_goal is: %0.2f", dist_to_goal);
            sendGoal(current_goal_index, goal_pub);
        }

        ros::spinOnce();
				loop_rate.sleep();
    }

    return 0;
}
