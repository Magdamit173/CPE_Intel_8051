![CPE Intel 8051 Header](Logo/Header.png)

# CPE Intel 8051 — Development Board

An 8051-family microcontroller development board built around the **AT89S52**, designed in KiCad. The project includes the full schematic, PCB layout, a 3D-printable enclosure, production/fabrication files, and example firmware.

**Revision:** 1.2 — THT (Through-Hole Technology) Version

---

## Preview

### Schematic

![Schematic](Plot/Schematic.svg)

### PCB Design

![PCB Design Overview](Plot/PCB_Design_Overview.png)

### 3D Model

![3D Model](Plot/3D_Model.png)

---

## Key Components

| Designator | Part | Description |
|---|---|---|
| U2 | AT89S52-24PU | 8051-core microcontroller (DIP-40) |
| U1 | LM7805 (TO-220) | 5V voltage regulator |
| Y1 | 11.0592 MHz Crystal | System clock |
| D2 | 1N4007 | Rectifier diode |
| D1, D3 | LED | Status/indicator LEDs |
| SW1 | Push Button | Reset / input switch |
| SW2 | SPDT Slide Switch | Power / mode switch |
| J5 | DC Barrel Jack | Power input |
| J1 | 9-pin Header | Port 1 |
| J8 | 8-pin Header | Port 0 |
| J10 | 8-pin Header | Port 2 |
| J11 | 8-pin Header | Port 3 |
| J3 | 5-pin Header | External Memory Interface |
| J4 | 4-pin Header | Power |

Full bill of materials: [`production/CPE_Intel_8051_THT_bom.csv`](production/CPE_Intel_8051_THT_bom.csv)

---

## Project Structure

```
CPE_Intel_8051/
├── CPE_Intel_8051.kicad_pro     # KiCad project file
├── CPE_Intel_8051.kicad_sch     # Schematic source
├── CPE_Intel_8051.kicad_pcb     # PCB layout source
│
├── Plot/                        # Rendered previews
│   ├── Schematic.svg            # Schematic (vector)
│   ├── Schematic.pdf            # Schematic (PDF)
│   ├── PCB_Design_Overview.png  # PCB render
│   └── 3D_Model.png             # 3D board render
│
├── Model/                       # 3D enclosure & mechanical files
│   ├── PCB_Design.step          # PCB 3D export (STEP)
│   ├── Arduino_Case.FCStd       # Enclosure source (FreeCAD)
│   ├── Arduino_Case.stl         # Enclosure (printable STL)
│   └── Arduino_Silhoutte.FCStd  # Case profile sketch
│
├── production/                  # Manufacturing/fabrication outputs
│   ├── CPE_Intel_8051_THT.zip           # Gerbers + drill files
│   ├── CPE_Intel_8051_THT_bom.csv       # Bill of materials
│   ├── CPE_Intel_8051_THT_positions.csv # Pick-and-place positions
│   ├── CPE_Intel_8051_THT_designators.csv
│   └── netlist.ipc
│
├── examples/                    # Example firmware
│   └── blink_led.c              # LED ripple/chase example (SDCC)
│
├── Pretty/                      # Custom KiCad footprint libraries
├── Logo/                        # Branding assets
└── QR/                          # QR code asset
```

---

## Software & Toolchain

To design, build, and program this board, you'll need:

