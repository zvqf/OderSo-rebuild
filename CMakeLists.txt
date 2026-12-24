cmake_minimum_required(VERSION 3.21)
project(OderSoRebuild VERSION 2.0.12 LANGUAGES CXX RC)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
    add_compile_options(/utf-8 /W3 /MP /EHsc)
endif()
file(GLOB_RECURSE SRC CONFIGURE_DEPENDS src/*.cpp)
add_library(oderso STATIC ${SRC})
target_include_directories(oderso PUBLIC src)

# DLL
# images.rc: the 18 images embedded in the original DLL; version.rc: file properties
add_library(oderso_dll SHARED dll/dllmain.cpp dll/images.rc dll/version.rc)
target_include_directories(oderso_dll PRIVATE dll)
target_compile_definitions(oderso_dll PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
target_link_libraries(oderso_dll PRIVATE oderso)
set_target_properties(oderso_dll PROPERTIES OUTPUT_NAME OderSo-reconstruit)
