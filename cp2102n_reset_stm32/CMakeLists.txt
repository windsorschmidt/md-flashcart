cmake_minimum_required(VERSION 3.25.1)
project (cp2102n_reset_stm32)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(cp2102n_reset_stm32 cp2102n_reset_stm32.c
)

target_link_libraries(cp2102n_reset_stm32 gpiod)
