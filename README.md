# testflight

Drone firmware based on STM32F411

## setup

```bash
sudo apt install cmake ninja-build gcc-arm-none-eabi stlink-tools
```

## build & flash

```bash
./scripts/dev/flash.sh
```

## Serial (USB CDC)

Connect microcontroller USB-C → `/dev/ttyACM0` or `/dev/ttyACM1` (when connected with debugger)

```bash
cdc_printf("value: %d\r\n", x);
```
