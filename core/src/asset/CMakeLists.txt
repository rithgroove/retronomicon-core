add_library(retronomicon-asset OBJECT binary_asset.cpp image_asset.cpp text_asset.cpp text_layout.cpp)
target_compile_features(retronomicon-asset PUBLIC cxx_std_17)
target_include_directories(retronomicon-asset
    PUBLIC "${PROJECT_SOURCE_DIR}/include"
    PRIVATE "${PROJECT_SOURCE_DIR}/../external"
)
set_target_properties(retronomicon-asset PROPERTIES POSITION_INDEPENDENT_CODE ON)
