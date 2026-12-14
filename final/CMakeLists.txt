cmake_minimum_required(VERSION 3.16)

project(stego LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(OpenSSL 3.0 REQUIRED COMPONENTS Crypto)

add_executable(stego
    main.c
    dekrypter_besked.c
    delt_hemmelighed.c
    embed.c
    krypter_besked.c
    pixel_tjek.c
    tilfaeldighed_generator_og_koordinat.c
    udled_noegler.c
    xtract.c
)

target_link_libraries(stego PRIVATE OpenSSL::Crypto)

if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(stego PRIVATE -Wall -Wextra -Wpedantic)
endif()