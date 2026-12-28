cmake_minimum_required(VERSION 3.20)
project(HASTANE1 C)

set(CMAKE_C_STANDARD 11)

add_executable(HASTANE1
        main.c
        menu.c
        randevu_islemleri.c
        dosya_islemleri.c
)