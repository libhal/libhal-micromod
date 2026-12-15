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
  auto a0 = hal::micromod::a0();
  auto a1 = hal::micromod::a1();

  while (true) {
    // Each reading goes from 0 (0 V) to 65,535 (3.3 V)
    hal::u32 const reading0 = a0->read();
    hal::u32 const reading1 = a1->read();
    hal::print<64>(
      *console, "A0 = %5" PRIu32 ", A1 = %5" PRIu32 "\n", reading0, reading1);
    hal::sleep_for(250ms);
  }
}
