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

// What every SparkFun MicroMod STM32F1 processor board (STM32F103C8) has in
// common. The boards differ in their crystal and in how SPI is wired, which
// are in the other files of this directory. The schematics are in
// datasheets/stm32f103-schematics.

module hal.micromod;

import std;

import hal;
import hal.arm_mcu.cortex_m;
import hal.arm_mcu.stm32f1;

namespace hal::micromod {
void reset()
{
  hal::cortex_m::reset();
}

hal::static_ref<hal::steady_clock> uptime_clock()
{
  static hal::cortex_m::dwt_counter counter(
    hal::stm32f1::frequency(hal::stm32f1::peripheral::cpu));
  return counter;
}

hal::static_ref<hal::output_pin> led()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pc13);
  return pin;
}

hal::static_ref<hal::serial> console(std::span<hal::byte> p_receive_buffer)
{
  static hal::stm32f1::usart usart1(hal::stm32f1::peripheral::usart1,
                                    p_receive_buffer);
  return usart1;
}

hal::static_ref<hal::serial> uart1(std::span<hal::byte> p_receive_buffer)
{
  static hal::stm32f1::usart usart2(hal::stm32f1::peripheral::usart2,
                                    p_receive_buffer);
  return usart2;
}

hal::static_ref<hal::serial> uart2(std::span<hal::byte> p_receive_buffer)
{
  static hal::stm32f1::usart usart3(hal::stm32f1::peripheral::usart3,
                                    p_receive_buffer);
  return usart3;
}

namespace {
hal::static_ref<hal::stm32f1::adc> adc()
{
  static hal::no_op_lock single_context;
  static hal::stm32f1::adc adc1(
    hal::stm32f1::peripheral::adc1, *uptime_clock(), single_context);
  return adc1;
}
}  // namespace

hal::static_ref<hal::adc16> a0()
{
  static hal::stm32f1::adc::channel channel(adc(), hal::stm32f1::adc_pins::pb0);
  return channel;
}

hal::static_ref<hal::adc16> a1()
{
  static hal::stm32f1::adc::channel channel(adc(), hal::stm32f1::adc_pins::pb1);
  return channel;
}

hal::static_ref<hal::pwm16> pwm0()
{
  static hal::stm32f1::pwm<hal::stm32f1::timer1::pa8> pwm;
  return pwm;
}

hal::static_ref<hal::pwm16> pwm1()
{
  static hal::stm32f1::pwm<hal::stm32f1::timer2::pa1> pwm;
  return pwm;
}

hal::static_ref<hal::i2c> i2c(hal::i2c_settings const& p_settings)
{
  static hal::stm32f1::polled_i2c i2c1(
    hal::stm32f1::peripheral::i2c1, uptime_clock(), p_settings);
  return i2c1;
}

hal::static_ref<hal::edge_triggered_interrupt> i2c_interrupt_pin()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pb5);
  return pin;
}

hal::static_ref<hal::output_pin> spi_chip_select()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pa4);
  return pin;
}

hal::static_ref<hal::output_pin> output_g0()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pa0);
  return pin;
}

hal::static_ref<hal::output_pin> output_g1()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pa15);
  return pin;
}

hal::static_ref<hal::output_pin> output_g2()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pb3);
  return pin;
}

hal::static_ref<hal::output_pin> output_g3()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pb4);
  return pin;
}

hal::static_ref<hal::output_pin> output_g4()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pb12);
  return pin;
}

hal::static_ref<hal::output_pin> output_g5()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pb13);
  return pin;
}

hal::static_ref<hal::output_pin> output_g6()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pb14);
  return pin;
}

hal::static_ref<hal::output_pin> output_g7()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pb15);
  return pin;
}

hal::static_ref<hal::output_pin> output_g8()
{
  static hal::stm32f1::output_pin pin(hal::stm32f1::pc13);
  return pin;
}

hal::static_ref<hal::input_pin> input_g0()
{
  static hal::stm32f1::input_pin pin(hal::stm32f1::pa0);
  return pin;
}

hal::static_ref<hal::input_pin> input_g1()
{
  static hal::stm32f1::input_pin pin(hal::stm32f1::pa15);
  return pin;
}

hal::static_ref<hal::input_pin> input_g2()
{
  static hal::stm32f1::input_pin pin(hal::stm32f1::pb3);
  return pin;
}

hal::static_ref<hal::input_pin> input_g3()
{
  static hal::stm32f1::input_pin pin(hal::stm32f1::pb4);
  return pin;
}

