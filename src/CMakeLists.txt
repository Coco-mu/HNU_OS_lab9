cmake_minimum_required(VERSION 3.12)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_C_COMPILER clang)
set(CMAKE_ASM_COMPILER clang)
set(CMAKE_C_COMPILER_TARGET aarch64-none-elf)
set(CMAKE_ASM_COMPILER_TARGET aarch64-none-elf)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_C_FLAGS "-Os -g -ffreestanding -fno-builtin -fno-stack-protector -fno-pic -ffunction-sections -fdata-sections -mstrict-align")
set(CMAKE_ASM_FLAGS "-ffreestanding -fno-pic")
set(CMAKE_EXE_LINKER_FLAGS "-fuse-ld=lld -B/opt/homebrew/opt/lld/bin -nostdlib -Wl,-T,${CMAKE_CURRENT_SOURCE_DIR}/aarch64-qemu.ld -Wl,--gc-sections")
set(HOME_PATH ${CMAKE_CURRENT_SOURCE_DIR})

set(APP "miniEuler") # APP变量，后面会用到 ${APP}
project(${APP} LANGUAGES C ASM) # 工程名及所用语言
set(CMAKE_BUILD_TYPE Debug) # 生成 Debug 版本

include_directories( # include 目录
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/bsp
)

add_subdirectory(bsp) # 包含子文件夹的内容
add_subdirectory(kernel) 
add_subdirectory(shell)

list(APPEND OBJS $<TARGET_OBJECTS:bsp> $<TARGET_OBJECTS:tick> $<TARGET_OBJECTS:task> $<TARGET_OBJECTS:sched> $<TARGET_OBJECTS:sem> $<TARGET_OBJECTS:shell>) 
add_executable(${APP} main.c ${OBJS}) # 可执行文件
