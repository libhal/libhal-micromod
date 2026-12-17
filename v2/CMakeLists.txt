# Copyright 2026 Khalil Estell and the libhal contributors
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

cmake_minimum_required(VERSION 4.5)
project(micromod LANGUAGES CXX)

# libhal cmake utilities from libhal-cmake-util
# Source: https://github.com/libhal/libhal-cmake-util
find_package(LibhalCMakeUtil REQUIRED)

find_package(libhal REQUIRED)
find_package(libhal-util REQUIRED)
find_package(libhal-arm-mcu REQUIRED)

libhal_project_init()

# The sources for each board. conanfile.py's BOARDS lists the same boards.
if(LIBHAL_MICROMOD_BOARD STREQUAL "mod-stm32f1-v4")
    set(board_sources
        src/stm32f1/common.cpp
        src/stm32f1/platform_init_internal_clock.cpp
        src/stm32f1/software_spi.cpp
    )
elseif(LIBHAL_MICROMOD_BOARD STREQUAL "mod-stm32f1-v5")
    set(board_sources
        src/stm32f1/common.cpp
        src/stm32f1/platform_init_8mhz_crystal.cpp
        src/stm32f1/software_spi.cpp
    )
elseif(LIBHAL_MICROMOD_BOARD STREQUAL "mod-stm32f1-p7")
    set(board_sources
        src/stm32f1/common.cpp
        src/stm32f1/platform_init_8mhz_crystal.cpp
        src/stm32f1/hardware_spi.cpp
    )
else()
    message(FATAL_ERROR
        "Unknown MicroMod board '${LIBHAL_MICROMOD_BOARD}' (see conanfile.py's "
        "`micromod_board` option)")
endif()

libhal_add_library(micromod
    MODULES modules/micromod.cppm
    SOURCES ${board_sources}
)

# The interface only uses libhal. The board's sources use the rest.
target_link_libraries(micromod
    PUBLIC
        libhal::libhal
    PRIVATE
        libhal::util
        libhal::arm-mcu
)

libhal_apply_compile_options(micromod)
libhal_install_library(micromod NAMESPACE libhal PACKAGE_NAME libhal-micromod)
