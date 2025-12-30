cmake_minimum_required(VERSION 3.16)
project(SudokuGame VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Widgets)

set(SOURCES
    main.cpp
    MainWindow.cpp
    SudokuModel.cpp
    SudokuGridWidget.cpp
)

set(HEADERS
    MainWindow.h
    SudokuModel.h
    SudokuGridWidget.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::Widgets
)

# Optional: Enable okiidoku library support
# Uncomment and configure the following if you have okiidoku installed:
# find_path(OKIIDOKU_INCLUDE_DIR okiidoku/solver.h)
# if(OKIIDOKU_INCLUDE_DIR)
#     target_include_directories(${PROJECT_NAME} PRIVATE ${OKIIDOKU_INCLUDE_DIR})
#     target_compile_definitions(${PROJECT_NAME} PRIVATE USE_OKIIDOKU)
#     # Add okiidoku library linking if needed:
#     # target_link_libraries(${PROJECT_NAME} okiidoku)
# endif()

