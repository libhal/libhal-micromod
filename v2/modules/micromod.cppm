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
 * that. Drivers live for the rest of the program. The exceptions are the serial
 * ports, which need a receive buffer. `connect_stdio()` or `setup_console()`
 * constructs `console()`, `setup_uart1()` constructs `uart1()`, and
 * `setup_uart2()` constructs `uart2()`.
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
 * start of `main()`, before any other function here. To use `std::printf()`
 * and the rest of stdio, call `connect_stdio()` next.
 */
export void initialize_platform();

/**
 * @brief Set up the console and connect `stdin`, `stdout` and `stderr` to it
 *
 * After this call, `std::printf()`, `std::getchar()` and the rest of stdio use
 * the console, and `console()` returns it. Until this call, writes print
 * nothing and reads fail. See `hal::cortex_m::connect_stdio()` for how the
 * streams behave.
 *
 * ```cpp
 * hal::micromod::initialize_platform();
 * static std::array<hal::byte, 128> receive_buffer{};
 * hal::micromod::connect_stdio(receive_buffer);
 * std::printf("Hello, World!\n");
 * ```
 *
 * This calls `setup_console()`, so call one or the other, not both.
 *
 * @param p_receive_buffer - where received bytes go until `stdin` reads them.
 * It has to be a static array, since the console uses it for the rest of the
 * program. When more bytes than it holds are waiting, the oldest are lost. A
 * program that never reads can pass a 1 byte buffer.
 * @throws hal::device_or_resource_busy - if the console is already set up, or
 * its pins or peripheral are in use
 */
export void connect_stdio(hal::static_span<hal::byte> p_receive_buffer);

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
 * @brief Set up the console without connecting stdio to it
 *
 * For programs that use the port directly. Programs that use `std::printf()`
 * call `connect_stdio()` instead.
 *
 * ```cpp
 * static std::array<hal::byte, 128> receive_buffer{};
 * hal::micromod::setup_console(receive_buffer);
 * auto console = hal::micromod::console();
 * ```
 *
 * @param p_receive_buffer - where received bytes go. It has to be a static
 * array, since the console uses it for the rest of the program. A program that
 * never reads can pass a 1 byte buffer.
 * @throws hal::device_or_resource_busy - if the console is already set up, or
 * its pins or peripheral are in use
 */
export void setup_console(hal::static_span<hal::byte> p_receive_buffer);

/**
 * @brief The serial port that reaches a computer over the USB connector
 *
 * Call `connect_stdio()` or `setup_console()` first. After `connect_stdio()`,
 * use this for what stdio can't do, such as changing the baud rate with
 * `configure()`, or passing the port to a driver that takes a `hal::serial`.
 *
 * @return hal::static_ref<hal::serial> - the console, at 115,200 baud until
 * `configure()` changes it
 * @throws hal::operation_not_permitted - if the console isn't set up yet
 */
export [[nodiscard]] hal::static_ref<hal::serial> console();

/**
 * @brief Set up the serial port on the connector's TX1 and RX1 pins
 *
 * ```cpp
 * static std::array<hal::byte, 128> receive_buffer{};
 * hal::micromod::setup_uart1(receive_buffer);
 * auto uart = hal::micromod::uart1();
 * ```
 *
 * @param p_receive_buffer - where received bytes go. It has to be a static
 * array, since the port uses it for the rest of the program. A program that
 * never reads can pass a 1 byte buffer.
 * @throws hal::device_or_resource_busy - if the port is already set up, or its
 * pins or peripheral are in use
 */
export void setup_uart1(hal::static_span<hal::byte> p_receive_buffer);

/**
 * @brief The serial port on the connector's TX1 and RX1 pins
 *
 * Call `setup_uart1()` first.
 *
 * @return hal::static_ref<hal::serial> - the port, at 115,200 baud until
 * `configure()` changes it
 * @throws hal::operation_not_permitted - if the port isn't set up yet
 */
export [[nodiscard]] hal::static_ref<hal::serial> uart1();

/**
 * @brief Set up the serial port on the connector's TX2 and RX2 pins
 *
 * @param p_receive_buffer - where received bytes go. It has to be a static
 * array, since the port uses it for the rest of the program. A program that
 * never reads can pass a 1 byte buffer.
 * @throws hal::device_or_resource_busy - if the port is already set up, or its
 * pins or peripheral are in use
 */
export void setup_uart2(hal::static_span<hal::byte> p_receive_buffer);

