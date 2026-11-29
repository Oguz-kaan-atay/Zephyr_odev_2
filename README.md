# odev

STM32N6570-DK kartı için Zephyr RTOS (v4.5.0) uygulaması: iki LED thread'i ve thread bilgilerini UART konsoluna basan bir izleyici.

## Gereksinimler

- Python 3.12+
- CMake, Ninja
- [Zephyr SDK 1.0.1](https://github.com/zephyrproject-rtos/sdk-ng/releases) (`arm-zephyr-eabi` toolchain)
- STM32CubeProgrammer 2.18+ (flash ve imzalama için)

## Kurulum

```powershell
mkdir zephyr-ws
cd zephyr-ws
python -m venv .venv
.venv\Scripts\Activate.ps1
pip install west

west init -m <bu-reponun-url'si> .
west update
west packages pip --install
west zephyr-export
```

Sonuçta oluşan klasör yapısı:

```
zephyr-ws/
├── .venv/
├── odev/       <- bu repo
├── zephyr/
└── modules/
```

## Derleme ve yükleme

`odev/` klasöründe:

```powershell
cmake --preset stm32n6570_dk
cmake --build --preset stm32n6570_dk
west flash
```

Flash için kartın boot switch'leri: **BOOT0 = L, BOOT1 = H**. Yüklemeden sonra çalıştırmak için ikisini de **L** yapıp kartın enerjisini kesip yeniden ver.
