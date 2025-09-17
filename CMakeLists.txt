# Specifies the minimum version of CMake required to build the project.
cmake_minimum_required(VERSION 3.16)
# Defines the project name.
project(Tourniquet)

# Sets the C++ standard to C++17.
set(CMAKE_CXX_STANDARD 17)
# Enables automatic moc generation for Qt.
set(CMAKE_AUTOMOC ON)
# Enables automatic rcc generation for Qt resource files.
set(CMAKE_AUTORCC ON)
# Enables automatic uic generation for Qt UI files.
set(CMAKE_AUTOUIC ON)

# Sets the prefix path for Qt installation, used to find Qt libraries and tools.
set(CMAKE_PREFIX_PATH "D:/QT/5.15.0/mingw81_64")

# Finds the Qt5 package and its required components.
find_package(Qt5 COMPONENTS
        Core    # Qt Core module.
        Gui     # Qt Gui module.
        Widgets # Qt Widgets module.
        Charts  # Qt Charts module.
        REQUIRED) # Specifies that these components are required.

# Defines the set of source files for the project.
set(PROJECT_SOURCES
        main.cpp          # Main application file.
        mainwindow.h      # Header file for the main window.
        mainwindow.cpp    # Source file for the main window.
        mainwindow.ui     # UI file for the main window.
        resources.qrc     # Qt resource file.
)

# Adds an executable target named Tourniquet using the defined source files.
add_executable(Tourniquet ${PROJECT_SOURCES})
# Links the Tourniquet executable with the required Qt5 libraries.
target_link_libraries(Tourniquet
        Qt5::Core     # Link against Qt5 Core library.
        Qt5::Gui      # Link against Qt5 Gui library.
        Qt5::Widgets  # Link against Qt5 Widgets library.
        Qt5::Charts   # Link against Qt5 Charts library.
)

# Windows deployment
if (WIN32 AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(DEBUG_SUFFIX)
    if (MSVC AND CMAKE_BUILD_TYPE MATCHES "Debug")
        set(DEBUG_SUFFIX "d")
    endif ()
    set(QT_INSTALL_PATH "${CMAKE_PREFIX_PATH}")
    if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
        set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
            set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        endif ()
    endif ()
    if (EXISTS "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/")
    endif ()
    foreach (QT_LIB Core Gui Widgets Charts)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${QT_INSTALL_PATH}/bin/Qt5${QT_LIB}${DEBUG_SUFFIX}.dll"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
    endforeach (QT_LIB)
    
    foreach (QT_LIB Svg Xml)
        if (EXISTS "${QT_INSTALL_PATH}/bin/Qt5${QT_LIB}${DEBUG_SUFFIX}.dll")
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy
                    "${QT_INSTALL_PATH}/bin/Qt5${QT_LIB}${DEBUG_SUFFIX}.dll"
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
        endif ()
    endforeach (QT_LIB)
    
    if (EXISTS "${QT_INSTALL_PATH}/bin/windeployqt.exe")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND "${QT_INSTALL_PATH}/bin/windeployqt.exe"
                --no-translations
                "$<TARGET_FILE:${PROJECT_NAME}>")
    endif()
endif ()
