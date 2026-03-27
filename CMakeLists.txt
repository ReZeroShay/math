cmake_minimum_required(VERSION 3.21.0)
project(witch_math VERSION 0.1.0 LANGUAGES CXX)

add_library(${PROJECT_NAME} INTERFACE)

target_include_directories(${PROJECT_NAME}
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(${PROJECT_NAME} INTERFACE cxx_std_23)
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} INTERFACE -fno-exceptions)
    target_compile_options(${PROJECT_NAME} INTERFACE -fno-unwind-tables)
    target_compile_options(${PROJECT_NAME} INTERFACE -fno-rtti)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(${PROJECT_NAME} INTERFACE /D_HAS_EXCEPTIONS=0)
    target_compile_options(${PROJECT_NAME} INTERFACE /utf-8)
endif()

add_library(witch_cult::witch_math ALIAS ${PROJECT_NAME})


if (PROJECT_IS_TOP_LEVEL)
    include(CTest)
endif()

enable_testing()
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()


include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(
    TARGETS witch_math
    EXPORT witch_mathTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(
    EXPORT witch_mathTargets
    FILE witch_mathTargets.cmake
    NAMESPACE witch_cult::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/witch_math
)

install(
    DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)

configure_package_config_file(
    "cmake/witch_mathConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/witch_mathConfig.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/witch_math"
)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/witch_mathConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/witch_mathConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/witch_mathConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/witch_math
)
