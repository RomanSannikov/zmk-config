# Nibble 65

![Nibble 65](nibble65.jpg)

## Overview

This is my first keyboard build. For the most part it is assembled following [the instruction](https://github.com/nullbitsco/docs/blob/main/nibble/build_guide_en.md) but some of the things went off track.

The optional slots contain: 
 - a rotary encoder
 - 3 keys
 - an OLED screen (the wires are run between switches)

I also soldered a TRRS Jack for a potential extension.

For this build I chose Gateron G Pro Two-Stage Spring Silver switches and TX AP PCB Mount Screw-in stabilizers.

One of the goals of this build was to make the keyboard wireless so I went with a nicenano v2. I still need to add a battery and a power switch.

## OLED animation

The OLED UI is implemented locally in `boards/shields/nibble_oled` and does not depend on an
external display module. The upstream `nibble` shield still provides the SSD1306 hardware
definition, while `nibble_oled` owns the screen layout and animation.

The cat sits with both paws raised on the left half of the 128x32 display. Normal key presses
alternate paws, with each paw returning to rest after 100 ms. Press two keys within 150 ms and
the cat slaps with both paws. During a fast run it lifts both paws between slaps instead of
freezing against the table. Battery, output profile, active layer, and WPM stay on the right.

![OLED sprites: idle, left strike, right strike, both paws](boards/shields/nibble_oled/assets/bongo_cat_sprites.png)

From left to right, the 64x32 sprites show idle, left paw down, right paw down, and both down.
To regenerate the strip and the firmware's 1-bit LVGL arrays from the original GIF, run
`python3 boards/shields/nibble_oled/assets/generate_bongo_cat.py bongo-cat.gif` with ImageMagick 7
installed. The generator cuts the raised and lowered poses between the paws and combines the
halves. The firmware build uses the generated arrays; it doesn't need the GIF or ImageMagick.

The display intentionally remains on and keyboard deep sleep is disabled. This makes the idle cat
permanently visible, but increases battery use and OLED wear.

## Setback

![Nibble 65 setback](nibble65_bypass.jpg)

As you can see in the picture, I messed up one LED. While I was waiting for my stabilizers to arrive, one WS2812B LED tore off with PCB pads. I was not able to solder either the original LED or a spare one from the set, so I came up with bypassing that broken LED with wires.

If you have something similar, don't do it as I did it! I had not read all the steps before bypassing it as shown in the picture. Later, I found out that the middle acrylic spacer couldn't fit properly because of these wires, so it's better to solder the wires vertically, not horizontally as I initially did.

## Keymap

![keymap](keymap.png)

### Shortcuts

Hold **Fn** (the **Function** key immediately left of the Left Arrow) and press a key below.
Positions are the same in both layouts. Switching layouts changes the modifiers, not the
Bluetooth connection.

| While holding Fn | Action |
| --- | --- |
| Second key left of Space (Windows key in Default) | Select the Windows/Default layout |
| Key immediately left of Space (Left Alt in Default) | Select the macOS layout (Command next to Space) |
| Turn the knob | Change the underglow hue |
| Page Up / Page Down | Increase / decrease underglow brightness |
| `/` | Cycle to the next underglow effect |
| `,` / `.` | Slow down / speed up the underglow effect |
| Middle / bottom of the three keys below the knob | Select the previous / next Bluetooth profile |
| Top key below the knob (Print Screen) | Clear the selected Bluetooth pairing; that profile will need to be paired again |
| Left / Down / Right Arrow | Previous track / play or pause / next track |
| `1` through `0`, then `-` and `=` | F1 through F12, in order |
| Esc / Home | Grave accent / End |
| Delete | Enter the bootloader for flashing |

Without Fn, turning the knob adjusts volume; pressing it toggles mute.
