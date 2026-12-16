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
  static std::array<hal::byte, 32> console_buffer{};
  auto console = hal::micromod::console(console_buffer);

  hal::micromod::can_bus_manager()->baud_rate(1'000'000);

  static std::array<hal::can_message, 32> can_buffer{};
  auto can = hal::micromod::can_transceiver(can_buffer);

  // A mask of 0 compares no bits, so these two filters accept every ID
  hal::micromod::can_mask_filter<0>()->allow(
    hal::can_mask{ .id = 0, .mask = 0 });
  hal::micromod::can_extended_mask_filter<0>()->allow(
    hal::can_mask_ext{ .id = 0, .mask = 0 });

  hal::write(*console, "Waiting for CAN messages at 1 Mbit/s...\n");

  hal::usize printed = 0;
  while (true) {
    auto const received = can->receive_buffer();
    // Indexes into received wrap around its end
    while (printed != can->receive_count()) {
      auto const message = received[printed];
      hal::print<64>(*console,
                     "id = 0x%" PRIX32 ", length = %u, payload =",
                     message.id,
                     static_cast<unsigned>(message.length));
      for (auto const byte : std::span(message.payload).first(message.length)) {
        hal::print<8>(*console, " 0x%02X", static_cast<unsigned>(byte));
      }
      hal::write(*console, "\n");
      printed++;
    }
  }
}