| Tool | Purpose | Link |
|---|---|---|
| **KiCad** | View/edit schematic & PCB | [kicad.org](https://www.kicad.org/download/) |
| **SDCC** (Small Device C Compiler) | Compile C firmware for the AT89S52 | [sdcc.sourceforge.net](https://sdcc.sourceforge.net/) |
| **AVRDUDE** | Flash the compiled `.hex` to the chip | [github.com/avrdudes/avrdude](https://github.com/avrdudes/avrdude) |
| **Arduino IDE** (for "Arduino as ISP") | Turns a spare Arduino into a programmer if you don't have a dedicated one | [arduino.cc](https://www.arduino.cc/en/software) |
| **FreeCAD** | Edit the 3D-printed enclosure | [freecad.org](https://www.freecad.org/) |

### Why AVRDUDE for an 8051 chip?

The **AT89S52** (the "S" = supports **In-System Programming**) uses the same SPI-based ISP protocol as AVR chips, so AVRDUDE can program it too — you just point it at the `at89s52` part definition and use a compatible programmer (a dedicated STK500-style programmer, USBasp, or an **Arduino running the "Arduino as ISP" sketch**).

### Programming with an Arduino as ISP

1. Flash the **ArduinoISP** example sketch (built into Arduino IDE: `File → Examples → 11.ArduinoISP`) onto a spare Arduino.
2. Wire the Arduino's SPI pins (MOSI/MISO/SCK/RESET) to the AT89S52 on the board.
3. Flash your compiled `.hex` file with AVRDUDE, using the Arduino as the programmer (see example command below).

---

## Getting Started

1. Open `CPE_Intel_8051.kicad_pro` in KiCad to view or edit the schematic and PCB.
2. Use the files in `production/` to order the PCB and assemble the board (Gerbers, BOM, and pick-and-place positions included).
3. 3D print the enclosure using `Model/Arduino_Case.stl`.
4. Compile and flash the example firmware in `examples/` (see below).

---

## Example Firmware — LED Ripple

An example C program that "ripples" (chases) a set of LEDs across Port 1, meant to be a first "hello world" test for the board. Wire LEDs (with resistors) to `P1.0`–`P1.7` via the **PORT 1** header (`J1`).

Source: [`examples/blink_led.c`](examples/blink_led.c)

```c
#include <8051.h>

/* Crude software delay - tune for your clock speed */
void delay(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 120; j++)
            ;
}

void main(void)
{
    unsigned char pattern = 0x01;   /* single LED lit, starts at P1.0 */

    P1 = 0x00;                      /* all LEDs off initially */

    while (1)
    {
        P1 = pattern;                /* light current LED */
        delay(100);                  /* ~100ms hold */

        pattern <<= 1;                /* shift to next LED */
        if (pattern == 0x00)          /* wrapped past P1.7 */
            pattern = 0x01;           /* restart at P1.0 */
    }
}
```

**Build & flash:**

```bash
# Compile with SDCC
sdcc -mmcs51 --model-small examples/blink_led.c -o examples/

# Convert to Intel HEX
packihx examples/blink_led.ihx > examples/blink_led.hex

# Flash using an Arduino as ISP (adjust COM port/baud for your setup)
avrdude -c stk500v1 -p at89s52 -P COM3 -b 19200 -U flash:w:examples/blink_led.hex:i
```

---

## Pinout & Port Mapping

Pin mappings below are pulled directly from the PCB netlist (`.kicad_pcb`), so they reflect the actual board — not just the datasheet.

### PORT 0 — `J8` (8-pin header)

| Pin | Net | AT89S52 Function |
|---|---|---|
| 1 | P0.0 | AD0 (low-order address/data bus, external memory mode) |
| 2 | P0.1 | AD1 |
| 3 | P0.2 | AD2 |
| 4 | P0.3 | AD3 |
| 5 | P0.4 | AD4 |
| 6 | P0.5 | AD5 |
| 7 | P0.6 | AD6 |
| 8 | P0.7 | AD7 |

> Port 0 is open-drain and needs external pull-ups if used as a general-purpose I/O port (not required when only used as the address/data bus for external memory).

### PORT 1 — `J1` (9-pin header)

| Pin | Net | AT89S52 Function |
|---|---|---|
| 1 | P1.0 | T2 (Timer/Counter 2 external input) |
| 2 | P1.1 | T2EX (Timer/Counter 2 capture/reload trigger) |
| 3 | LED 3 | Onboard indicator LED (not a raw P1 pin — shares this position on the header) |
| 4 | P1.3 | GPIO |
| 5 | P1.4 | GPIO |
| 6 | P1.5 | MOSI (SPI / ISP programming) |
| 7 | P1.6 | MISO (SPI / ISP programming) |
| 8 | P1.7 | SCK (SPI / ISP programming) |
| 9 | RESET | Tied to the reset line, not a P1 pin |

> Note: P1.5–P1.7 double as the SPI/ISP programming pins (MOSI/MISO/SCK). Avoid driving these externally while flashing the chip.

### PORT 2 — `J10` (8-pin header)

| Pin | Net | AT89S52 Function |
|---|---|---|
| 1 | P2.0 | A8 (high-order address bus, external memory mode) |
| 2 | P2.1 | A9 |
| 3 | P2.2 | A10 |
| 4 | P2.3 | A11 |
| 5 | P2.4 | A12 |
| 6 | P2.5 | A13 |
| 7 | P2.6 | A14 |
| 8 | P2.7 | A15 |

### PORT 3 — `J11` (8-pin header)

| Pin | Net | AT89S52 Function |
|---|---|---|
| 1 | P3.0 | RXD (UART receive) |
| 2 | P3.1 | TXD (UART transmit) |
| 3 | P3.2 | INT0 (external interrupt 0) |
| 4 | P3.3 | INT1 (external interrupt 1) |
| 5 | P3.4 | T0 (Timer/Counter 0 external input) |
| 6 | P3.5 | T1 (Timer/Counter 1 external input) |
| 7 | P3.6 | WR (external data memory write strobe) |
| 8 | P3.7 | RD (external data memory read strobe) |

### External Memory Interface — `J3` (5-pin header)

| Pin | Net | Function |
|---|---|---|
| 1 | GND | Ground |
| 2 | EA | External Access enable (pull low to force program fetch from external memory) |
| 3 | +5V | Regulated 5V |
| 4 | ALE | Address Latch Enable (latches low byte of address during external memory access) |
| 5 | PSEN | Program Store Enable (external program memory read strobe) |

### Power — `J4` (4-pin header) / `J5` (Barrel Jack)

| Connector | Pin | Net | Function |
|---|---|---|---|
| J4 | 1 | VCC | Unregulated input (pre-LM7805) |
| J4 | 2 | GND | Ground |
| J4 | 3 | GND | Ground |
| J4 | 4 | +5V | Regulated 5V output (post-LM7805) |
| J5 | 1 | (rectified via D2) | Raw DC input from barrel jack |
| J5 | 2 | GND | Ground |
| J5 | 3 | GND | Ground |

---

## Documentation

Have a question about a specific net or connector not covered above? Open the `.kicad_sch` / `.kicad_pcb` in KiCad — every net name here was pulled directly from that source, so it's the ground truth.
