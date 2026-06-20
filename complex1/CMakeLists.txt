cmake_minimum_required(VERSION 3.16)

project(complex1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(complex1 main.cpp
    myTimer.h)

target_link_libraries(complex1 m raylib)

include(GNUInstallDirs)
install(TARGETS complex1
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
