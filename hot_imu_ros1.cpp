#include <random>

#define BOOST_BIND_GLOBAL_PLACEHOLDERS
#include "ros/ros.h"
#include "sensor_msgs/Imu.h"


static double randDouble(std::mt19937& rng, double lo, double hi)
{
  std::uniform_real_distribution<double> dist(lo, hi);
  return dist(rng);
}

static void fillRandomImu(sensor_msgs::Imu& msg, std::mt19937& rng)
{
  msg.orientation.x = randDouble(rng, -1.0, 1.0);
  msg.orientation.y = randDouble(rng, -1.0, 1.0);
  msg.orientation.z = randDouble(rng, -1.0, 1.0);
  msg.orientation.w = randDouble(rng, -1.0, 1.0);

  msg.angular_velocity.x = randDouble(rng, -10.0, 10.0);
  msg.angular_velocity.y = randDouble(rng, -10.0, 10.0);
  msg.angular_velocity.z = randDouble(rng, -10.0, 10.0);

  msg.linear_acceleration.x = randDouble(rng, -20.0, 20.0);
  msg.linear_acceleration.y = randDouble(rng, -20.0, 20.0);
  msg.linear_acceleration.z = randDouble(rng, -20.0, 20.0);

  for (double& v : msg.orientation_covariance) {
    v = randDouble(rng, 0.0, 1.0);
  }
  for (double& v : msg.angular_velocity_covariance) {
    v = randDouble(rng, 0.0, 1.0);
  }
  for (double& v : msg.linear_acceleration_covariance) {
    v = randDouble(rng, 0.0, 1.0);
  }
}

int main(int argc, char **argv)
{
  /**
   * Publishes sensor_msgs/Imu as fast as possible.
   * Payload fields are filled with random data; only the header is meaningful.
   * Use with `rostopic hz -w 100 imu` to measure publish rate.
   */

  ros::init(argc, argv, "hot_imu_ros1");

  ros::NodeHandle n;
  ros::Publisher pub = n.advertise<sensor_msgs::Imu>("imu", 1000);

  std::mt19937 rng(static_cast<unsigned>(std::random_device{}()));
  sensor_msgs::Imu msg;
  msg.header.frame_id = "imu_link";

  while (ros::ok())
  {
    msg.header.stamp = ros::Time::now();
    fillRandomImu(msg, rng);
    pub.publish(msg);

    ros::spinOnce();
  }

  return 0;
}
