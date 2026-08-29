cmake_minimum_required(VERSION 3.19)
project(BuffOverla LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(BuffOverla
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    Config/configmanager.h Config/configmanager.cpp
    Models/Buff.h
    Core/buffmanager.h Core/buffmanager.cpp
    UI/bufflistitemwidget.h UI/bufflistitemwidget.cpp
    Core/buffcreationcontroller.h Core/buffcreationcontroller.cpp
    Scanner/screencapture.h Scanner/screencapture.cpp
    Scanner/buffmatcher.h Scanner/buffmatcher.cpp
    UI/selectionoverlay.h UI/selectionoverlay.cpp
    Models/BuffArea.h

    UI/resizablerectwidget.h UI/resizablerectwidget.cpp
    Core/screenmanager.h Core/screenmanager.cpp
    UI/screenselectordialog.h UI/screenselectordialog.cpp
    Scanner/buffscannercontroller.h Scanner/buffscannercontroller.cpp
    Scanner/BuffState.h
    UI/buffoverlaymanager.h UI/buffoverlaymanager.cpp
    Core/buffoverlaywidget.h Core/buffoverlaywidget.cpp
    Scanner/debugscanneroverlay.h Scanner/debugscanneroverlay.cpp



)

target_link_libraries(BuffOverla
    PRIVATE
        Qt::Core
        Qt::Widgets
        d3d11 dxgi
)
target_compile_definitions(${PROJECT_NAME} PRIVATE
    $<$<CONFIG:Release>:QT_NO_DEBUG_OUTPUT>
)

install(TARGETS BuffOverla
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET BuffOverla
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT ${deploy_script})
