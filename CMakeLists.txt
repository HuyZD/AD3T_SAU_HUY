INCLUDE(CMakeForceCompiler)

SET(CMAKE_SYSTEM_NAME Linux)
SET(CMAKE_SYSTEM_VERSION 1)
SET(CMAKE_SYSTEM_PROCESSOR arm)

PROJECT(AD3T_SAU)
cmake_minimum_required(VERSION 2.8.0)


SET(SDK_PATH /opt/ti-processor-sdk-linux-am335x-evm-01.00.00.00/linux-devkit)
SET(TARGET AD3T_SAU.bin)

SET(SC_ROOT ${SDK_PATH}/sysroots/cortexa8t2hf-vfp-neon-linux-gnueabi)
SET(ROOTFS ${SDK_PATH}/../targetNFS_Hau)
SET(SC_GNUEABI ${SDK_PATH}/sysroots/i686-arago-linux/usr/bin/)

# Compiler settings arm-linux-gnueabihf-gcc
SET(CMAKE_C_COMPILER ${SC_GNUEABI}/arm-linux-gnueabihf-gcc)
SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --sysroot=${SC_ROOT} -lm -std=gnu99" CACHE INTERNAL "" FORCE)
SET(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --sysroot=${SC_ROOT}" CACHE INTERNAL "" FORCE)
#set(CMAKE_C_FLAGS_INIT "-g -O0 -fstack-protector-all -Wall -fsanitize=address -fno-omit-frame-pointer" CACHE STRING "Initial C flags for Debugging" FORCE)
#set(CMAKE_EXE_LINKER_FLAGS_INIT "-fsanitize=address" CACHE STRING "Initial Linker flags for Debugging" FORCE)


############################################################
# Source files (Auto Search)
############################################################

file(GLOB_RECURSE source_files
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.c
)

message(STATUS "Found source files:")
foreach(src ${source_files})
    if(src MATCHES "/Build/")
        list(REMOVE_ITEM source_files ${src})
    endif()

    # Remove all .c files under Plmn except:
    #   - Plmn/plmn.c
    #   - Plmn/plmn_api.c
    #   - Plmn/plmn_cli.c
    #   - Everything under Plmn/5gSib1Tdd
    if(src MATCHES "/Plmn/"
        AND NOT src MATCHES "/Plmn/5gSib1Tdd/"
        AND NOT src MATCHES "/Plmn/plmn\\.c$"
        AND NOT src MATCHES "/Plmn/plmn_api\\.c$"
        AND NOT src MATCHES "/Plmn/plmn_cli\\.c$")
        list(REMOVE_ITEM source_files ${src})
    endif()
endforeach()

############################################################
# Include directories (Auto Search)
############################################################

file(GLOB_RECURSE HEADER_FILES
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/Include/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Plmn/5gSib1Tdd/Asn1cRuntime/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Plmn/5gSib1Tdd/Asn1cSib1/*.h
)

set(PROJECT_INCLUDE_DIRS)

foreach(header ${HEADER_FILES})
    get_filename_component(dir ${header} DIRECTORY)
    list(APPEND PROJECT_INCLUDE_DIRS ${dir})
endforeach()

list(REMOVE_DUPLICATES PROJECT_INCLUDE_DIRS)


# Include directories
INCLUDE_DIRECTORIES(
    ${SDK_PATH}/sysroots/cortexa8t2hf-vfp-neon-linux-gnueabi/usr/include/openssl
    ${ROOTFS}/usr/include
    ${ROOTFS}/usr/include/net-snmp
    ${PROJECT_INCLUDE_DIRS}
)

# Link directories
link_directories(
    ${SDK_PATH}/sysroots/cortexa8t2hf-vfp-neon-linux-gnueabi/usr/lib
    ${ROOTFS}/usr/lib
    ${ROOTFS}/lib
)

# Link libraries
link_libraries(
    rt
    m
    pthread
    ssl
    ssh2
    netsnmp
    netsnmpagent
)

# Add executable target
add_executable(${TARGET} ${source_files})

# Thread settings
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
target_link_libraries(${TARGET} Threads::Threads)

# Output settings
#SET(OUTPUT_PATH /xMnt/nfs)
#set_target_properties(${TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_PATH})

SET(OUTPUT_PATH ./)
set_target_properties(${TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_PATH})

# Miscellaneous settings
SET(CMAKE_VERBOSE_MAKEFILE TRUE)
SET(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
SET(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
SET(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
