# Solenoid driver PCB (Lab 5, designed by Ian Gouldie)

KiCad 10 fabrication outputs (Gerbers, drills, job file), BOM and placement file
for the solenoid driver board that goes in the robot.

## Board
- 40 x 40 mm, 2 layer
- No mounting holes. The electronics mount has to hold it by the edges.
- Q1 TIP120 is TO-220 vertical and needs a heat sink, so leave about 25 to 30 mm of height above the board.

## Parts
| Ref | Part | Notes |
|---|---|---|
| Q1 | TIP120 | TO-220, through hole |
| R1 | 1k | 0603 SMD, base resistor |
| D1 | 1N4004 | DO-41, 1.1 mm holes. The kit's MUR460 has thicker leads and probably won't fit. |
| J1 | Terminal block, 2 pin, 5 mm | Signal from ESP32 GPIO 6 (labeled "Arduino Side" on the board) |
| J2 | Terminal block, 2 pin, 5 mm | 12 V solenoid power and ground |
| J3 | Terminal block, 2 pin, 5 mm | Solenoid |
