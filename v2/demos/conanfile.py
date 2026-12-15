#!/usr/bin/python
#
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

from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout


class demos(ConanFile):
    settings = "compiler", "build_type", "os", "arch"
    options = {"micromod_board": ["ANY"]}
    default_options = {"micromod_board": "unspecified"}

    def layout(self):
        build_folder = "-".join([
            str(self.options.micromod_board),
            str(self.settings.compiler),
            str(self.settings.compiler.version),
        ])
        cmake_layout(self, build_folder=f"build/{build_folder}")

    def build_requirements(self):
        self.tool_requires("cmake/[^4.5.0]")
        self.tool_requires("ninja/[^1.13.1]")
        self.tool_requires("libhal-cmake-util/[^5.0.17]")

    def requirements(self):
        self.requires("libhal-micromod/latest")
        # TODO(#44): drop include_prerelease once libhal 5.0.0 and libhal-util
        # 6.0.0 are released.
        self.requires("libhal/[>=5.0.0-alpha.37 <6, include_prerelease]")
        self.requires("libhal-util/[>=6.0.0-alpha.25 <7, include_prerelease]")
        self.requires("libexcept/[>=0.1.18 <0.2]")

    def generate(self):
        toolchain = CMakeToolchain(self)
        toolchain.generator = "Ninja"
        toolchain.generate()
        CMakeDeps(self).generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
