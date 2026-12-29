include_guard(GLOBAL)
include("${CMAKE_CURRENT_LIST_DIR}/../external/catch2/extras/Catch.cmake")

# Discovery itself executes the test binary. Keep building the executables
# for deployment even when the host cannot run them.
function(retronomicon_register_tests target)
    if(CMAKE_CROSSCOMPILING AND NOT CMAKE_CROSSCOMPILING_EMULATOR)
        message(STATUS "Building ${target} for target-side execution (no emulator)")
        return()
    endif()

    # Catch2 needs CMake 3.19 to list its tests in CTest. The build runs them either way.
    if(CMAKE_VERSION VERSION_LESS 3.19)
        message(STATUS "CMake ${CMAKE_VERSION} is too old to list ${target} in CTest")
    else()
        catch_discover_tests(${target})
    endif()
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${target}
        COMMENT "Running ${target}..."
        VERBATIM)
endfunction()
