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

export module hal.micromod;

import std;

import hal;

/**
 * @brief The drivers of a SparkFun MicroMod processor board
 *
 * Every MicroMod processor board has the same connector, so an application
 * written against these functions runs on any of them. The `micromod_board`
 * Conan option picks the board.
 *
 * Call `initialize_platform()` first, and once. Each of the other functions
 * constructs its driver on its first call and returns the same driver after
 * that. Drivers live for the rest of the program.
 *
 * Most functions fail the same way: the first call throws
 * `hal::device_or_resource_busy` if a pin or peripheral it needs is already in
 * use, such as `output_g0()` after `input_g0()`. A board that doesn't have
 * something doesn't define its function, so using it fails at link time.
 *
 * The drivers don't lock what they share. Use the functions, and each group of
 * drivers that share a peripheral (`a0()` and `a1()`, or the `can_*()`
 * drivers), from one context at a time.
 *
 * Usage:
 *
 * ```cpp
 * hal::micromod::initialize_platform();
 * auto led = hal::micromod::led();
 * while (true) {
 *   led->level(not led->level());
 *   hal::sleep_for(500ms);
 * }
 * ```
 */
namespace hal::micromod {
// =============================================================================
// Core
// =============================================================================

/**
 * @brief Set up the clocks, the interrupts and `hal::sleep_for()`
 *
 * Runs the processor at the board's highest clock speed. Call it once, at the
 * start of `main()`, before any other function here.
 */
export void initialize_platform();

/// Restart the program by resetting the processor
export [[noreturn]] void reset();

/**
 * @brief Clock that counts from when it is first used
 *
 * @return hal::static_ref<hal::steady_clock> - the clock
 */
export [[nodiscard]] hal::static_ref<hal::steady_clock> uptime_clock();

/**
 * @brief The board's status LED. A high level turns it on.
 *
 * @return hal::static_ref<hal::output_pin> - the LED
 */
export [[nodiscard]] hal::static_ref<hal::output_pin> led();

// =============================================================================
// Serial
// =============================================================================

/**
 * @brief The serial port that reaches a computer over the USB connector
 *
 * ```cpp
 * static std::array<hal::byte, 128> receive_buffer{};
 * auto console = hal::micromod::console(receive_buffer);
 * hal::write(*console, "Hello, World!\n");
 * ```
 *
 * @param p_receive_buffer - where received bytes go. Only the first call's
 * buffer is used, so later calls can pass `{}`.
 * @return hal::static_ref<hal::serial> - the console, at 115,200 baud until
 * `configure()` changes it
 * @pre The first call's buffer has static storage duration and isn't empty.
 */
export [[nodiscard]] hal::static_ref<hal::serial> console(
  std::span<hal::byte> p_receive_buffer);

/**
 * @brief The serial port on the connector's TX1 and RX1 pins
 *
 * @param p_receive_buffer - where received bytes go. Only the first call's
 * buffer is used, so later calls can pass `{}`.
 * @return hal::static_ref<hal::serial> - the port, at 115,200 baud until
 * `configure()` changes it
 * @pre The first call's buffer has static storage duration and isn't empty.
 */
export [[nodiscard]] hal::static_ref<hal::serial> uart1(
  std::span<hal::byte> p_receive_buffer);

/**
 * @brief The serial port on the connector's TX2 and RX2 pins
 *
 * @param p_receive_buffer - where received bytes go. Only the first call's
 * buffer is used, so later calls can pass `{}`.
 * @return hal::static_ref<hal::serial> - the port, at 115,200 baud until
 * `configure()` changes it
 * @pre The first call's buffer has static storage duration and isn't empty.
 */
export [[nodiscard]] hal::static_ref<hal::serial> uart2(
  std::span<hal::byte> p_receive_buffer);

// =============================================================================
// Analog and PWM
// =============================================================================

/**
 * @brief The connector's A0 analog input
 *
 * @return hal::static_ref<hal::adc16> - the input
 */
export [[nodiscard]] hal::static_ref<hal::adc16> a0();

/**
 * @brief The connector's A1 analog input
 *
 * @return hal::static_ref<hal::adc16> - the input
 */
export [[nodiscard]] hal::static_ref<hal::adc16> a1();

/**
 * @brief The connector's PWM0 pin
 *
 * ```cpp
 * auto pwm = hal::micromod::pwm0();
 * pwm->frequency(1 * mp_units::si::unit_symbols::kHz);
 * pwm->channels()[0].duty_cycle(hal::scale{ 25, 100 });  // 25%
 * ```
 *
 * @return hal::static_ref<hal::pwm16> - a PWM with one channel
 */
export [[nodiscard]] hal::static_ref<hal::pwm16> pwm0();

/**
 * @brief The connector's PWM1 pin
 *
 * Its frequency is independent of `pwm0()`'s.
 *
 * @return hal::static_ref<hal::pwm16> - a PWM with one channel
 */
export [[nodiscard]] hal::static_ref<hal::pwm16> pwm1();

// =============================================================================
// I2C
// =============================================================================

/**
 * @brief The connector's main I2C bus, which Qwiic connectors use
 *
 * @param p_settings - the bus's clock rate and time limit. Only the first
 * call's settings are used.
 * @return hal::static_ref<hal::i2c> - the bus
 */
export [[nodiscard]] hal::static_ref<hal::i2c> i2c(
  hal::i2c_settings const& p_settings = {});

/**
 * @brief The connector's I2C interrupt pin, pulled up
 *
 * @return hal::static_ref<hal::edge_triggered_interrupt> - the pin, which
 * triggers on both edges until `configure()` changes it
 */
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
i2c_interrupt_pin();

// =============================================================================
// SPI
// =============================================================================

/**
 * @brief The connector's main SPI bus
 *
 * Give it to a `hal::spi_bus_manager`, which makes a `hal::spi_channel` for
 * each device from its chip select pin:
 *
 * ```cpp
 * static hal::no_op_lock single_context;
 * static hal::spi_bus_manager bus(*hal::micromod::spi(), single_context);
 * static auto device = bus.acquire_channel(*hal::micromod::spi_chip_select(),
 *                                          { .clock_rate = 1 * MHz });
 * device.transfer({ command }, { response });
 * ```
 *
 * Set the clock rate. The default of 100 kHz is slower than the bus of some
 * boards can go, and `acquire_channel()` throws
 * `hal::operation_not_supported` for a rate the bus can't slow down to.
 *
 * @return hal::static_ref<hal::raw_spi_bus> - the bus
 */
export [[nodiscard]] hal::static_ref<hal::raw_spi_bus> spi();

/**
 * @brief The main SPI bus's chip select pin
 *
 * @return hal::static_ref<hal::output_pin> - the pin
 */
export [[nodiscard]] hal::static_ref<hal::output_pin> spi_chip_select();

// =============================================================================
// General purpose pins
//
// Each pin can be an output, an input or an interrupt, but only one of them in
// a program. Inputs float and interrupts are pulled up and trigger on both
// edges, until configure() changes them.
// =============================================================================

/// The connector's G0 pin as an output, which starts low
export [[nodiscard]] hal::static_ref<hal::output_pin> output_g0();
/// The connector's G1 pin as an output, which starts low
export [[nodiscard]] hal::static_ref<hal::output_pin> output_g1();
/// The connector's G2 pin as an output, which starts low
export [[nodiscard]] hal::static_ref<hal::output_pin> output_g2();
/// The connector's G3 pin as an output, which starts low
export [[nodiscard]] hal::static_ref<hal::output_pin> output_g3();
/// The connector's G4 pin as an output, which starts low
export [[nodiscard]] hal::static_ref<hal::output_pin> output_g4();
/// The connector's G5 pin as an output, which starts low
export [[nodiscard]] hal::static_ref<hal::output_pin> output_g5();
/// The connector's G6 pin as an output, which starts low
export [[nodiscard]] hal::static_ref<hal::output_pin> output_g6();
/// The connector's G7 pin as an output, which starts low
export [[nodiscard]] hal::static_ref<hal::output_pin> output_g7();
/// The connector's G8 pin as an output, which starts low
export [[nodiscard]] hal::static_ref<hal::output_pin> output_g8();

/// The connector's G0 pin as an input
export [[nodiscard]] hal::static_ref<hal::input_pin> input_g0();
/// The connector's G1 pin as an input
export [[nodiscard]] hal::static_ref<hal::input_pin> input_g1();
/// The connector's G2 pin as an input
export [[nodiscard]] hal::static_ref<hal::input_pin> input_g2();
/// The connector's G3 pin as an input
export [[nodiscard]] hal::static_ref<hal::input_pin> input_g3();
/// The connector's G4 pin as an input
export [[nodiscard]] hal::static_ref<hal::input_pin> input_g4();
/// The connector's G5 pin as an input
export [[nodiscard]] hal::static_ref<hal::input_pin> input_g5();
/// The connector's G6 pin as an input
export [[nodiscard]] hal::static_ref<hal::input_pin> input_g6();
/// The connector's G7 pin as an input
export [[nodiscard]] hal::static_ref<hal::input_pin> input_g7();
/// The connector's G8 pin as an input
export [[nodiscard]] hal::static_ref<hal::input_pin> input_g8();

/// The connector's G0 pin as an interrupt, pulled up
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
interrupt_g0();
/// The connector's G1 pin as an interrupt, pulled up
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
interrupt_g1();
/// The connector's G2 pin as an interrupt, pulled up
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
interrupt_g2();
/// The connector's G3 pin as an interrupt, pulled up
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
interrupt_g3();
/// The connector's G4 pin as an interrupt, pulled up
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
interrupt_g4();
/// The connector's G5 pin as an interrupt, pulled up
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
interrupt_g5();
/// The connector's G6 pin as an interrupt, pulled up
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
interrupt_g6();
/// The connector's G7 pin as an interrupt, pulled up
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
interrupt_g7();
/// The connector's G8 pin as an interrupt, pulled up
export [[nodiscard]] hal::static_ref<hal::edge_triggered_interrupt>
interrupt_g8();

// =============================================================================
// CAN
// =============================================================================

/**
 * @brief The connector's CAN bus, to send and receive messages
 *
 * Call it before the other `can_*()` functions, which need its receive
 * buffer. It starts at 100 kbit/s and receives every message.
 *
 * ```cpp
 * static std::array<hal::can_message, 32> receive_buffer{};
 * auto can = hal::micromod::can_transceiver(receive_buffer);
 * hal::micromod::can_bus_manager()->baud_rate(1'000'000);
 * can->send({ .id = 0x111, .length = 1, .payload = { 0xAA } });
 * ```
 *
 * @param p_receive_buffer - where received messages go. Only the first call's
 * buffer is used, so later calls can pass `{}`.
 * @return hal::static_ref<hal::can_transceiver> - the bus
 * @throws hal::argument_out_of_domain - if the first call's buffer is empty
 * @pre The first call's buffer has static storage duration.
 */
export [[nodiscard]] hal::static_ref<hal::can_transceiver> can_transceiver(
  std::span<hal::can_message> p_receive_buffer);

/**
 * @brief Sets the CAN bus's baud rate and which messages it accepts
 *
 * @return hal::static_ref<hal::can_bus_manager> - the bus manager
 * @throws hal::argument_out_of_domain - if `can_transceiver()` hasn't been
 * called yet
 */
export [[nodiscard]] hal::static_ref<hal::can_bus_manager> can_bus_manager();

/**
 * @brief Calls a function for each CAN message received
 *
 * @return hal::static_ref<hal::can_interrupt> - the interrupt
 * @throws hal::argument_out_of_domain - if `can_transceiver()` hasn't been
 * called yet
 */
export [[nodiscard]] hal::static_ref<hal::can_interrupt> can_interrupt();

// Message filters. They only take effect once the bus manager's filter_mode()
// is hal::can_message_acceptance::filtered. Each throws
// hal::argument_out_of_domain if can_transceiver() hasn't been called yet, and
// hal::device_or_resource_busy if the hardware has no room for another filter.
// An STM32F1 has room for 13 banks, and a bank holds 4 ID filters, 2 mask
// filters, 2 extended ID filters or 1 extended mask filter.

/// Accepts one standard (11-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_filter>
can_identifier_filter0();
/// Accepts one standard (11-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_filter>
can_identifier_filter1();
/// Accepts one standard (11-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_filter>
can_identifier_filter2();
/// Accepts one standard (11-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_filter>
can_identifier_filter3();
/// Accepts one standard (11-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_filter>
can_identifier_filter4();
/// Accepts one standard (11-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_filter>
can_identifier_filter5();
/// Accepts one standard (11-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_filter>
can_identifier_filter6();
/// Accepts one standard (11-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_filter>
can_identifier_filter7();

/// Accepts the standard IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_filter> can_mask_filter0();
/// Accepts the standard IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_filter> can_mask_filter1();
/// Accepts the standard IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_filter> can_mask_filter2();
/// Accepts the standard IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_filter> can_mask_filter3();
/// Accepts the standard IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_filter> can_mask_filter4();
/// Accepts the standard IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_filter> can_mask_filter5();
/// Accepts the standard IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_filter> can_mask_filter6();
/// Accepts the standard IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_filter> can_mask_filter7();

/// Accepts one extended (29-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_ext_filter>
can_extended_identifier_filter0();
/// Accepts one extended (29-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_ext_filter>
can_extended_identifier_filter1();
/// Accepts one extended (29-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_ext_filter>
can_extended_identifier_filter2();
/// Accepts one extended (29-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_ext_filter>
can_extended_identifier_filter3();
/// Accepts one extended (29-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_ext_filter>
can_extended_identifier_filter4();
/// Accepts one extended (29-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_ext_filter>
can_extended_identifier_filter5();
/// Accepts one extended (29-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_ext_filter>
can_extended_identifier_filter6();
/// Accepts one extended (29-bit) ID
export [[nodiscard]] hal::static_ref<hal::can_id_ext_filter>
can_extended_identifier_filter7();

/// Accepts the extended IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_ext_filter>
can_extended_mask_filter0();
/// Accepts the extended IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_ext_filter>
can_extended_mask_filter1();
/// Accepts the extended IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_ext_filter>
can_extended_mask_filter2();
/// Accepts the extended IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_ext_filter>
can_extended_mask_filter3();
/// Accepts the extended IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_ext_filter>
can_extended_mask_filter4();
/// Accepts the extended IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_ext_filter>
can_extended_mask_filter5();
/// Accepts the extended IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_ext_filter>
can_extended_mask_filter6();
/// Accepts the extended IDs that match a mask
export [[nodiscard]] hal::static_ref<hal::can_mask_ext_filter>
can_extended_mask_filter7();
}  // namespace hal::micromod
