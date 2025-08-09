cmake_minimum_required(VERSION 3.25)

project(vxi11sim
    VERSION 0.0
    LANGUAGES C CXX
)

find_program(RPCGEN rpcgen REQUIRED)

find_path(RPC_INCLUDE_DIR rpc/rpc.h
    PATH_SUFFIXES tirpc
    REQUIRED
)
find_library(RPC_LIBRARY
    NAMES tirpc
    REQUIRED
)

# core
add_custom_command(
    MAIN_DEPENDENCY src/vxi11core.rpcl
    OUTPUT vxi11core.h
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src
    COMMAND ${RPCGEN} -M -N -C -h -o ${CMAKE_CURRENT_BINARY_DIR}/vxi11core.h vxi11core.rpcl
)
add_custom_command(
    MAIN_DEPENDENCY src/vxi11core.rpcl
    OUTPUT vxi11core_xdr.c
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src
    COMMAND ${RPCGEN} -M -N -C -c -o ${CMAKE_CURRENT_BINARY_DIR}/vxi11core_xdr.c vxi11core.rpcl
)
add_custom_command(
    MAIN_DEPENDENCY src/vxi11core.rpcl
    OUTPUT vxi11core_svr.c
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src
    COMMAND ${RPCGEN} -M -N -C -m -o ${CMAKE_CURRENT_BINARY_DIR}/vxi11core_svr.c vxi11core.rpcl
)
# intr
add_custom_command(
    MAIN_DEPENDENCY src/vxi11intr.rpcl
    OUTPUT vxi11intr.h
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src
    COMMAND ${RPCGEN} -M -N -C -h -o ${CMAKE_CURRENT_BINARY_DIR}/vxi11intr.h vxi11intr.rpcl
)
add_custom_command(
    MAIN_DEPENDENCY src/vxi11intr.rpcl
    OUTPUT vxi11intr_xdr.c
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src
    COMMAND ${RPCGEN} -M -N -C -c -o ${CMAKE_CURRENT_BINARY_DIR}/vxi11intr_xdr.c vxi11intr.rpcl
)
add_custom_command(
    MAIN_DEPENDENCY src/vxi11intr.rpcl
    OUTPUT vxi11intr_clt.c
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src
    COMMAND ${RPCGEN} -M -N -C -l -o ${CMAKE_CURRENT_BINARY_DIR}/vxi11intr_clt.c vxi11intr.rpcl
)

add_executable(vxi11sim
    # our code
    src/handle_core.cpp
    src/main.cpp
    src/vxi11.h
    # generated
    vxi11core.h
    vxi11core_xdr.c
    vxi11core_svr.c
    vxi11intr.h
    vxi11intr_xdr.c
    vxi11intr_clt.c
)
set_target_properties(vxi11sim
    PROPERTIES
        INCLUDE_DIRECTORIES "${CMAKE_CURRENT_BINARY_DIR};${RPC_INCLUDE_DIR}"
        CXX_STANDARD 17
        # generated C code in ancient
        C_STANDARD 90
)
target_link_libraries(vxi11sim
    ${RPC_LIBRARY}
)
