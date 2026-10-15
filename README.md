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

## Debug (VS Code + ST-Link)

Use the STMicroelectronics STM32CubeIDE for Visual Studio Code extensions
(`stlinkgdbtarget`). The local `.vscode/launch.json` uses the installed STM32Cube
bundles: GNU tools `14.3.1+st.2`, ST-Link GDB server `7.14.0+st.2`, and
STM32CubeProgrammer `2.23.0`. Update the tool paths in `launch.json` and
`tasks.json` if your installed versions differ. `.vscode/` is ignored by Git,
so these local settings are not included in a fresh clone.

Keep `.settings/ide.store.json` in Git: the ST debug extension reads this file
to identify the STM32F411CEU6 and its Cortex-M4 core. If it reports an `ENOENT`
error for this file, restore it and run **Developer: Reload Window** in VS Code.

1. Power the board and connect ST-Link GND, SWDIO (PA13), and SWCLK (PA14).
   If your probe has VTref, connect it to the target's 3.3 V supply reference.
2. Open **Run and Debug** (`Ctrl+Shift+D`) and select
   **Debug STM32F411 (ST-Link)**.
3. Press `F5`. The `Build` task configures and builds the Debug preset, then the
   debugger programs `build/Debug/testflight.elf` and stops at `main`.
4. Set breakpoints with `F9`, step over with `F10`, step into with `F11`, and
   continue with `F5`. Inspect variables in **Variables** or **Watch**.

The configuration uses SWD at 1 MHz and a software system reset. If connecting
fails because the running firmware prevents debug access, connect ST-Link NRST
to the board's NRST and change `serverReset` to `"Connect under reset"`.
The Debug preset already uses `-O0 -g3` for source-level debugging.

Reference: [ST debug documentation](https://dev.st.com/stm32cube-docs/stm32cubeide-vscode/latest/en/docs/markup/development/debug.html).

## Serial (USB CDC)

Connect microcontroller USB-C → `/dev/ttyACM0` or `/dev/ttyACM1` (when connected with debugger)

```bash
cdc_printf("value: %d\r\n", x);
```
