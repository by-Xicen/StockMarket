cmake_minimum_required(VERSION 3.16)
project(StockMarket VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(SOURCES
    main.cpp
    src/StockData.cpp
    src/StockChartWidget.cpp
    src/StockDetailWidget.cpp
    src/StockListWidget.cpp
    src/PlayerInfoWidget.cpp
    src/PlayerPortfolio.cpp
    src/MarketSimulator.cpp
    src/MainWindow.cpp
)

set(HEADERS
    src/StockData.h
    src/StockChartWidget.h
    src/StockDetailWidget.h
    src/StockListWidget.h
    src/PlayerInfoWidget.h
    src/PlayerPortfolio.h
    src/MarketSimulator.h
    src/MainWindow.h
)

set(RESOURCES
    resources/resources.qrc
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${RESOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)
