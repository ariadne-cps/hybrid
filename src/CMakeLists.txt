add_library(HYBRID_SRC OBJECT
    discrete_location.cpp
    hybrid_box_set.cpp
)
target_include_directories(HYBRID_SRC PRIVATE "${PROJECT_SOURCE_DIR}/include/hybrid")