hal::static_ref<hal::input_pin> input_g4()
{
  static hal::stm32f1::input_pin pin(hal::stm32f1::pb12);
  return pin;
}

hal::static_ref<hal::input_pin> input_g5()
{
  static hal::stm32f1::input_pin pin(hal::stm32f1::pb13);
  return pin;
}

hal::static_ref<hal::input_pin> input_g6()
{
  static hal::stm32f1::input_pin pin(hal::stm32f1::pb14);
  return pin;
}

hal::static_ref<hal::input_pin> input_g7()
{
  static hal::stm32f1::input_pin pin(hal::stm32f1::pb15);
  return pin;
}

hal::static_ref<hal::input_pin> input_g8()
{
  static hal::stm32f1::input_pin pin(hal::stm32f1::pc13);
  return pin;
}

hal::static_ref<hal::edge_triggered_interrupt> interrupt_g0()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pa0);
  return pin;
}

hal::static_ref<hal::edge_triggered_interrupt> interrupt_g1()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pa15);
  return pin;
}

hal::static_ref<hal::edge_triggered_interrupt> interrupt_g2()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pb3);
  return pin;
}

hal::static_ref<hal::edge_triggered_interrupt> interrupt_g3()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pb4);
  return pin;
}

hal::static_ref<hal::edge_triggered_interrupt> interrupt_g4()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pb12);
  return pin;
}

hal::static_ref<hal::edge_triggered_interrupt> interrupt_g5()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pb13);
  return pin;
}

hal::static_ref<hal::edge_triggered_interrupt> interrupt_g6()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pb14);
  return pin;
}

hal::static_ref<hal::edge_triggered_interrupt> interrupt_g7()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pb15);
  return pin;
}

hal::static_ref<hal::edge_triggered_interrupt> interrupt_g8()
{
  static hal::stm32f1::edge_triggered_interrupt pin(hal::stm32f1::pc13);
  return pin;
}

namespace {
/// Every CAN driver shares CAN1. Its constructor throws if the buffer is empty,
/// which is how the functions below report that can_transceiver() wasn't called
/// first.
hal::static_ref<hal::stm32f1::can> can(
  std::span<hal::can_message> p_receive_buffer)
{
  static hal::no_op_lock single_context;
  static hal::stm32f1::can can1(single_context,
                                p_receive_buffer,
                                { .pins = hal::stm32f1::can_pins::pb9_pb8 });
  return can1;
}

/// A bank of CAN filters. Each `Number` is a different bank, claimed when the
/// first of its filters is used.
template<class Bank, hal::u8 Number>
Bank& can_filter_bank()
{
  static Bank bank(can({}));
  return bank;
}

/// Filter `Index` of filter bank `Number`
template<class Bank, hal::u8 Number, hal::u8 Index>
auto can_filter()
{
  // The bank is static, so its filters are too
  return hal::static_ref<typename Bank::filter>::unsafe_assume_static(
    can_filter_bank<Bank, Number>()[Index]);
}
}  // namespace

hal::static_ref<hal::can_transceiver> can_transceiver(
  std::span<hal::can_message> p_receive_buffer)
{
  return can(p_receive_buffer);
}

hal::static_ref<hal::can_bus_manager> can_bus_manager()
{
  static hal::stm32f1::can::bus_manager bus_manager(can({}));
  return bus_manager;
}

hal::static_ref<hal::can_interrupt> can_interrupt()
{
  static hal::stm32f1::can::interrupt interrupt(can({}));
  return interrupt;
}

hal::static_ref<hal::can_id_filter> can_identifier_filter0()
{
  return can_filter<hal::stm32f1::can::identifier_filters, 0, 0>();
}

hal::static_ref<hal::can_id_filter> can_identifier_filter1()
{
  return can_filter<hal::stm32f1::can::identifier_filters, 0, 1>();
}

hal::static_ref<hal::can_id_filter> can_identifier_filter2()
{
  return can_filter<hal::stm32f1::can::identifier_filters, 0, 2>();
}

hal::static_ref<hal::can_id_filter> can_identifier_filter3()
{
  return can_filter<hal::stm32f1::can::identifier_filters, 0, 3>();
}

hal::static_ref<hal::can_id_filter> can_identifier_filter4()
{
  return can_filter<hal::stm32f1::can::identifier_filters, 1, 0>();
}

hal::static_ref<hal::can_id_filter> can_identifier_filter5()
{
  return can_filter<hal::stm32f1::can::identifier_filters, 1, 1>();
}

hal::static_ref<hal::can_id_filter> can_identifier_filter6()
{
  return can_filter<hal::stm32f1::can::identifier_filters, 1, 2>();
}

