include(FetchContent)
include(CTest)

enable_testing()

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.4
)
FetchContent_MakeAvailable(Catch2)

add_executable(qtss_core_tests
    test_game.cpp
    test_reel.cpp
)

target_link_libraries(qtss_core_tests
    PRIVATE
        qtss_core
        Catch2::Catch2WithMain
)

target_compile_features(qtss_core_tests PRIVATE cxx_std_20)

include(Catch)
catch_discover_tests(qtss_core_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)
