message(STATUS "==== Processing ${CMAKE_CURRENT_LIST_FILE} ====")

# The workspace supplies the graphics target. A standalone engine build can
# use a sibling checkout or an explicit source directory.
if(NOT TARGET Retronomicon::Graphics)
    set(RETRONOMICON_GRAPHICS_SOURCE_DIR "${RETRO_DIR}/../retronomicon-graphics"
        CACHE PATH "Shared Retronomicon graphics source")
    add_subdirectory("${RETRONOMICON_GRAPHICS_SOURCE_DIR}" retronomicon_graphics_build)
endif()

if(NOT TARGET Retronomicon::Input)
    set(RETRONOMICON_INPUT_SOURCE_DIR "${RETRO_DIR}/../retronomicon-input"
        CACHE PATH "Shared Retronomicon input source")
    add_subdirectory("${RETRONOMICON_INPUT_SOURCE_DIR}" retronomicon_input_build)
endif()

# Collect engine modules
add_subdirectory(entity)
add_subdirectory(component)
add_subdirectory(system)
add_subdirectory(manager)
add_subdirectory(animation)
target_link_libraries(retronomicon-animation PUBLIC Retronomicon::Core)
add_subdirectory(engine)
add_subdirectory(scene)

# Object libraries compile independently of the engine aggregate.
foreach(part IN ITEMS entity component system manager engine scene)
    target_link_libraries(retronomicon-${part} PRIVATE Retronomicon::Graphics Retronomicon::Input)
endforeach()

# Define the main retronomicon engine library
add_library(retronomicon)

# Link subsystem libraries
target_link_libraries(retronomicon
    PUBLIC
        Retronomicon::Graphics
        retronomicon-entity
        retronomicon-component
        retronomicon-system
        retronomicon-manager
        Retronomicon::Core
        retronomicon-animation
        Retronomicon::Input
        retronomicon-engine
        retronomicon-scene
)

# Global engine include path
target_include_directories(retronomicon
    PUBLIC ${RETRO_DIR}/include
)
