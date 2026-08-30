cmake_minimum_required(VERSION 3.0.2)
project(miniros_benchmark)
set(CMAKE_CXX_STANDARD 17)

# Make sure miniros does not go into catkin, or several libraries can be mixed in unexpected way.
find_package(catkin REQUIRED COMPONENTS roscpp sensor_msgs)

find_package(miniros REQUIRED)

if (NOT TARGET miniros::roscxx)
  message(FATAL_ERROR "miniros::roscxx was not imported by find_package(miniros).")
endif()

###################################
## catkin specific configuration ##
###################################
## The catkin_package macro generates cmake config files for your package
## Declare things to be passed to dependent projects
## INCLUDE_DIRS: uncomment this if your package contains header files
## LIBRARIES: libraries you create in this project that dependent projects also need
## CATKIN_DEPENDS: catkin_packages dependent projects also need
## DEPENDS: system dependencies of this project that dependent projects also need
catkin_package(
#  INCLUDE_DIRS include
#  LIBRARIES miniros_benchmark
#  CATKIN_DEPENDS roscpp
#  DEPENDS system_lib
)

###########
## Build ##
###########

include_directories(${catkin_INCLUDE_DIRS})
include_directories(${MINIROS_INCLUDE_DIRS} ${MINIROS_GENERATED_INCLUDE_DIRS})

add_executable(talker_miniros talker_miniros.cpp)
target_link_libraries(talker_miniros miniros::roscxx)

add_executable(talker_ros1 talker_ros1.cpp)
target_link_libraries(talker_ros1 ${catkin_LIBRARIES})

add_executable(screamer_miniros screamer_miniros.cpp)
target_link_libraries(screamer_miniros miniros::roscxx)

add_executable(screamer_ros1 screamer_ros1.cpp)
target_link_libraries(screamer_ros1 ${catkin_LIBRARIES})

add_executable(hot_imu_miniros hot_imu_miniros.cpp)
target_link_libraries(hot_imu_miniros miniros::roscxx)

add_executable(hot_imu_ros1 hot_imu_ros1.cpp)
target_link_libraries(hot_imu_ros1 ${catkin_LIBRARIES})

add_executable(imu_hz_miniros imu_hz_miniros.cpp)
target_link_libraries(imu_hz_miniros miniros::roscxx)

add_executable(imu_hz_ros1 imu_hz_ros1.cpp)
target_link_libraries(imu_hz_ros1 ${catkin_LIBRARIES})

#############
## Install ##
#############

# all install targets should use catkin DESTINATION variables
# See http://ros.org/doc/api/catkin/html/adv_user_guide/variables.html


# Mark libraries for installation
# See http://docs.ros.org/melodic/api/catkin/html/howto/format1/building_libraries.html
install(TARGETS talker_miniros talker_ros1 screamer_miniros screamer_ros1 hot_imu_miniros hot_imu_ros1 imu_hz_miniros imu_hz_ros1
   ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
   LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
   RUNTIME DESTINATION ${CATKIN_GLOBAL_BIN_DESTINATION}
)
