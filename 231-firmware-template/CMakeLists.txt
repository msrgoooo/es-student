cmake_minimum_required(VERSION 3.15)

set(PICO_BOARD pico)
set(PICO_PLATFORM rp2040)

include(pico_sdk_import.cmake)

project(231_firmware_template C CXX ASM)

pico_sdk_init()

# -Wall до add_subdirectory(): ключ получат и библиотеки
add_compile_options(-Wall)

# libs лежит вне папки проекта: второй аргумент задаёт каталог сборки
add_subdirectory(../libs ${CMAKE_BINARY_DIR}/libs)

# выключатель профилирования: 0 — вызовов секундомеров в образе нет
target_compile_definitions(profiling PUBLIC
    PROFILING_ENABLED=1
)

# ---------------------------------------------------------------------------
# железо прибора: единственное место проекта с SDK
# ---------------------------------------------------------------------------
add_library(platform STATIC
    platform/platform.c
)

# путь к заголовкам — папка проекта:
# platform находит platform/platform.h, logic через этот же путь — firmware.h
target_include_directories(platform PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(platform PRIVATE
    pico_stdlib
)

# ---------------------------------------------------------------------------
# логика прибора: задачи и команды, без SDK
# ---------------------------------------------------------------------------
add_library(logic STATIC
    api/api.c
    api/api-callbacks.c
    led-task/led-task.c
    button-task/button-task.c
    pi-task/pi-task.c
)

# путь к заголовкам — папка logic; заголовки подключаются с именем модуля:
# #include "api/api.h", #include "led-task/led-task.h" и т.д.
target_include_directories(logic PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# stdio_text_protocol — PUBLIC: его заголовок (command_t) виден и main.c
# остальные библиотеки — PRIVATE: logic использует их внутри себя
target_link_libraries(logic
    PUBLIC
        stdio_text_protocol
    PRIVATE
        device
        logging
        profiling
        systime
)

# ---------------------------------------------------------------------------
# исполняемый файл проекта: только main.c
# ---------------------------------------------------------------------------
add_executable(${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/main.c
)

# main.c использует LOG_* (logging) и секундомеры (profiling) напрямую,
# поэтому logging и profiling нужны и проекту, не только logic
target_link_libraries(${PROJECT_NAME}
    pico_stdlib
    platform
    logic
    logging
    profiling
)

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

pico_add_extra_outputs(${PROJECT_NAME})