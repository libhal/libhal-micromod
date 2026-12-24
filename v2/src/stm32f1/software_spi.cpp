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

module hal.micromod;

import std;

import hal;
import hal.util;
import hal.arm_mcu.stm32f1;

namespace hal::micromod::inline v2 {
hal::static_ref<hal::raw_spi_bus> spi()
{
  // These boards connect SPI1's data pins the wrong way round: the connector's
  // SDO (controller out) goes to PA6, which is SPI1's input, and SDI goes to
  // PA7, its output. SPI1 can't swap them, so the pins are driven in software.
  static hal::stm32f1::output_pin sck(hal::stm32f1::pa5);
  static hal::stm32f1::output_pin copi(hal::stm32f1::pa6);
  static hal::stm32f1::input_pin cipo(hal::stm32f1::pa7);
  static hal::bit_bang_spi bus(sck, copi, cipo, uptime_clock());
  return bus;
}
}  // namespace hal::micromod::inline v2
