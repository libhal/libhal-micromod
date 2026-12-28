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
from conan.tools.cmake import CMake, cmake_layout, CMakeToolchain, CMakeDeps
from conan.tools.files import copy
from conan.errors import ConanInvalidConfiguration
from conan.tools.build import check_min_cppstd
from pathlib import Path


required_conan_version = ">=2.2.0"

# The MicroMod processor boards this library supports. CMakeLists.txt picks
# each one's sources.
BOARDS = ["mod-stm32f1-v4", "mod-stm32f1-v5", "mod-stm32f1-p7"]


class libhal_micromod_conan(ConanFile):
    name = "libhal-micromod"
    license = "Apache-2.0"
    url = "https://github.com/libhal/libhal-micromod"
    homepage = "https://github.com/libhal/libhal-micromod"
    description = ("Board library for SparkFun MicroMod processor boards, for "
                   "libhal 5")
    topics = ("micromod", "libhal", "driver")
    settings = "compiler", "build_type", "os", "arch"
    exports_sources = "modules/*", "src/*", "CMakeLists.txt"
    package_type = "static-library"
    shared = False

    options = {"micromod_board": ["ANY"]}
    default_options = {"micromod_board": "unspecified"}
    options_description = {
        "micromod_board": "The processor board, such as mod-stm32f1-v5",
    }

    def export_sources(self):
        # These files are in the root of the repository.
        root = Path(self.recipe_folder).parent
        copy(self, "LICENSE", src=root, dst=self.export_sources_folder)
        copy(self, "NOTICE", src=root, dst=self.export_sources_folder)

    def set_version(self):
        # Use latest if not specified via command line
        if not self.version:
            self.version = "latest"

    def validate(self):
        if self.settings.get_safe("compiler.cppstd"):
            check_min_cppstd(self, "23")

        board = str(self.options.micromod_board)
        if board not in BOARDS:
            raise ConanInvalidConfiguration(
                f"MicroMod board '{board}' is not supported. Use one of: "
                f"{', '.join(BOARDS)}")

    def build_requirements(self):
        self.tool_requires("cmake/[^4.5.0]")
        self.tool_requires("ninja/[^1.3.0]")
        self.tool_requires("libhal-cmake-util/[^5.0.17]")

    def requirements(self):
        # TODO(#44): drop include_prerelease once libhal 5.0.0, libhal-util
        # 6.0.0 and libhal-arm-mcu 2.0.0 are released.
        self.requires("libhal/[>=5.0.0-alpha.42 <6, include_prerelease]",
                      transitive_headers=True)
        self.requires("libhal-util/[>=6.0.0-alpha.26 <7, include_prerelease]")
        self.requires(
            "libhal-arm-mcu/[>=2.0.0-alpha.16 <3, include_prerelease]")

    def package_id(self):
        # This library holds libhal-arm-mcu's drivers by value, so it must be
        # rebuilt whenever that library changes.
        self.info.requires["libhal-arm-mcu"].full_version_mode()

    def layout(self):
        build_folder = "-".join([
            str(self.options.micromod_board),
            str(self.settings.compiler),
            str(self.settings.compiler.version),
        ])
        cmake_layout(self, build_folder=f"build/{build_folder}")

    def generate(self):
        toolchain = CMakeToolchain(self)
        toolchain.generator = "Ninja"
        toolchain.variables["LIBHAL_MICROMOD_BOARD"] = str(
            self.options.micromod_board)
        toolchain.generate()
        CMakeDeps(self).generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        CMake(self).install()
        copy(self, "LICENSE",
             dst=Path(self.package_folder) / "licenses",
             src=self.source_folder)
        copy(self, "NOTICE",
             dst=Path(self.package_folder) / "licenses",
             src=self.source_folder)

    def package_info(self):
        # libhal_install_library() in CMakeLists.txt exports the CMake config,
        # so Conan doesn't generate one.
        self.cpp_info.set_property("cmake_find_mode", "none")
        self.cpp_info.builddirs.append("lib/cmake")
