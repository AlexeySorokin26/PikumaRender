set(headers display.h)
set(srcs main.cpp display.cpp)

add_executable(raycast-app ${headers} ${srcs})
target_link_libraries(raycast-app PRIVATE SDL2::SDL2 SDL2::SDL2main)
