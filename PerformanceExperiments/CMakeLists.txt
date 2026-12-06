cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

project(PerformanceExperiments)
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE}")
set(PROJECT_VERSION 1.0.0.0)
project(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

add_compile_options(-c -O3 -std=c++26
        -Wall
        -Wextra
        -Wnrvo  #  warns you if NRVO is possible but the compiler didn’t perform it.
)

# include all components
add_executable(${PROJECT_NAME}
        main.cpp
        Integer.h Integer.cpp
        MemoryPool.h
        Collections/Collections.cpp
        VirtualCall_vs_TypeErasure/VirtualCall_vs_TypeErasure.cpp
        VirtualCall_vs_Variant/VirtualCall_vs_Variant.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_SOURCE_DIR}/Utilities")
target_link_directories(${PROJECT_NAME} PUBLIC "${CMAKE_BINARY_DIR}/Utilities")

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        utils
        ${EXTRA_LIBS}
)
