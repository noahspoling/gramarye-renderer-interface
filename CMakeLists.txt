cmake_minimum_required(VERSION 3.27)
project(gramarye-renderer-interface C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# WebAssembly toggle
option(BUILD_WEB "Build with Emscripten (WebAssembly)" OFF)

if(EMSCRIPTEN OR BUILD_WEB)
    set(PLATFORM Web CACHE STRING "" FORCE)
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()

# Option to build as shared or static (default static)
option(BUILD_SHARED_LIBS "Build shared library" OFF)

# Collect source files
file(GLOB SRC_FILES "src/*.c")

# Create library
add_library(gramarye-renderer-interface 
    ${SRC_FILES}
)

# Add include directories
target_include_directories(gramarye-renderer-interface PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# No external dependencies - this is a pure interface library
# (No raylib, no game-specific code, no gramarye-libcore unless needed for basic types)

# Export for CMake
option(GRAMARYE_RENDERER_INTERFACE_INSTALL "Install gramarye-renderer-interface" OFF)

if(GRAMARYE_RENDERER_INTERFACE_INSTALL)
    include(GNUInstallDirs)
    install(TARGETS gramarye-renderer-interface
        EXPORT rendererInterfaceTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )

    install(EXPORT rendererInterfaceTargets
        FILE rendererInterfaceTargets.cmake
        NAMESPACE gramarye-renderer-interface::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/renderer-interface
    )
endif()

# For FetchContent compatibility
if(NOT TARGET gramarye-renderer-interface::gramarye-renderer-interface)
    add_library(gramarye-renderer-interface::gramarye-renderer-interface ALIAS gramarye-renderer-interface)
endif()

