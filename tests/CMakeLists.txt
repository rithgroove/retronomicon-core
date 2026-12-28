# tests/CMakeLists.txt

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS test_*.cpp)

add_executable(engine_tests ${TEST_SOURCES})

target_link_libraries(engine_tests
    PRIVATE
        retronomicon
        Catch2::Catch2WithMain
)

target_include_directories(engine_tests
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/external/catch2/src
)

include("${RETRO_DIR}/cmake/RetronomiconTests.cmake")
retronomicon_register_tests(engine_tests)
