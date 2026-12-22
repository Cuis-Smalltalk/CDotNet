cmake_minimum_required(VERSION 3.18)
project(ctonet CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)

# nethost, the static library that finds the installed .NET, comes with the .NET SDK
if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|ARM64|aarch64")
  set(ARCH arm64)
else()
  set(ARCH x64)
endif()
if(WIN32)
  set(RID win-${ARCH})
elseif(APPLE)
  set(RID osx-${ARCH})
else()
  set(RID linux-${ARCH})
endif()

execute_process(COMMAND dotnet --list-sdks OUTPUT_VARIABLE DOTNET_SDKS)
string(REGEX MATCH "\\[([^]]+)\\]" _ "${DOTNET_SDKS}")
file(TO_CMAKE_PATH "${CMAKE_MATCH_1}/../packs/Microsoft.NETCore.App.Host.${RID}" HOST_PACK)
file(GLOB NETHOST_DIRS "${HOST_PACK}/*/runtimes/${RID}/native")
if(NOT NETHOST_DIRS)
  message(FATAL_ERROR "nethost not found in ${HOST_PACK}")
endif()
list(SORT NETHOST_DIRS COMPARE NATURAL)
list(GET NETHOST_DIRS -1 NETHOST_DIR)
message(STATUS "NETHOST_DIR = ${NETHOST_DIR}")

add_library(ctonet SHARED CtoNET.cpp DotNETCoreLoader.cpp DotNETFrameworkLoader.cpp)
target_include_directories(ctonet PRIVATE ${NETHOST_DIR})
target_compile_definitions(ctonet PRIVATE NETHOST_USE_AS_STATIC)
target_link_libraries(ctonet PRIVATE
  ${NETHOST_DIR}/${CMAKE_STATIC_LIBRARY_PREFIX}$<$<BOOL:${WIN32}>:lib>nethost${CMAKE_STATIC_LIBRARY_SUFFIX}
  ${CMAKE_DL_LIBS})

# Test program
add_executable(ctonet_test test/main.cpp)
target_include_directories(ctonet_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ctonet_test ctonet)
enable_testing()
add_test(NAME ctonet_test COMMAND ctonet_test WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
if(WIN32)
  add_test(NAME ctonet_test_framework COMMAND ctonet_test framework WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
endif()
