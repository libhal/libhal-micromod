// Copyright 2026 Khalil Estell and the libhal contributors
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <cinttypes>

import std;

import hal;
import hal.util;
import hal.micromod;

void application()
{
  using namespace std::chrono_literals;

  static std::array<hal::byte, 32> receive_buffer{};
  auto console = hal::micromod::console(receive_buffer);
  auto i2c = hal::micromod::i2c();

  while (true) {
    hal::write(*console, "Devices found:");
    // 0x00-0x07 and 0x78-0x7F are reserved addresses.
    for (hal::byte address = 0x08; address < 0x78; address++) {
      if (hal::probe(*i2c, address)) {
        hal::print<8>(*console, " 0x%02" PRIX8, address);
      }
    }
    hal::write(*console, "\n");
    hal::sleep_for(1s);
  }
}
