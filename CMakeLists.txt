cmake_minimum_required(VERSION 3.16)

project(PlaneBattle VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

qt_add_executable(PlaneBattle
    MANUAL_FINALIZATION
    main.cpp
    widget.cpp
    widget.h
    widget.ui
    before.cpp
    before.h
    play01.cpp
    play01.h
    play02.cpp
    play02.h
    play03.cpp
    play03.h
    plane.cpp
    plane.h
    enemy.cpp
    enemy.h
    enemybullet.cpp
    enemybullet.h
    bullet.cpp
    bullet.h
    bomb.cpp
    bomb.h
    prop.cpp
    prop.h
    boss.cpp
    boss.h
    boss2.cpp
    boss2.h
    bossbullet.cpp
    bossbullet.h
    bossbullet2.cpp
    bossbullet2.h
    map.cpp
    map.h
    music.cpp
    music.h
    over.cpp
    over.h
    scoremanager.cpp
    scoremanager.h
    config.h
    res.qrc
)

target_link_libraries(PlaneBattle PRIVATE
    Qt6::Widgets
    Qt6::Multimedia
)

# Ensure MSVC reads UTF-8 source files (Chinese strings) without codepage warnings
if(MSVC)
    target_compile_options(PlaneBattle PRIVATE /utf-8)
endif()

set_target_properties(PlaneBattle PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER com.scu.PlaneBattle
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS PlaneBattle
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(PlaneBattle)
