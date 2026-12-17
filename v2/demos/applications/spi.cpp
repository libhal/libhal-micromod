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
  using namespace mp_units::si::unit_symbols;

  static std::array<hal::byte, 32> receive_buffer{};
  auto console = hal::micromod::console(receive_buffer);

  static hal::no_op_lock single_context;
  static hal::spi_bus_manager bus(hal::micromod::spi(), single_context);
  static auto device = bus.acquire_channel(hal::micromod::spi_chip_select(),
                                           { .clock_rate = 1 * MHz });

  hal::write(*console, "Connect SDO to SDI to read back what is sent.\n");

  std::array<hal::byte, 4> const sent{ 0xDE, 0xAD, 0xBE, 0xEF };
  while (true) {
    std::array<hal::byte, 4> received{};
    // Selects the device for the length of the transfer
    device.transfer({ sent }, { received });
    hal::write(*console, "Received:");
    for (auto const byte : received) {
      hal::print<8>(*console, " 0x%02" PRIX8, byte);
    }
    hal::write(*console, "\n");
    hal::sleep_for(1s);
  }
}
