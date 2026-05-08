cmake_minimum_required(VERSION 3.21)
project(ModbusMaster VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Требования Qt 6 под MSVC (/Zc:__cplusplus и /permissive- — см. qcompilerdetection.h в Qt Core).
if(MSVC)
    add_compile_options(/Zc:__cplusplus /permissive-)
endif()
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql SerialBus SerialPort)

# Один установочный каталог Qt несовместим с «чужим» ABI: MSVC требует msvc*_64 kit, не mingw_64.
if(MSVC)
    string(TOLOWER "${Qt6_DIR}" _diplom_qt6_dir_lower)
    if(_diplom_qt6_dir_lower MATCHES "mingw")
        message(FATAL_ERROR
            "Выбран компилятор MSVC, найден же Qt для MinGW (${Qt6_DIR}).\n"
            "Установите Qt для MSVC (MaintenanceTool → комплект msvc*-64) или соберите MinGW-пресетом:\n"
            "  cmake --preset windows-mingw-qt\n"
            "  cmake --build --preset windows-mingw-qt-release\n"
            "(отдельный каталог сборки, например build-mingw, чтобы не смешать с кэшем MSVC.)")
    endif()
endif()

if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE
        NAMES windeployqt windeployqt6
        HINTS "${Qt6_DIR}/../../../bin" "$ENV{QTDIR}/bin" "$ENV{CMAKE_PREFIX_PATH}/bin"
    )
endif()

if(UNIX AND NOT APPLE)
    find_program(LINUXDEPLOYQT_EXECUTABLE
        NAMES linuxdeployqt
        HINTS "$ENV{HOME}/.local/bin" /usr/local/bin "$ENV{PATH}"
    )
endif()

add_executable(ModbusMaster WIN32
    src/main.cpp
    src/MainWindow.h
    src/MainWindow.cpp
    src/ModbusParsedCommand.h
    src/ModbusParsedCommand.cpp
    src/ModbusFunctions.h
    src/ModbusMasterService.h
    src/ModbusMasterService.cpp
    src/ModbusMasterClients.h
    src/ModbusMasterClients.cpp
    src/LogDecoder.h
    src/LogDecoder.cpp
    src/LogEntry.h
    src/UiTimestamp.h
    src/LogTextProxyModel.h
    src/LogTextProxyModel.cpp
    src/DbInterface.h
    src/DbInterface.cpp
    src/EditMessageDialog.h
    src/EditMessageDialog.cpp
)

target_link_libraries(ModbusMaster PRIVATE
    Qt6::Widgets
    Qt6::Sql
    Qt6::SerialBus
    Qt6::SerialPort
)

target_include_directories(ModbusMaster PRIVATE src)
install(TARGETS ModbusMaster RUNTIME DESTINATION bin)

add_executable(ModbusEmulator WIN32
    src/emulator_main.cpp
    src/EmulatorWindow.h
    src/EmulatorWindow.cpp
    src/EmuState.h
    src/EmuState.cpp
    src/EmuPduHandler.h
    src/EmuPduHandler.cpp
    src/EmuModbusTcpServer.h
    src/EmuModbusRtuSerialServer.h
)
target_link_libraries(ModbusEmulator PRIVATE
    Qt6::Widgets
    Qt6::SerialBus
    Qt6::SerialPort
)
target_include_directories(ModbusEmulator PRIVATE src)

if(WIN32 AND WINDEPLOYQT_EXECUTABLE)
    add_custom_command(TARGET ModbusMaster POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}" --compiler-runtime --no-translations "$<TARGET_FILE:ModbusMaster>"
        VERBATIM)
    add_custom_command(TARGET ModbusEmulator POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}" --compiler-runtime --no-translations "$<TARGET_FILE:ModbusEmulator>"
        VERBATIM)
endif()

if(UNIX AND NOT APPLE AND LINUXDEPLOYQT_EXECUTABLE)
    add_custom_command(TARGET ModbusMaster POST_BUILD
        COMMAND "${LINUXDEPLOYQT_EXECUTABLE}" "$<TARGET_FILE:ModbusMaster>" -always-overwrite
        VERBATIM)
    add_custom_command(TARGET ModbusEmulator POST_BUILD
        COMMAND "${LINUXDEPLOYQT_EXECUTABLE}" "$<TARGET_FILE:ModbusEmulator>" -always-overwrite
        VERBATIM)
endif()

add_executable(ModbusTcpSmoke
    src/modbus_tcp_smoke.cpp
)
target_link_libraries(ModbusTcpSmoke PRIVATE
    Qt6::Core
    Qt6::SerialBus
)

include(CPack)
