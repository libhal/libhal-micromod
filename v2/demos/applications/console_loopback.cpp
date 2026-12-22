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
  // Uses the port directly, rather than stdio
  static std::array<hal::byte, 128> receive_buffer{};
  hal::micromod::setup_console(hal::static_ref(receive_buffer));
  auto console = hal::micromod::console();

  hal::write(*console, "Anything sent is echoed back.\n");

  auto echoed = console->receive_count();
  while (true) {
    auto const received = console->receive_buffer();
    // Both counts only grow, and unsigned math keeps their difference right
    // when they wrap. Indexes into received wrap around its end.
    while (echoed != console->receive_count()) {
      std::array<hal::byte, 1> const byte{ received[echoed] };
      console->write({ byte });
      echoed++;
    }
  }
}
