# libhal-micromod

[![✅ Checks](https://github.com/libhal/libhal-micromod/actions/workflows/ci.yml/badge.svg)](https://github.com/libhal/libhal-micromod/actions/workflows/ci.yml)
[![GitHub stars](https://img.shields.io/github/stars/libhal/libhal-micromod.svg)](https://github.com/libhal/libhal-micromod/stargazers)
[![GitHub forks](https://img.shields.io/github/forks/libhal/libhal-micromod.svg)](https://github.com/libhal/libhal-micromod/network)
[![GitHub issues](https://img.shields.io/github/issues/libhal/libhal-micromod.svg)](https://github.com/libhal/libhal-micromod/issues)

The drivers of a SparkFun MicroMod processor board, for libhal 5. Every
MicroMod processor board has the same connector, so an application written
against this library runs on any board it supports.

```cpp
import std;

import hal;
import hal.util;
import hal.micromod;

int main()
{
  using namespace std::chrono_literals;

  hal::micromod::initialize_platform();

  static std::array<hal::byte, 128> receive_buffer{};
  auto console = hal::micromod::console(receive_buffer);
  auto led = hal::micromod::led();

  while (true) {
    led->level(not led->level());
    hal::write(*console, "Hello, World!\n");
    hal::sleep_for(500ms);
  }
}
```

[`v2/modules/micromod.cppm`](v2/modules/micromod.cppm) lists every function.

## Versions

This repository holds one directory per major version. Each is built and
released on its own. This page is about `v2/`.

| Directory | Package version | Requires | Boards |
| --------- | --------------- | -------- | ------ |
| `v2/` | `2.0.0-alpha.N` | libhal 5 | `mod-stm32f1-v4`, `mod-stm32f1-v5`, `mod-stm32f1-p7` |
| [`v1/`](v1/README.md) | `1.x.y` | libhal 4 | `mod-lpc40-v5`, `mod-stm32f1-v4`, `mod-stm32f1-v5` |

## Boards

The `micromod_board` Conan option picks the board.

| Board | Processor | Speed | SPI |
| ----- | --------- | ----- | --- |
| `mod-stm32f1-v4` | STM32F103C8 | 64 MHz | In software |
| `mod-stm32f1-v5` | STM32F103C8 | 72 MHz | In software |
| `mod-stm32f1-p7` | STM32F103C8 | 72 MHz | In hardware |

The V4 and V5 boards connect the processor's two SPI data pins the wrong way
round, so their SPI bus is driven in software and tops out near 180 kHz.

`mod-lpc40-v5` can be added once libhal-arm-mcu 2 supports the LPC40 series.
Until then, use `v1/` for it.

On the STM32F1 boards:

- G8 and the status LED are the same pin.
- G1 and G7 can't both be interrupts, since they share an interrupt line. The
  same goes for G5 and G8.
- The CAN filters share 13 banks. A bank holds 4 ID filters, 2 mask filters,
  2 extended ID filters or 1 extended mask filter.

## Building the demos

Install the profiles with
`conan config install https://github.com/libhal/conan-config2.git` and
`conan hal setup`, then run this from the root of the repository:

```bash
conan create v2 -pr:a hal/tc/llvm-23 -pr:h hal/bsp/mod-stm32f1-v5 --version=latest --build=missing
conan build v2/demos -pr:a hal/tc/llvm-23 -pr:h hal/bsp/mod-stm32f1-v5 --build=missing
```

For another STM32F1 board, add `-o:h "*:micromod_board=mod-stm32f1-p7"` to both
commands.

To flash a demo over USB, replace the serial port with yours:

```bash
stm32loader -p /dev/tty.usbserial-1102 -e -w -v v2/demos/build/mod-stm32f1-v5-clang-23/Release/blinker.bin
```

## Adding it to your project

Require it in your `conanfile.py`:

```python
    def requirements(self):
        self.requires("libhal-micromod/[>=2.0.0-alpha.1 <3, include_prerelease]")
```

## Contributing

See [`CONTRIBUTING.md`](CONTRIBUTING.md).

## License

Apache 2.0, see [`LICENSE`](LICENSE).
