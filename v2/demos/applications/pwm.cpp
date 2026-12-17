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
  using namespace mp_units::si::unit_symbols;

  // The two pins run at different frequencies and fade in opposite directions
  auto pwm0 = hal::micromod::pwm0();
  auto pwm1 = hal::micromod::pwm1();
  pwm0->frequency(1 * kHz);
  pwm1->frequency(20 * kHz);
  auto channel0 = pwm0->channels()[0];
  auto channel1 = pwm1->channels()[0];

  while (true) {
    for (hal::u16 percent = 0; percent <= 100; percent++) {
      hal::u16 const opposite_percent = 100 - percent;
      channel0.duty_cycle(hal::scale{ percent, 100 });
      channel1.duty_cycle(hal::scale{ opposite_percent, 100 });
      hal::sleep_for(20ms);
    }
  }
}
