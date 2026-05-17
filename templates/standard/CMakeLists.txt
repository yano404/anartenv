cmake_minimum_required(VERSION 3.10 FATAL_ERROR)
project(anaroot-working-dir-template) # your project name

# ROOT 6 installation
list(APPEND CMAKE_PREFIX_PATH $ENV{ROOTSYS})

# Default installation dir
set(CMAKE_INSTALL_PREFIX ${CMAKE_SOURCE_DIR}/install/ CACHE PATH "install dir" FORCE)

# AnaROOT: loaded as a shared library at runtime via rootlogon.C
# Include and link dirs are set from TARTSYS environment variable
if(NOT DEFINED ENV{TARTSYS})
  message(FATAL_ERROR "TARTSYS environment variable is not set. Run 'anartenv shell <env>' first.")
endif()
include_directories($ENV{TARTSYS}/include)
link_directories($ENV{TARTSYS}/lib)

find_package(ROOT REQUIRED COMPONENTS RIO Net Physics)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(${ROOT_USE_FILE})

add_subdirectory(src)
