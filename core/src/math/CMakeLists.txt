add_library(retronomicon-math STATIC point.cpp rect.cpp vec2.cpp)
target_compile_features(retronomicon-math PUBLIC cxx_std_17)
target_include_directories(retronomicon-math PUBLIC "${PROJECT_SOURCE_DIR}/include")
set_target_properties(retronomicon-math PROPERTIES POSITION_INDEPENDENT_CODE ON)
