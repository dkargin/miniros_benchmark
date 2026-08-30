# A collection of network benchmarks for MiniROS and ROS #

This repository contains benchmarks for both ROS1/roscpp and (MiniROS)[https://github.com/dkargin/miniroscpp] clients


## Talker benchmark ##

This benchmark measures time to set up and register node.

 - **talker_miniros.cpp** - demo with MiniROS client.
 - **talker_ros1** - demo with ROS1 client.
 - **screamer_miniros.cpp** - bencmark which sends messages on maximum rate. Used to test bottlenecks in high-rate publishing.
 - **screamer_ros1.cpp** - bencmark which sends messages on maximum rate. Used to test bottlenecks in high-rate publishing.
 - **hot_imu_miniros.cpp** - same as screamer, but publishes `sensor_msgs/Imu` with random payload (valid header).
 - **hot_imu_ros1.cpp** - ROS1 counterpart of `hot_imu_miniros`.
 - **imu_hz_miniros.cpp** - MiniROS subscriber on `imu`; prints packets/s over a sliding window (~2 s or 100k samples).
 - **imu_hz_ros1.cpp** - ROS1 counterpart of `imu_hz_miniros`.


Results with master hosted on a local machine. 

screamer_ros1.cpp

```
average rate: 722149.732
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 724670.325
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 734931.143
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 699050.667
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 712240.302
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 624415.182
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 709805.292
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 715924.303
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 696704.859
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 732338.794
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
average rate: 742819.492
	min: 0.000s max: 0.000s std dev: 0.00000s window: 100
```


```
average rate: 633521.272
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 681873.018
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 676478.801
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 685891.258
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 697189.633
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 675497.291
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 678230.770
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 652258.670
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 686003.552
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 685330.340
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 653887.281
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 688596.499
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 675715.158
	min: 0.000s max: 0.000s std dev: 0.00000s window: 1000
average rate: 676588.034
```