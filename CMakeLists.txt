cmake_minimum_required(VERSION 3.20)
project(tinymath-interpreter LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(LLVM REQUIRED CONFIG)
find_package(MLIR REQUIRED CONFIG)

include_directories(${LLVM_INCLUDE_DIRS} ${MLIR_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

add_executable(tinymath-interp
    src/main.cpp
    src/interpreter.cpp
    src/banner.cpp
)

target_link_libraries(tinymath-interp PRIVATE
    MLIRIR
    MLIRFuncDialect
    MLIRTranslateLib
    MLIRSupport
)

llvm_map_components_to_libnames(llvm_libs Support Core)
target_link_libraries(tinymath-interp PRIVATE ${llvm_libs})

if(MSVC)
    target_compile_options(tinymath-interp PRIVATE /EHsc)
    target_compile_definitions(tinymath-interp PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()