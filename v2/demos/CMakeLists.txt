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

project(demos LANGUAGES CXX)

find_package(LibhalCMakeUtil REQUIRED)
find_package(libhal REQUIRED)
find_package(libhal-util REQUIRED)
find_package(libhal-micromod REQUIRED)
find_package(libexcept REQUIRED)

libhal_project_init()

set(DEMOS
    adc
    blinker
    can_sniffer
    console_loopback
    i2c
    pwm
    spi
    terminate
)

# These don't link printf(): they don't print through stdio, or only print plain
# text, which the compiler turns into puts(). The option below would add it.
set(DEMOS_WITHOUT_PRINTF
    blinker
    console_loopback
    pwm
    terminate
)

foreach(demo IN LISTS DEMOS)
    libhal_add_executable(${demo}
        SOURCES
            main.cpp
            exception_allocation.cpp
            applications/${demo}.cpp
        LINK_LIBRARIES
            libhal::libhal
            libhal::util
            libhal::micromod
            libexcept::libexcept
    )
    libhal_apply_icf(${demo})
    if(NOT demo IN_LIST DEMOS_WITHOUT_PRINTF)
        # The demos don't print floats, so link picolibc's printf() without them,
        # which saves about 5 KB. It still prints 64-bit integers, and prints
        # "*float*" for a float. To print floats, remove this option.
        target_link_options(${demo} PRIVATE
            LINKER:--defsym=vfprintf=__l_vfprintf
        )
    endif()
    libhal_create_hex_file_from(${demo})
    libhal_create_binary_file_from(${demo})
    libhal_print_size_of(${demo})
endforeach()
