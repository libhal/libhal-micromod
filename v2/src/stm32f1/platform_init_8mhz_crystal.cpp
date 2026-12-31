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
import hal.arm_mcu.cortex_m;
import hal.arm_mcu.stm32f1;

namespace hal::micromod::inline v2 {
void initialize_platform()
{
  hal::cortex_m::initialize_interrupts<hal::stm32f1::irq::max>();

  // Run at the highest clock speed: the 8 MHz crystal times 9 is 72 MHz.
  hal::stm32f1::configure_clocks(hal::stm32f1::clock_tree{
    .high_speed_external = 8 * mp_units::si::unit_symbols::MHz,
    .pll = {
      .enable = true,
      .source = hal::stm32f1::pll_source::high_speed_external,
      .multiply = hal::stm32f1::pll_multiply::multiply_by_9,
    },
    .system_clock = hal::stm32f1::system_clock_select::pll,
    .ahb = {
      .divider = hal::stm32f1::ahb_divider::divide_by_1,
      .apb1 = {
        .divider = hal::stm32f1::apb_divider::divide_by_2,
      },
      .apb2 = {
        .divider = hal::stm32f1::apb_divider::divide_by_1,
        // 12 MHz. The ADC's limit is 14 MHz.
        .adc = {
          .divider = hal::stm32f1::adc_divider::divide_by_6,
        },
      },
    },
  });

  // hal::sleep_for() sleeps the processor until SysTick wakes it. Constructed
  // after the clocks are set up, since SysTick counts processor cycles. The
  // waiter installs itself. It has a clock of its own, because an application
  // may read uptime_clock() in an interrupt.
  static hal::cortex_m::systick_timer timer(
    hal::stm32f1::frequency(hal::stm32f1::peripheral::cpu));
  static hal::cortex_m::dwt_counter wait_clock(
    hal::stm32f1::frequency(hal::stm32f1::peripheral::cpu));
  static hal::cortex_m::wfi_waiter waiter(timer, wait_clock);
}
}  // namespace hal::micromod::inline v2
