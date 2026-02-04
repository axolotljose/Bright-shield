# Mirror Shield Light Enhancement - Development Guide

## Overview
This mod adds a dynamic light source to the Mirror Shield in Majora's Mask Recompiled, making it emit light in dark environments.

## Project Structure

```
mirror_shield_light_mod/
├── README.md                          # User-facing documentation
├── DEVELOPMENT.md                     # This file
├── mod.json                           # Mod metadata
├── symbols.txt                        # Game function symbols
├── include/
│   └── config.h                       # Configuration header
└── src/
    ├── mirror_shield_light.c          # Simple implementation
    └── mirror_shield_light_v2.c       # Advanced implementation
```

## Implementation Notes

### Key Game Functions

1. **Player_Update**: Called every frame for the player actor
   - Hook this to check conditions and emit light
   - Access to player state and position

2. **LightContext_InsertLight**: Adds a light to the scene
   - Takes PlayState, LightContext, and LightInfo parameters
   - Creates dynamic lights that follow objects

3. **Player State Flags**:
   - `PLAYER_STATE1_SHIELDING`: Player is blocking with shield
   - `currentShield`: Which shield is equipped (0=none, 1=hero, 2=mirror)

### Light System

The game uses a light context system where lights are added each frame:

```c
LightInfo lightInfo;
lightInfo.type = LIGHT_POINT_GLOW;
lightInfo.params.point.x = posX;
lightInfo.params.point.y = posY;
lightInfo.params.point.z = posZ;
lightInfo.params.point.radius = radius;
lightInfo.params.point.color.r = red;
lightInfo.params.point.color.g = green;
lightInfo.params.point.color.b = blue;

LightContext_InsertLight(play, &play->lightCtx, &lightInfo);
```

### Environment Detection

The mod detects darkness by checking the ambient light settings:

```c
s16 ambientR = play->envCtx.lightSettings.ambientColor[0];
s16 ambientG = play->envCtx.lightSettings.ambientColor[1];
s16 ambientB = play->envCtx.lightSettings.ambientColor[2];
```

These values range from 0-255. Lower values = darker environment.

## Building the Mod

### Prerequisites

1. MM Recomp Mod Template cloned
2. Zelda 64 Recomp toolchain installed
3. C compiler (GCC or Clang)

### Build Steps

1. Clone the mod template:
```bash
git clone https://github.com/Zelda64Recomp/MMRecompModTemplate.git mirror_shield_light
cd mirror_shield_light
```

2. Copy mod files into the template structure:
```bash
cp -r /path/to/mirror_shield_light_mod/* .
```

3. Build according to template instructions:
```bash
# Follow the specific build process for MM Recomp mods
# This typically involves running a build script or makefile
```

## Customization Guide

### Adjusting Light Properties

Edit `include/config.h`:

**Brightness**: Change `LIGHT_INTENSITY` (0.0 - 1.0)
```c
#define LIGHT_INTENSITY 0.8f  // 80% brightness
```

**Range**: Change `LIGHT_RADIUS` (game units)
```c
#define LIGHT_RADIUS 800.0f  // Larger = further reach
```

**Color**: Modify RGB values (0-255)
```c
#define LIGHT_COLOR_R 255
#define LIGHT_COLOR_G 245
#define LIGHT_COLOR_B 220
```

### Behavior Modifications

**Only Light When Blocking**:
```c
#define REQUIRE_SHIELD_BLOCKING 1
```

**Always Emit Light (Testing)**:
```c
#define ALWAYS_EMIT_LIGHT 1
```

**Dynamic Intensity**:
```c
#define DYNAMIC_INTENSITY 1  // Adjust brightness based on darkness
```

## Troubleshooting

### Light Not Appearing

1. **Check Shield Equipped**: Verify `currentShield == 2`
2. **Check Darkness Level**: Try setting `ALWAYS_EMIT_LIGHT 1` to test
3. **Verify Light Insertion**: Add debug prints to confirm function is called
4. **Check Light Radius**: Increase radius to ensure visibility

### Performance Issues

1. **Reduce Light Radius**: Lower values = better performance
2. **Disable Dynamic Intensity**: Set `DYNAMIC_INTENSITY 0`
3. **Check Frame Rate**: Monitor FPS in dark areas

### Compilation Errors

1. **Missing Symbols**: Update `symbols.txt` with correct function names
2. **Header Issues**: Ensure `modding.h` and `global.h` are accessible
3. **Function Signatures**: Verify function prototypes match game version

## Advanced Modifications

### Multiple Light Colors

You could modify the code to change colors based on context:

```c
if (player->transformation == PLAYER_FORM_GORON) {
    lightInfo.params.point.color.r = 255;  // Red for Goron
    lightInfo.params.point.color.g = 100;
    lightInfo.params.point.color.b = 100;
}
```

### Flickering Effect

Add a flicker for a more realistic torch-like effect:

```c
float flicker = 0.9f + (Math_Rand_ZeroOne() * 0.2f);
lightInfo.params.point.radius = LIGHT_RADIUS * flicker;
```

### Directional Light

Instead of point light, emit a cone of light:

```c
lightInfo.type = LIGHT_DIRECTIONAL;
lightInfo.params.dir.x = Math_SinS(player->actor.shape.rot.y);
lightInfo.params.dir.y = 0;
lightInfo.params.dir.z = Math_CosS(player->actor.shape.rot.y);
```

## Testing Checklist

- [ ] Light appears in dark areas (test in Southern Swamp at night)
- [ ] Light disappears in bright areas
- [ ] Light follows player movement
- [ ] Light position matches shield location
- [ ] No performance degradation
- [ ] Compatible with other mods
- [ ] Works with all player transformations
- [ ] Saves/loads correctly

## Known Limitations

1. Light may clip through walls in some areas
2. Performance impact in areas with many light sources
3. May not work correctly during cutscenes
4. Light doesn't reflect off Mirror Shield surface (decorative only)

## Future Enhancements

- Add particle effects around the light source
- Implement light reflection off surfaces
- Add sound effect when light activates
- Create different light patterns for different shields
- Add configuration menu in-game

## Contributing

To improve this mod:
1. Test in various game scenarios
2. Optimize light calculations
3. Add compatibility patches for other mods
4. Document any issues or improvements

## Resources

- [MM Recomp Mod Template](https://github.com/Zelda64Recomp/MMRecompModTemplate)
- [Zelda 64 Recomp Documentation](https://github.com/Zelda64Recomp)
- [MM Decomp Reference](https://github.com/zeldaret/mm)
