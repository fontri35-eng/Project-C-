cmake_minimum_required(VERSION 3.15)
project(geometry LANGUAGES CXX)
add_library(geometry src/primitives.cpp src/polygon.cpp src/ellipse.cpp src/rectangle.cpp src/triangle.cpp)
target_include_directories(geometry PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(geometry PUBLIC cxx_std_17)

add_executable(geometry_cli app/main.cpp app/scene.cpp)
target_link_libraries(geometry_cli PRIVATE geometry)

include(CTest)
if(BUILD_TESTING)
  add_executable(geometry_test tests/geometry_test.cpp app/scene.cpp)
  target_link_libraries(geometry_test PRIVATE geometry)
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/test-data")
  add_test(NAME geometry_test COMMAND geometry_test
           WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/test-data")
endif()