hal::static_ref<hal::can_id_filter> can_identifier_filter7()
{
  return can_filter<hal::stm32f1::can::identifier_filters, 1, 3>();
}

hal::static_ref<hal::can_mask_filter> can_mask_filter0()
{
  return can_filter<hal::stm32f1::can::mask_filters, 0, 0>();
}

hal::static_ref<hal::can_mask_filter> can_mask_filter1()
{
  return can_filter<hal::stm32f1::can::mask_filters, 0, 1>();
}

hal::static_ref<hal::can_mask_filter> can_mask_filter2()
{
  return can_filter<hal::stm32f1::can::mask_filters, 1, 0>();
}

hal::static_ref<hal::can_mask_filter> can_mask_filter3()
{
  return can_filter<hal::stm32f1::can::mask_filters, 1, 1>();
}

hal::static_ref<hal::can_mask_filter> can_mask_filter4()
{
  return can_filter<hal::stm32f1::can::mask_filters, 2, 0>();
}

hal::static_ref<hal::can_mask_filter> can_mask_filter5()
{
  return can_filter<hal::stm32f1::can::mask_filters, 2, 1>();
}

hal::static_ref<hal::can_mask_filter> can_mask_filter6()
{
  return can_filter<hal::stm32f1::can::mask_filters, 3, 0>();
}

hal::static_ref<hal::can_mask_filter> can_mask_filter7()
{
  return can_filter<hal::stm32f1::can::mask_filters, 3, 1>();
}

hal::static_ref<hal::can_id_ext_filter> can_extended_identifier_filter0()
{
  return can_filter<hal::stm32f1::can::extended_identifier_filters, 0, 0>();
}

hal::static_ref<hal::can_id_ext_filter> can_extended_identifier_filter1()
{
  return can_filter<hal::stm32f1::can::extended_identifier_filters, 0, 1>();
}

hal::static_ref<hal::can_id_ext_filter> can_extended_identifier_filter2()
{
  return can_filter<hal::stm32f1::can::extended_identifier_filters, 1, 0>();
}

hal::static_ref<hal::can_id_ext_filter> can_extended_identifier_filter3()
{
  return can_filter<hal::stm32f1::can::extended_identifier_filters, 1, 1>();
}

hal::static_ref<hal::can_id_ext_filter> can_extended_identifier_filter4()
{
  return can_filter<hal::stm32f1::can::extended_identifier_filters, 2, 0>();
}

hal::static_ref<hal::can_id_ext_filter> can_extended_identifier_filter5()
{
  return can_filter<hal::stm32f1::can::extended_identifier_filters, 2, 1>();
}

hal::static_ref<hal::can_id_ext_filter> can_extended_identifier_filter6()
{
  return can_filter<hal::stm32f1::can::extended_identifier_filters, 3, 0>();
}

hal::static_ref<hal::can_id_ext_filter> can_extended_identifier_filter7()
{
  return can_filter<hal::stm32f1::can::extended_identifier_filters, 3, 1>();
}

hal::static_ref<hal::can_mask_ext_filter> can_extended_mask_filter0()
{
  return can_filter<hal::stm32f1::can::extended_mask_filter, 0, 0>();
}

hal::static_ref<hal::can_mask_ext_filter> can_extended_mask_filter1()
{
  return can_filter<hal::stm32f1::can::extended_mask_filter, 1, 0>();
}

hal::static_ref<hal::can_mask_ext_filter> can_extended_mask_filter2()
{
  return can_filter<hal::stm32f1::can::extended_mask_filter, 2, 0>();
}

hal::static_ref<hal::can_mask_ext_filter> can_extended_mask_filter3()
{
  return can_filter<hal::stm32f1::can::extended_mask_filter, 3, 0>();
}

hal::static_ref<hal::can_mask_ext_filter> can_extended_mask_filter4()
{
  return can_filter<hal::stm32f1::can::extended_mask_filter, 4, 0>();
}

hal::static_ref<hal::can_mask_ext_filter> can_extended_mask_filter5()
{
  return can_filter<hal::stm32f1::can::extended_mask_filter, 5, 0>();
}

hal::static_ref<hal::can_mask_ext_filter> can_extended_mask_filter6()
{
  return can_filter<hal::stm32f1::can::extended_mask_filter, 6, 0>();
}

hal::static_ref<hal::can_mask_ext_filter> can_extended_mask_filter7()
{
  return can_filter<hal::stm32f1::can::extended_mask_filter, 7, 0>();
}
}  // namespace hal::micromod
