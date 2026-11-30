cmake_minimum_required(VERSION 4.0)

project(OOP2026)

set(CMAKE_CXX_STANDARD 20)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(OOP2026
        KitchenObject.cpp
        KitchenObject.h
        KitchenCabinet.cpp
        KitchenCabinet.h
        Appliance.cpp
        Appliance.h
        main.cpp
        KitchenPlan.cpp
        KitchenPlan.h
        ConsoleInterface.h
        ConsoleInterface.cpp
        PrefixTree.h
        Gui.h
        Gui.cpp
)

target_link_libraries(OOP2026 Qt6::Widgets)
