
cmake_minimum_required(VERSION 3.16)

project(MatrixToolkit
    VERSION 1.0.0
    DESCRIPTION "A C++ Linear Algebra and Geometry Toolkit"
    LANGUAGES CXX
)

# ==========================================
# 1. Library configuration
# ==========================================

add_library(matrix_toolkit INTERFACE)

add_library(MatrixToolkit::MatrixToolkit
    ALIAS matrix_toolkit
)

target_include_directories(matrix_toolkit
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(matrix_toolkit
    INTERFACE
        cxx_std_17
)

# ==========================================
# 2. Examples configuration
# ==========================================

option(MTK_BUILD_EXAMPLES
    "Build MatrixToolkit examples"
    ON
)

if(MTK_BUILD_EXAMPLES)

    add_executable(core_example
        examples/core_example.cpp
    )

    target_link_libraries(core_example
        PRIVATE MatrixToolkit::MatrixToolkit
    )

endif()

# ==========================================
# 3. Testing configuration
# ==========================================

include(CTest)

option(MTK_BUILD_TESTS
    "Build MatrixToolkit tests"
    ON
)

if(BUILD_TESTING AND MTK_BUILD_TESTS)

    add_executable(core_tests
        tests/core_tests.cpp
    )

    target_link_libraries(core_tests
        PRIVATE MatrixToolkit::MatrixToolkit
    )

    add_test(
        NAME CoreTests
        COMMAND core_tests
    )

endif()
