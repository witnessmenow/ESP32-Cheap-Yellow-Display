# Desk stand for the LCDWIKI E32R40T

Portrait, tilted 12°, USB-C at the bottom. The cable leaves through an open slot at the back, so there is
nothing to thread.

| Front | Back | Exploded |
|---|---|---|
| ![Front](stand-front.jpg) | ![Back](stand-back.jpg) | ![Exploded view](stand-exploded.jpg) |

> Clearances were checked by computer against the manufacturer's 3D model of the board. It has **not been
> printed yet**: print the tray and bezel first and check the fit.

| File | Part | Size (mm) | Infill |
|---|---|---|---|
| `soporte-trasera.stl` | Back tray | 66.5 × 116.7 × 11.3 | 15 % |
| `soporte-marco.stl` | Front bezel | 66.5 × 116.7 × 6 | 15 % |
| `soporte-peana.stl` | Base | 74 × 119 × 71.5 | 25 % |

`e32r40t_soporte.scad` is the parametric source: `openscad -D 'pieza="peana"' -o soporte-peana.stl e32r40t_soporte.scad`

## Printing
PLA or PETG, 0.2 mm layers, 3 perimeters, no supports. The files are already oriented.

## Assembly
1. Place the board in the tray, with the USB-C in its notch.
2. Add the bezel and fasten with **four M3×10 screws** from the back (countersunk heads fit best). They thread
   into the plastic, so do not overtighten.
3. Plug in the cable, lower the case into the base and lay the cable in the rear slot.
4. The USB port sits at the bottom, so use the matching display rotation: with TFT_eSPI, `tft.setRotation(0)`.
   In the example project, also set the last value of `calData` to 4 so that touch follows the picture.

## Ballast (recommended)
Six 24.4 × 9 mm pockets under the base take three 1 € coins or four wide M8 washers each. By calculation, a
push at the top of the screen tips it at about 160 g without ballast and 230 g with it. Cover them with tape.
There are also four recesses for 10 mm rubber feet.

---
Designed with OpenSCAD. Contributed by [@chemazener](https://github.com/chemazener).
