cmake_minimum_required(VERSION 3.16)
project(canales_color LANGUAGES CXX)

# Estándar C++17 (necesario para std::filesystem)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Buscar la biblioteca OpenCV instalada en el sistema
find_package(OpenCV REQUIRED)

# Definir el ejecutable principal
add_executable(canales_color src/main.cpp)

# Incluir encabezados y enlazar bibliotecas de OpenCV
target_include_directories(canales_color PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(canales_color PRIVATE ${OpenCV_LIBS})
