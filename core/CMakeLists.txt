cmake_minimum_required(VERSION 3.15)
project(retronomicon-core LANGUAGES CXX)

add_subdirectory(src/math)
add_subdirectory(src/asset)

# Link the object target directly so its compiled loaders enter the archive.
add_library(retronomicon-core STATIC)
add_library(Retronomicon::Core ALIAS retronomicon-core)
target_compile_features(retronomicon-core PUBLIC cxx_std_17)
target_include_directories(retronomicon-core PUBLIC include)
target_link_libraries(retronomicon-core
    PUBLIC retronomicon-math
    PRIVATE retronomicon-asset
)
set_target_properties(retronomicon-core PROPERTIES POSITION_INDEPENDENT_CODE ON)
