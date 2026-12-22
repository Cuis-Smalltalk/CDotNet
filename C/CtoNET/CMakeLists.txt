cmake_minimum_required(VERSION 3.15)
project(dotnet_host CXX)

set(CMAKE_CXX_STANDARD 17)

# Find dotnet root path
execute_process(
  COMMAND dotnet --info
  OUTPUT_VARIABLE DOTNET_INFO
  OUTPUT_STRIP_TRAILING_WHITESPACE
)

string(REGEX MATCH "Base Path: ([^\r\n]+)" _ "${DOTNET_INFO}")
set(DOTNET_BASE_PATH "${CMAKE_MATCH_1}")
string(REGEX MATCH "Host:[^\n]*\n  Version: *([0-9.]+)" _ "${DOTNET_INFO}")
set(DOTNET_VERSION "${CMAKE_MATCH_1}")
string(STRIP "${DOTNET_BASE_PATH}" DOTNET_BASE_PATH)

message(STATUS "DOTNET_VERSION = ${DOTNET_VERSION}")
# hostfxr paths
if(WIN32)
  set(HOSTFXR_LIB "${DOTNET_BASE_PATH}hostfxr.dll")
  set(NETHOST_LIB "${DOTNET_BASE_PATH}nethost.dll")
  set(NETHOST_INCLUDE "${DOTNET_BASE_PATH}../../packs/Microsoft.NETCore.App.Host.win-x64/${CMAKE_MATCH_1}/include")
elseif(APPLE)
  set(HOSTFXR_LIB "${DOTNET_BASE_PATH}/../../host/fxr/${DOTNET_VERSION}/libhostfxr.dylib")
  set(NETHOST_LIB "${DOTNET_BASE_PATH}/../../packs/Microsoft.NETCore.App.Host.osx-arm64/${DOTNET_VERSION}/runtimes/osx-arm64/native/libnethost.dylib")
  set(NETHOST_INCLUDE "${DOTNET_BASE_PATH}../../packs/Microsoft.NETCore.App.Host.osx-arm64/${DOTNET_VERSION}/runtimes/osx-arm64/native")
else() # Linux
  set(HOSTFXR_LIB "${DOTNET_BASE_PATH}libhostfxr.so")
  set(NETHOST_LIB "${DOTNET_BASE_PATH}libnethost.so")
  set(NETHOST_INCLUDE "${DOTNET_BASE_PATH}../packs/Microsoft.NETCore.App.Host.linux-x64/${CMAKE_MATCH_1}/include")
endif()
message(STATUS "NETHOST_INCLUDE = ${CLRHOST_INCLUDE}")
include_directories(${NETHOST_INCLUDE})

# Common source files and link libraries
set(CTONET_SOURCES CtoNET.cpp DotNETCoreLoader.cpp DotNETFrameworkLoader.cpp)
set(CTONET_LINK_LIBS ${HOSTFXR_LIB} ${NETHOST_LIB})

if(UNIX)
  list(APPEND CTONET_LINK_LIBS dl)
endif()

# Dynamic library target
add_library(ctonet SHARED ${CTONET_SOURCES})
target_link_libraries(ctonet ${CTONET_LINK_LIBS})

# Test program
add_executable(ctonet_test test/main.cpp)
target_include_directories(ctonet_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ctonet_test ctonet)
