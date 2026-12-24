cmake_minimum_required(VERSION 3.16)
project(source_sdk_headers LANGUAGES CXX)

# Layouts depend on these, so they must match the game you are loading into.
set(SOURCE_SDK_GAME "HL2MP" CACHE STRING "Game whose layout to use: HL2MP or TF2")
set_property(CACHE SOURCE_SDK_GAME PROPERTY STRINGS HL2MP TF2)

add_library(source_sdk_headers INTERFACE)
add_library(source_sdk::headers ALIAS source_sdk_headers)

target_include_directories(source_sdk_headers INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/public
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/shared
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/client)

target_compile_features(source_sdk_headers INTERFACE cxx_std_11)

# NO_STRING_T matches the upstream client build.
target_compile_definitions(source_sdk_headers INTERFACE CLIENT_DLL NO_STRING_T)

if(SOURCE_SDK_GAME STREQUAL "TF2")
    target_compile_definitions(source_sdk_headers INTERFACE TF_CLIENT_DLL)
elseif(NOT SOURCE_SDK_GAME STREQUAL "HL2MP")
    message(FATAL_ERROR "SOURCE_SDK_GAME must be HL2MP or TF2")
endif()
