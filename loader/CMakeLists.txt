cmake_minimum_required(VERSION 3.25.1)
project (md-flashcart-loader)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(
  md-flashcart-loader
  md-flashcart-loader.c
  ../firmware/Core/Src/min.c
)

target_include_directories(md-flashcart-loader PUBLIC ../firmware/Core/Inc)
target_compile_definitions(md-flashcart-loader PUBLIC NO_TRANSPORT_PROTOCOL)
target_link_libraries(md-flashcart-loader serialport)

add_executable(
  mock
  mock.c
  ../firmware/Core/Src/min.c
  ../firmware/Core/Src/app.c
  ../firmware/Core/Src/queue.c
)

target_include_directories(mock PUBLIC ../firmware/Core/Inc)
target_compile_definitions(mock PUBLIC NO_TRANSPORT_PROTOCOL)
