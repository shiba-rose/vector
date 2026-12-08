cmake_minimum_required(VERSION 3.17)
project(charter20)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra)

set(HEADERS
    src/Tracer/tracer.h
    src/BaseVector.h
    src/Vector.h
)

set(SOURCE
    src/main.cpp
    src/Tracer/tracer.cpp
    src/Vector.cpp
    src/BaseVector.cpp
)

set(PROGRAM_NAME
    tracer
)

# Исправление: используем ${PROGRAM_NAME} и добавляем заголовочные файлы для удобства в IDE
add_executable(${PROGRAM_NAME} ${SOURCE} ${HEADERS})
