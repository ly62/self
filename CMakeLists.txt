cmake_minimum_required(VERSION 4.2)
project(untitled)

set(CMAKE_CXX_STANDARD 17)

add_executable(untitled main.cpp
        signal_processing/core.h
        signal_processing/noise_reduction.h
        effects/echo.h
        effects/realtime_audio.h)
