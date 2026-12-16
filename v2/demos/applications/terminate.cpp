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

import std;

import hal;
import hal.util;
import hal.micromod;

void application()
{
  using namespace std::chrono_literals;

  static std::array<hal::byte, 32> receive_buffer{};
  auto console = hal::micromod::console(receive_buffer);

  hal::write(*console,
             "Throwing an exception nothing catches in 5 seconds. The LED "
             "then blinks twice and pauses, forever.\n");
  hal::sleep_for(5s);

  hal::write(*console, "Throwing hal::unknown now...\n");
  throw hal::unknown(nullptr);
}
