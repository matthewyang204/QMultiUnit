cmake_minimum_required(VERSION 3.19)
project(QMultiUnit VERSION 1.0.0 LANGUAGES CXX)

if(WIN32)
    execute_process(
        COMMAND nmake refresh-translations
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    )

    # qt_add_translations(
    #     TARGETS QMultiUnit
    #     TS_FILES QMultiUnit_en_US.ts
    # )
else()
    execute_process(
        COMMAND make refresh-translations
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    )

    # qt_add_translations(
    #     TARGETS QMultiUnit
    #     TS_FILES QMultiUnit_en_US.ts
    # )
endif()

option(USE_QT5 "Build with Qt 5" OFF)

if(USE_QT5)
    message(STATUS "Building with Qt 5")
    find_package(Qt5 5.15 REQUIRED COMPONENTS Core Widgets Network)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTORCC ON)
else()
    message(STATUS "Building with Qt 6")
    find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)
    qt_standard_project_setup()
endif()

find_package(Git REQUIRED)
if(EXISTS "${CMAKE_SOURCE_DIR}/../.gitmodules")
    message(STATUS "Updating Git submodules...")
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" submodule update --init --recursive
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        RESULT_VARIABLE GIT_SUBMODULE_RESULT
    )

    if(NOT GIT_SUBMODULE_RESULT EQUAL 0)
        message(STATUS "Updating Git submodules using .gitmodules...")
        include("${CMAKE_CURRENT_SOURCE_DIR}/UpdateSubmodules.cmake")
    endif()
endif()

if(ANDROID)
    include(android_openssl/android_openssl.cmake)
endif()

set(QMULTIUNIT_SOURCES
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    main.cpp
    mainconv.h mainconv.cpp
    rounder.h rounder.cpp
    darkmode.cpp darkmode.h
    additionalconv.h additionalconv.cpp
    currencyapi.h currencyapi.cpp
    sigfig/SigFig.cpp sigfig/SigFig.h
    debugSSL.h debugSSL.cpp
    images/qmultiunit.icns
    gravitysetterdialog.h gravitysetterdialog.cpp gravitysetterdialog.ui
)

if(USE_QT5)
    add_executable(QMultiUnit
        WIN32 MACOSX_BUNDLE
        ${QMULTIUNIT_SOURCES}
    )
    if(APPLE)
        set_target_properties(QMultiUnit PROPERTIES
            INSTALL_RPATH "@executable_path/../Frameworks"
        )
    endif()
else()
    qt_add_executable(QMultiUnit
        WIN32 MACOSX_BUNDLE
        ${QMULTIUNIT_SOURCES}
    )
endif()

if(USE_QT5)
    target_sources(QMultiUnit PRIVATE
    resources.qrc)
else()
    qt_add_resources(QMultiUnit "resources"
        PREFIX "/"
        FILES
            images/qmultiunit-1024.png
            translations/QMultiUnit_zh_CN.qm
            translations/QMultiUnit_zh_TW.qm
            translations/QMultiUnit_ko_KR.qm
            translations/QMultiUnit_fr_FR.qm
            translations/QMultiUnit_es_ES.qm
            translations/QMultiUnit_ru_RU.qm
            translations/QMultiUnit_de_DE.qm
            translations/QMultiUnit_ar.qm
    )
endif()

set_target_properties(QMultiUnit PROPERTIES
    MACOSX_BUNDLE_ICON_FILE qmultiunit.icns
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.matthewyang.QMultiUnit"
)

set_source_files_properties(
    images/qmultiunit.icns
    PROPERTIES
    MACOSX_PACKAGE_LOCATION "Resources"
)

if (MSVC)
    target_compile_options(QMultiUnit PRIVATE /utf-8)
elseif (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(QMultiUnit PRIVATE
        -finput-charset=UTF-8
        -fexec-charset=UTF-8
    )
endif()

if(WIN32)
    target_sources(QMultiUnit PRIVATE
        windows/qmultiunit.rc
    )
endif()

if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE
        windeployqt
        HINTS "${CMAKE_PREFIX_PATH}/bin"
        REQUIRED
    )

    add_custom_command(TARGET QMultiUnit POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}"
            --release
            "$<TARGET_FILE:QMultiUnit>"
        COMMENT "Deploying Qt dependencies..."
    )
endif()

if(ANDROID)
    add_android_openssl_libraries(QMultiUnit)

    set_target_properties(QMultiUnit PROPERTIES
        QT_ANDROID_PACKAGE_SOURCE_DIR
            "${CMAKE_CURRENT_SOURCE_DIR}/android"
    )
endif()

target_link_libraries(QMultiUnit
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
)

install(TARGETS QMultiUnit
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

if(USE_QT5)
    message(STATUS "WARNING: Because you are using Qt 5, the automated deployment tools are not available. You will need to deploy the libraries to the application binary manually.")
else()
    qt_generate_deploy_app_script(
        TARGET QMultiUnit
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
    install(SCRIPT ${deploy_script})
endif()
