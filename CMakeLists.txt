cmake_minimum_required(VERSION 3.16)

project(libkaps LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(libkaps STATIC libkaps.cpp
    libkaps.h)

include(GNUInstallDirs)
install(TARGETS libkaps
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
