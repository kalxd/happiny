cmake_minimum_required(VERSION 3.31)

project(happiny)

find_package(PkgConfig)
pkg_check_modules(GTKMM gtkmm-4.0)

include_directories(${GTKMM_INCLUDE_DIRS})
link_directories(${GTKMM_LIBRARY_DIRS})

add_executable(happiny)

target_sources(happiny
  PRIVATE
  app/main.cc
)

target_link_libraries(happiny
  ${GTKMM_LIBRARIES}
)
