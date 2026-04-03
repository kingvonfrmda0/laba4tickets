cmake_minimum_required(VERSION 3.19)
project(TicketApp LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(TicketApp
    main.cpp
    TicketWindow.h
    TicketWindow.cpp
    Ticket.h
)

target_link_libraries(TicketApp PRIVATE Qt6::Widgets)