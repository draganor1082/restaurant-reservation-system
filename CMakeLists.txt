cmake_minimum_required(VERSION 3.16)

project(RestaurantReservationSystem LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# --- SQLiteCpp ---
FetchContent_Declare(
    SQLiteCpp
    GIT_REPOSITORY https://github.com/SRombauts/SQLiteCpp.git
    GIT_TAG        3.3.2
)

set(SQLITECPP_INTERNAL_SQLITE ON CACHE BOOL "" FORCE)
set(SQLITECPP_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SQLITECPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SQLITECPP_RUN_CPPLINT OFF CACHE BOOL "" FORCE)
set(SQLITECPP_RUN_CPPCHECK OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SQLiteCpp)

# --- Main executable ---
add_executable(restaurant
    src/main.cpp
    "include/Models/Customer.hpp"
    "include/Models/Time.hpp"
    "include/Models/Date.hpp"
    "include/Database/Database.hpp"
    "include/pch.hpp"
    "include/Models/Reservation.hpp"
    "include/Services/ReservationService.hpp"
    "include/Table/Table.hpp"
    "include/Table/RegularTable.hpp"
    "include/Table/VIPTable.hpp"
    "include/Application/ConsoleApplication.hpp"
    "src/Table/Table.cpp"
    "src/Table/VIPTable.cpp"
    "src/Table/RegularTable.cpp"
    "src/Models/Time.cpp"
    "src/Models/Reservation.cpp"
    "src/Models/Date.cpp"
    "src/Services/ReservationService.cpp"
    "src/Application/ConsoleApplication.cpp"
    "src/Database/Database.cpp"
)

target_include_directories(restaurant PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(restaurant PRIVATE SQLiteCpp)

target_precompile_headers(restaurant PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_SOURCE_DIR}/include/pch.hpp>"
)

# --- GoogleTest ---
enable_testing()

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# --- Tests executable ---
add_executable(restaurant_tests
    Tests/ReservationTests.cpp
    "src/Models/Reservation.cpp"
    "src/Models/Date.cpp"
    "src/Models/Time.cpp"
    "src/Table/Table.cpp"
    "src/Table/RegularTable.cpp"
    "src/Table/VIPTable.cpp"
    "src/Services/ReservationService.cpp"
    "src/Application/ConsoleApplication.cpp"
    "include/Application/ConsoleApplication.hpp"
    "src/Database/Database.cpp"
)

target_include_directories(restaurant_tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(restaurant_tests PRIVATE GTest::gtest_main SQLiteCpp)

include(GoogleTest)
gtest_discover_tests(restaurant_tests)

target_precompile_headers(restaurant_tests PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_SOURCE_DIR}/include/pch.hpp>"
)

add_custom_command(TARGET restaurant POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/database
        $<TARGET_FILE_DIR:restaurant>/database
)