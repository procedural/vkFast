cmake_minimum_required(VERSION 3.18)

project(RayDenoising LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(../../../extra/Ray ${CMAKE_CURRENT_BINARY_DIR}/Ray)

if(WIN32)
  add_executable(${PROJECT_NAME}
    ../main.cpp
    ../../../vkfast.c
    C:/RedGpuSDK/redgpu.c
    C:/RedGpuSDK/redgpu_2.c
    C:/RedGpuSDK/redgpu_32.c
  )
elseif(LINUX)
  add_executable(${PROJECT_NAME}
    ../main.cpp
    ../../../vkfast.c
    /home/linuxbrew/RedGpuSDK/redgpu.c
    /home/linuxbrew/RedGpuSDK/redgpu_2.c
    /home/linuxbrew/RedGpuSDK/redgpu_32.c
  )
  target_link_libraries(${PROJECT_NAME}
    /home/linuxbrew/.linuxbrew/lib/libX11.so
    /home/linuxbrew/.linuxbrew/lib/libvulkan.so
    /home/linuxbrew/.linuxbrew/Cellar/glfw/3.5.1/lib/libglfw3.a
    -lm
  )
endif()

target_link_libraries(${PROJECT_NAME} Ray)
