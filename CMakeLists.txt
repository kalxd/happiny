cmake_minimum_required(VERSION 3.31)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(happiny)

### gtkmm
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM gtkmm-4.0)

include_directories(${GTKMM_INCLUDE_DIRS})
link_directories(${GTKMM_LIBRARY_DIRS})
### 结束

### 我的Data库
set(DATA_TARGET_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/data/target)
add_library(data STATIC IMPORTED)
set_target_properties(data PROPERTIES
  IMPORTED_CONFIGURATIONS "RELEASE;DEBUG"
  IMPORTED_LOCATION_DEBUG ${DATA_TARGET_ROOT}/debug/libdata.a
  IMPORTED_LOCATION_RELEASE ${DATA_TARGET_ROOT}/release/libdata.a
)
target_include_directories(data INTERFACE
  ${DATA_TARGET_ROOT}/cxxbridge/data/src
  ${DATA_TARGET_ROOT}/cxxbridge/rust
)
### 结束

add_executable(happiny)
add_subdirectory(app)

target_link_libraries(happiny
  ${GTKMM_LIBRARIES}
  data
)
