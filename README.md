# Mirror Shield Light Enhancement Mod

A mod for Majora's Mask Recompiled that makes the Mirror Shield emit light in dark areas, allowing you to see your surroundings when holding it.

## Features

- Mirror Shield emits a bright light when equipped in dark environments
- Adjustable light intensity and radius
- Seamless integration with the base game
- Performance optimized

## Installation

1. Clone this repository
2. Follow the setup instructions in the [MM Recomp Mod Template](https://github.com/Zelda64Recomp/MMRecompModTemplate)
3. Build the mod using the provided build scripts
4. Place the compiled mod in your Zelda 64 Recomp mods folder

## Building

```bash
# Clone the template
git clone https://github.com/Zelda64Recomp/MMRecompModTemplate.git mirror_shield_light

# Copy mod files into the template
# Build according to template instructions
```

## Configuration

You can adjust the light parameters in `src/mirror_shield_light.c`:
- `LIGHT_INTENSITY`: Brightness of the emitted light (0.0 - 1.0)
- `LIGHT_RADIUS`: How far the light reaches (in game units)
- `LIGHT_COLOR`: RGB values for the light color

## Technical Details

The mod hooks into the player's shield rendering and adds a dynamic light source when the Mirror Shield is equipped and Link is in a dark area.

## Credits

Created using the MM Recomp Mod Template
