add_library(qtss_core STATIC)

target_sources(qtss_core
    PRIVATE
        src/Rng.cpp
        src/Reel.cpp
        src/Paytable.cpp
        src/Game.cpp
)

target_include_directories(qtss_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(qtss_core
    PUBLIC cxx_std_20
)

# Optional aber sauber für größere Projekte:
set_target_properties(qtss_core PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
