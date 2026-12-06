cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

project(Encoding)
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -pthread")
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
        Base64/Base64.cpp Base64/Base64.h
        URL/URLEncoding.cpp URL/URLEncoding.h
        Hex_to_Bytes/Hex_to_Bytes.cpp Hex_to_Bytes/Hex_to_Bytes.h
)

# Link libraries to the project/executable
target_link_libraries(${PROJECT_NAME} PUBLIC
        pthread
)