/**
 * @brief The serial port on the connector's TX2 and RX2 pins
 *
 * Call `setup_uart2()` first.
 *
 * @return hal::static_ref<hal::serial> - the port, at 115,200 baud until
 * `configure()` changes it
 * @throws hal::operation_not_permitted - if the port isn't set up yet
 */
export [[nodiscard]] hal::static_ref<hal::serial> uart2();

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
 * auto channel = pwm->channels()[0];
 * channel.duty_cycle(hal::scale{ 25, 100 });  // 25%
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
 * Give it to a `hal::spi_bus_manager`, and construct a `hal::spi_bus_channel`
 * for each device from its chip select pin:
 *
 * ```cpp
 * static hal::no_op_lock single_context;
 * static hal::spi_bus_manager bus(hal::micromod::spi(), single_context);
 * static hal::spi_bus_channel device(
 *   bus, hal::micromod::spi_chip_select(), { .clock_rate = 1 * MHz });
 * device.transfer({ command }, { response });
 * ```
 *
 * `hal::spi_bus_channel` throws `hal::operation_not_supported` for a clock rate
 * the board's bus can't slow down to.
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
 * @brief Sets up the connector's CAN bus: baud rate, filter mode and bus-off
 *
 * The bus starts at 100 kbit/s and receives nothing until a filter allows it:
 *
 * ```cpp
 * hal::micromod::can_bus_manager()->baud_rate(1'000'000);
 * hal::micromod::can_identifier_filter<0>()->allow(0x111);
 *
 * static std::array<hal::can_message, 32> receive_buffer{};
 * auto can = hal::micromod::can_transceiver(receive_buffer);
 * can->send({ .id = 0x111, .length = 1, .payload = { 0xAA } });
 * ```
 *
 * @return hal::static_ref<hal::can_bus_manager> - the bus manager
 */
export [[nodiscard]] hal::static_ref<hal::can_bus_manager> can_bus_manager();

/**
 * @brief Sends and receives messages on the connector's CAN bus
 *
 * Messages that arrive before the first call aren't stored.
 *
 * @param p_receive_buffer - where received messages go. Only the first call's
 * buffer is used, so later calls can pass `{}`.
 * @return hal::static_ref<hal::can_transceiver> - the transceiver
 * @throws hal::argument_out_of_domain - if the first call's buffer is empty
 * @pre The first call's buffer has static storage duration.
 */
export [[nodiscard]] hal::static_ref<hal::can_transceiver> can_transceiver(
  std::span<hal::can_message> p_receive_buffer);

/**
 * @brief Calls a function for each CAN message received
 *
 * @return hal::static_ref<hal::can_interrupt> - the interrupt
 */
export [[nodiscard]] hal::static_ref<hal::can_interrupt> can_interrupt();

// Message filters. A message is received if any filter allows it. Filters are
// numbered from 0, and a board defines only the ones its hardware has room for
// all at once, so using one it doesn't have fails at link time.

/**
 * @brief Accepts one standard (11-bit) ID
 *
 * @tparam Index - which filter, from 0
 * @return hal::static_ref<hal::can_id_filter> - the filter, which accepts
 * nothing until `allow()` is called
 */
export template<hal::usize Index>
[[nodiscard]] hal::static_ref<hal::can_id_filter> can_identifier_filter();

/**
 * @brief Accepts the standard (11-bit) IDs that match a mask
 *
 * @tparam Index - which filter, from 0
 * @return hal::static_ref<hal::can_mask_filter> - the filter, which accepts
 * nothing until `allow()` is called
 */
export template<hal::usize Index>
[[nodiscard]] hal::static_ref<hal::can_mask_filter> can_mask_filter();

/**
 * @brief Accepts one extended (29-bit) ID
 *
 * @tparam Index - which filter, from 0
 * @return hal::static_ref<hal::can_id_ext_filter> - the filter, which accepts
 * nothing until `allow()` is called
 */
export template<hal::usize Index>
[[nodiscard]] hal::static_ref<hal::can_id_ext_filter>
can_extended_identifier_filter();

/**
 * @brief Accepts the extended (29-bit) IDs that match a mask
 *
 * @tparam Index - which filter, from 0
 * @return hal::static_ref<hal::can_mask_ext_filter> - the filter, which accepts
 * nothing until `allow()` is called
 */
export template<hal::usize Index>
[[nodiscard]] hal::static_ref<hal::can_mask_ext_filter>
can_extended_mask_filter();
}  // namespace hal::micromod
