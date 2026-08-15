#include <chrono>
#include <sstream>

#include "miniros/ros.h"
#include "std_msgs/String.hxx"


int main(int argc, char **argv)
{
  /**
   * This node publishes data on the maximum rate. It is expected to occupy 100% of a single CPU core plus 
   * some more for background threads.
   * Use this demo with `rostopic hz -w 100 shout` to measure final performance.
   * It can also be used with perf to determine bottlenecks in publishing pipeline.
   */

  miniros::init(argc, argv, "screamer_miniros");

  miniros::NodeHandle n;
  miniros::Publisher pub = n.advertise<std_msgs::String>("shout", 1000);

  std_msgs::String msg;

  int count = 0;
  while (miniros::ok())
  {

    std::stringstream ss;
    ss << "hello world " << count;
    msg.data = ss.str();
    pub.publish(msg);

    miniros::spinOnce();
    ++count;
  }

  return 0;
}
