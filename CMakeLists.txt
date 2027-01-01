cmake_minimum_required(VERSION 3.12 FATAL_ERROR)

# Adopt modern ExternalProject and custom-command behavior when supported.
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
if(POLICY CMP0175)
    cmake_policy(SET CMP0175 NEW)
endif()

if(APPLE)
     if(NOT CMAKE_OSX_DEPLOYMENT_TARGET)
        set(CMAKE_OSX_DEPLOYMENT_TARGET "10.12" CACHE STRING "" FORCE)
    endif()
endif()

project(openconnect-gui
    VERSION 1.0.0
    HOMEPAGE_URL https://github.com/ojooubeh/openconnect-plus
    LANGUAGES CXX
)

message(STATUS "Building ${PROJECT_NAME} v${PROJECT_VERSION} [cmake]")

# The SHORT and COMPANY names affect the installation directory.
set(PRODUCT_NAME_SHORT "OpenConnect-Plus")
set(PRODUCT_NAME_COMPANY "OpenConnect+ Project")
set(PRODUCT_NAME_COMPANY_DOMAIN "openconnect-plus")
set(INTERNAL_PROJECT_VERSION "1.0.0")

# The long name is used as the installer description
# and About screen description.
set(PRODUCT_NAME_LONG "OpenConnect+ - enhanced OpenConnect VPN client")
set(PRODUCT_FORK_VERSION "1.0.0")
# OpenConnect+ fork metadata and packaging overrides (2027-01-01).

# Printed in the About screen
set(PRODUCT_NAME_COPYRIGHT_SHORT "Copyright (C) 2016-2024 Red Hat Inc., Nikos Mavrogiannopoulos, Lubomir Carik and others")
set(PRODUCT_NAME_COPYRIGHT_FULL "Copyright (C) 2014-2015 Red Hat Inc.<br>Copyright (C) 2016-2024 Nikos Mavrogiannopoulos<br>Copyright (C) 2016-2024 Lubomir Carik<br>Copyright (C) 2020-2024 David Woodhouse<br>Copyright (C) 2021-2024 Dimitri Papadopoulos Orfanos<br>Copyright (C) 2023-2024 Marios Paouris")

# The application name / main window title / installer app name
set(APP_NAME "OpenConnect+")
# Fork-specific GitHub release and support endpoints.

set(GITLAB_LATEST_RELEASE_URL "https://github.com/ojooubeh/openconnect-plus/releases/latest")
set(APP_RELEASES_URL "https://github.com/ojooubeh/openconnect-plus/releases/latest")
set(APP_DOWNLOAD_WIN_URL "https://github.com/ojooubeh/openconnect-plus/releases/download/v%1/OpenConnect-Plus-Setup.exe")
set(APP_ISSUES_URL "https://github.com/ojooubeh/openconnect-plus/issues")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/CMake/Modules/")
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/CMake/Includes/")

set(SIGN_EXE "false" CACHE STRING "When set to true the executable will be signed")

include(ProjectSettings)
include(ProjectDependencies)

if(MINGW)
    # FIXME: upgrading CMake from 3.15 to newer version fails on packaging
    # because objdump.exe is not supported (actually the exe suffix break it)
    # TODO: bundling dependencies use CMake deprecated function; need update..
    find_program(CMAKE_OBJDUMP NAMES objdump.exe)
    string(REGEX REPLACE "\\.exe$" "" CMAKE_OBJDUMP ${CMAKE_OBJDUMP})

endif()

add_subdirectory(src)

install(FILES LICENSE.txt THIRD-PARTY-NOTICES.txt FORK-NOTICE.md
    DESTINATION .
    COMPONENT App
)
install(DIRECTORY THIRD-PARTY-LICENSES/
    DESTINATION THIRD-PARTY-LICENSES
    COMPONENT App
)

include(clang-format)
include(git_revision_main)
include(build_timestamp_main)

include(ProjectPackage)
