cmake_minimum_required(VERSION 3.5)

project(MyDrawingBoard LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# QtCreator supports the following variables for Android, which are identical to qmake Android variables.
# Check http://doc.qt.io/qt-5/deployment-android.html for more information.
# They need to be set before the find_package(Qt5 ...) call.

#if(ANDROID)
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
#    if (ANDROID_ABI STREQUAL "armeabi-v7a")
#        set(ANDROID_EXTRA_LIBS
#            ${CMAKE_CURRENT_SOURCE_DIR}/path/to/libcrypto.so
#            ${CMAKE_CURRENT_SOURCE_DIR}/path/to/libssl.so)
#    endif()
#endif()


file(GLOB_RECURSE SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

file(GLOB_RECURSE HDRS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.h
)

file(GLOB_RECURSE UIS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.ui
)

file(GLOB_RECURSE QRC
    ${CMAKE_CURRENT_SOURCE_DIR}/*.qrc
)

set(ALL_FILES ${SRCS} ${HDRS} ${UIS} ${QRC})

find_package(Qt5 COMPONENTS Widgets REQUIRED)

if(ANDROID)
    add_library(MyDrawingBoard SHARED
        ${ALL_FILES}
    )
else()
    add_executable(MyDrawingBoard WIN32
        ${ALL_FILES}
    )
endif()

target_link_libraries(MyDrawingBoard PRIVATE Qt5::Widgets)
