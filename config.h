#ifndef MIRROR_SHIELD_CONFIG_H
#define MIRROR_SHIELD_CONFIG_H

// ============================================
// Mirror Shield Light Enhancement Configuration
// ============================================

// Light Intensity (0.0 to 1.0)
// Controls how bright the light appears
// Default: 0.8 (80% brightness)
#define LIGHT_INTENSITY 0.8f

// Light Radius (in game units)
// Controls how far the light reaches
// Default: 800.0 units
// Recommended range: 400.0 - 1500.0
#define LIGHT_RADIUS 800.0f

// Light Color (RGB values 0-255)
// Controls the color of the emitted light
// Default: Warm white (255, 245, 220)
#define LIGHT_COLOR_R 255
#define LIGHT_COLOR_G 245
#define LIGHT_COLOR_B 220

// Alternative color presets (uncomment to use):
// Cool White: 245, 255, 255
// Pure White: 255, 255, 255
// Warm Yellow: 255, 230, 180
// Blue Tint: 200, 220, 255

// Darkness Threshold
// Determines how dark it needs to be for the light to activate
// Lower values = activates in less dark areas
// Default: 0.3 (30% darkness)
#define DARKNESS_THRESHOLD 0.3f

// Light Height Offset
// How high above Link's position the light source is placed
// Default: 60.0 units (approximately shield height)
#define LIGHT_HEIGHT_OFFSET 60.0f

// Enable/Disable Features
// Set to 1 to enable, 0 to disable

// Only emit light when shield is actively blocking
#define REQUIRE_SHIELD_BLOCKING 0

// Emit light even in well-lit areas (for testing)
#define ALWAYS_EMIT_LIGHT 0

// Enable dynamic intensity based on darkness level
#define DYNAMIC_INTENSITY 1

#endif // MIRROR_SHIELD_CONFIG_H
