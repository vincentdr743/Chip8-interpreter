cmake_minimum_required(VERSION 3.16)

# 1. Project name and C++ standard
project(MyProject VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17) #setting the language version for c++
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Helps VS Code IntelliSense

# 2. Find the SDL2 library installed on your system
find_package(SDL2 REQUIRED)

# 3. Collect your source files
# (Whenever you add a new .cpp file, list it here)
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Chip8.cpp
)

# 4. Point to your local header folder
target_include_directories(${PROJECT_NAME} PRIVATE include)

# 5. Link SDL2 to your executable (automatically handles SDL2 include paths)
if(TARGET SDL2::SDL2main)
    target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2main)
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2)