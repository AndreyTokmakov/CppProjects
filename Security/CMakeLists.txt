cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

project(Security)
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE}")
set(PROJECT_VERSION 1.0.0.0)
project(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

add_compile_options(-c -O3 -std=c++26
        -Wall
        -Wextra
        -Wnrvo  #  warns you if NRVO is possible but the compiler didn’t perform it.
)

include_directories(${THIRD_PARTY_DIR}/cryptopp)
link_directories(${THIRD_PARTY_DIR}/cryptopp)

# include all components
add_executable(${PROJECT_NAME}
        main.cpp
        utils/FileUtilities.cpp
        experiments/sha256_Original.cpp
        experiments/Sha256.cpp
        crc/CRC.cpp
        sha/Sha1.cpp
        SecureFIleBlockStorage/SecureFIleBlockStorage.cpp
        crypto_cpp/CryptoCpp.cpp
)

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        -lcryptopp
)