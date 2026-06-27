# CMakeList.txt : CMake project for platformer_test, include source and define
# project specific logic here.
#

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(SDL3_mixer REQUIRED)

# Add source to this project's executable.
add_executable (platformer_test "platformer_test.cpp" "Animation.hpp" "Timer.hpp" "GameObject.hpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET platformer_test PROPERTY CXX_STANDARD 20)
endif()

target_link_libraries(platformer_test PRIVATE SDL3::SDL3 SDL3_image::SDL3_image SDL3_mixer::SDL3_mixer)
target_include_directories(platformer_test PRIVATE "ext/")
