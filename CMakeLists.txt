# CMakeLists.txt : CMake project for Piskvorky

cmake_minimum_required (VERSION 3.8)

project ("Piskvorky")

# Add source to this project's executable.
add_executable (Piskvorky "Piskvorky.cpp" "Piskvorky.h" "Plocha.h" "Plocha.cpp" "Hraci.h" "Hraci.cpp" "Pocitac.h" "Pocitac.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Piskvorky PROPERTY CXX_STANDARD 20)
endif()
