#include "miniros/ros.h"
#include "sensor_msgs/Imu.hxx"
#include "sliding_window_hz.h"

int main(int argc, char** argv)
{
  miniros::init(argc, argv, "imu_hz_miniros");
  miniros::NodeHandle n;

  double window_sec = 2.0;
  int max_records = 100000;
  double print_period = 1.0;
  n.param("window", window_sec, 2.0);
  n.param("max_records", max_records, 100000);
  n.param("print_period", print_period, 1.0);
  if (window_sec <= 0.0)
    window_sec = 2.0;
  if (max_records < 2)
    max_records = 100000;
  if (print_period <= 0.0)
    print_period = 1.0;

  SlidingWindowHz rate(window_sec, static_cast<std::size_t>(max_records));
  int64_t last_print_ns = 0;
  const int64_t print_period_ns = static_cast<int64_t>(print_period * 1e9);

  auto cb = [&](const sensor_msgs::Imu::ConstPtr&) {
    const int64_t now = SlidingWindowHz::nowNs();
    rate.note(now);
    if (last_print_ns != 0 && now - last_print_ns < print_period_ns)
      return;
    last_print_ns = now;
    if (auto hz = rate.hz()) {
      MINIROS_INFO("average rate: %.3f\n\twindow: %.3fs  samples: %zu",
                   *hz, rate.spanSec(), rate.size());
    }
  };

  miniros::Subscriber sub = n.subscribe<sensor_msgs::Imu>("imu", 10000, cb);
  MINIROS_INFO("Listening on %s (window=%.3fs, max_records=%d)",
               sub.getTopic().c_str(), window_sec, max_records);
  miniros::spin();
  return 0;
}
