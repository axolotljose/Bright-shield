# Quick Start Guide - Mirror Shield Light Mod

## What This Mod Does

Makes the Mirror Shield emit light in dark areas of Majora's Mask, turning it into a useful tool for exploring dark dungeons and nighttime environments.

## Installation (5 Minutes)

### Step 1: Get the Template
```bash
git clone https://github.com/Zelda64Recomp/MMRecompModTemplate.git mirror_shield_light
cd mirror_shield_light
```

### Step 2: Copy Mod Files
Copy all files from this mod into your cloned template directory.

### Step 3: Build
Follow the build instructions in the MM Recomp Mod Template README. Typically:
```bash
# Run the build script provided by the template
./build.sh
```

### Step 4: Install
Place the compiled mod file (usually a `.dll` or `.so`) into your Zelda 64 Recomp mods folder:
- **Windows**: `%APPDATA%/Zelda64Recomp/mods/`
- **Linux**: `~/.local/share/Zelda64Recomp/mods/`
- **Mac**: `~/Library/Application Support/Zelda64Recomp/mods/`

### Step 5: Enable
Launch Zelda 64 Recomp, go to Mods menu, and enable "Mirror Shield Light Enhancement"

## Testing It Out

1. Start a game where you have the Mirror Shield
2. Go to a dark area (Southern Swamp at night is good)
3. Equip the Mirror Shield
4. Watch it light up your surroundings!

## Quick Customization

Want to change how it works? Edit `include/config.h`:

**Brighter Light**:
```c
#define LIGHT_INTENSITY 1.0f  // Maximum brightness
```

**Larger Radius**:
```c
#define LIGHT_RADIUS 1200.0f  // Larger area
```

**Different Color** (Cool White):
```c
#define LIGHT_COLOR_R 245
#define LIGHT_COLOR_G 255
#define LIGHT_COLOR_B 255
```

After changes, rebuild and replace the mod file.

## Troubleshooting

**Light not showing?**
- Make sure you're in a dark area (try at night)
- Verify Mirror Shield is equipped
- Try setting `ALWAYS_EMIT_LIGHT 1` in config.h for testing

**Game crashing?**
- Disable other mods to check for conflicts
- Verify you're using the latest version of Zelda 64 Recomp
- Check build logs for errors

**Performance issues?**
- Lower `LIGHT_RADIUS` to 500.0 or less
- Disable `DYNAMIC_INTENSITY`

## Need Help?

- Check DEVELOPMENT.md for detailed technical info
- Review README.md for full documentation
- Open an issue on GitHub if you find bugs

## What's Next?

Once it's working, you can:
- Experiment with different light colors
- Adjust the brightness for your preference
- Share your customized version with others
- Report any bugs or suggest improvements

Enjoy your illuminated adventures in Termina!
