include_guard(GLOBAL)
include("${CMAKE_CURRENT_LIST_DIR}/../external/catch2/extras/Catch.cmake")

# Discovery itself executes the test binary. Keep building the executables
# for deployment even when the host cannot run them.
function(retronomicon_register_tests target)
    if(CMAKE_CROSSCOMPILING AND NOT CMAKE_CROSSCOMPILING_EMULATOR)
        message(STATUS "Building ${target} for target-side execution (no emulator)")
        return()
    endif()

    catch_discover_tests(${target})
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${target}
        COMMENT "Running ${target}..."
        VERBATIM)
endfunction()
