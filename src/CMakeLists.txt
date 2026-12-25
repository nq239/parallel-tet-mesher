cmake_minimum_required(VERSION 3.10)

if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    project(ParallelTetMesher LANGUAGES CXX)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP REQUIRED)
find_package(MPI REQUIRED COMPONENTS CXX)

set(MESH_NETGEN_ROOT "/usr/local"
    CACHE PATH "Netgen/OCC installation root")
set(MESH_NETGEN_INCLUDE_DIR "${MESH_NETGEN_ROOT}/include"
    CACHE PATH "Directory containing nglib.h")
set(MESH_NETGEN_LIBRARY_DIR "${MESH_NETGEN_ROOT}/lib"
    CACHE PATH "Directory containing nglib, METIS/GKlib and OCC libraries")
set(MESH_OCC_INCLUDE_DIR "${MESH_NETGEN_INCLUDE_DIR}/opencascade"
    CACHE PATH "Directory containing OpenCascade headers")
set(MESH_GKLIB_LIBRARY "${MESH_NETGEN_LIBRARY_DIR}/libGKlib.a"
    CACHE FILEPATH "GKlib static library")
set(MESH_OCC_LIBRARIES
    "${MESH_NETGEN_LIBRARY_DIR}/libTKBO.so.7.5.0;${MESH_NETGEN_LIBRARY_DIR}/libTKBool.so.7.5.0;${MESH_NETGEN_LIBRARY_DIR}/libTKBRep.so.7.5.0;${MESH_NETGEN_LIBRARY_DIR}/libTKTopAlgo.so.7.5.0;${MESH_NETGEN_LIBRARY_DIR}/libTKGeomAlgo.so.7.5.0;${MESH_NETGEN_LIBRARY_DIR}/libTKGeomBase.so.7.5.0;${MESH_NETGEN_LIBRARY_DIR}/libTKG2d.so.7.5.0;${MESH_NETGEN_LIBRARY_DIR}/libTKG3d.so.7.5.0;${MESH_NETGEN_LIBRARY_DIR}/libTKMath.so.7.5.0;${MESH_NETGEN_LIBRARY_DIR}/libTKernel.so.7.5.0"
    CACHE STRING "OpenCascade libraries required by the mesher")
set(MESH_EXTRA_LIBRARIES ""
    CACHE STRING "Additional platform-specific libraries, separated by semicolons")
set(MESH_RUNTIME_DESTINATION "."
    CACHE STRING "Executable destination relative to CMAKE_INSTALL_PREFIX")

include_directories("${MESH_NETGEN_INCLUDE_DIR}" "${MESH_OCC_INCLUDE_DIR}")
link_directories("${MESH_NETGEN_LIBRARY_DIR}")

if(NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
endif()

add_executable(parallel_tet_mesher occmesh_MPI_main.cpp 3DNgmesher.cpp)
target_link_libraries(parallel_tet_mesher PRIVATE
    OpenMP::OpenMP_CXX
    MPI::MPI_CXX
    nglib
    metis
    "${MESH_GKLIB_LIBRARY}"
    ${MESH_OCC_LIBRARIES}
    ${MESH_EXTRA_LIBRARIES}
)

install(TARGETS parallel_tet_mesher
    RUNTIME DESTINATION "${MESH_RUNTIME_DESTINATION}"
)
