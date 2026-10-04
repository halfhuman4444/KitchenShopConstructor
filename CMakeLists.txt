cmake_minimum_required(VERSION 4.0)

project(OOP2026)

set(CMAKE_CXX_STANDARD 20)

add_executable(OOP2026
        KitchenObject.cpp
        KitchenObject.h
        KitchenCabinet.cpp
        KitchenCabinet.h
        Appliance.cpp
        Appliance.h
        main.cpp
        ConsoleInterface.h
        ConsoleInterface.cpp
)