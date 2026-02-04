#include "modding.h"
#include "global.h"
#include "config.h"

// ============================================
// Mirror Shield Light Enhancement Mod
// ============================================

// Light node structure for managing our custom light
typedef struct {
    LightNode* lightNode;
    LightInfo lightInfo;
    bool isActive;
} MirrorShieldLight;

static MirrorShieldLight mirrorLight = {0};

// ============================================
// Helper Functions
// ============================================

/**
 * Check if the current area is dark enough to warrant light emission
 * @param play The current play state
 * @return true if area is dark, false otherwise
 */
bool IsInDarkArea(PlayState* play) {
    #if ALWAYS_EMIT_LIGHT
    return true;
    #endif
    
    // Check ambient light levels
    s16 ambientR = play->envCtx.lightSettings.ambientColor[0];
    s16 ambientG = play->envCtx.lightSettings.ambientColor[1];
    s16 ambientB = play->envCtx.lightSettings.ambientColor[2];
    
    // Calculate average brightness (0-255 scale)
    s16 avgBrightness = (ambientR + ambientG + ambientB) / 3;
    
    // Check if below darkness threshold
    float normalizedBrightness = avgBrightness / 255.0f;
    
    return normalizedBrightness < DARKNESS_THRESHOLD;
}

/**
 * Check if Mirror Shield is currently equipped
 * @param player Pointer to player actor
 * @return true if Mirror Shield is equipped, false otherwise
 */
bool IsMirrorShieldEquipped(Player* player) {
    // Check current shield type
    // In Majora's Mask, Mirror Shield ID is typically 2
    return (player->currentShield == 2);
}

/**
 * Check if player is currently blocking with shield
 * @param player Pointer to player actor
 * @return true if blocking, false otherwise
 */
bool IsPlayerBlocking(Player* player) {
    // Check if player is in a blocking state
    // This checks the player's action state
    return (player->stateFlags1 & PLAYER_STATE1_SHIELDING);
}

/**
 * Calculate dynamic light intensity based on darkness level
 * @param play The current play state
 * @return Adjusted light intensity value
 */
float GetDynamicIntensity(PlayState* play) {
    #if !DYNAMIC_INTENSITY
    return LIGHT_INTENSITY;
    #endif
    
    s16 ambientR = play->envCtx.lightSettings.ambientColor[0];
    s16 ambientG = play->envCtx.lightSettings.ambientColor[1];
    s16 ambientB = play->envCtx.lightSettings.ambientColor[2];
    
    s16 avgBrightness = (ambientR + ambientG + ambientB) / 3;
    float normalizedBrightness = avgBrightness / 255.0f;
    
    // Inversely scale intensity with brightness
    // Darker = brighter light
    float dynamicIntensity = LIGHT_INTENSITY * (1.0f - normalizedBrightness);
    
    // Clamp to maximum intensity
    if (dynamicIntensity > LIGHT_INTENSITY) {
        dynamicIntensity = LIGHT_INTENSITY;
    }
    
    return dynamicIntensity;
}

// ============================================
// Main Light Management Functions
// ============================================

/**
 * Initialize the mirror shield light
 * @param play The current play state
 */
void InitMirrorShieldLight(PlayState* play) {
    if (!mirrorLight.isActive) {
        // Set up light info
        mirrorLight.lightInfo.type = LIGHT_POINT_GLOW;
        mirrorLight.lightInfo.params.point.radius = LIGHT_RADIUS;
        
        mirrorLight.isActive = true;
    }
}

/**
 * Update the mirror shield light position and properties
 * @param play The current play state
 * @param player Pointer to player actor
 */
void UpdateMirrorShieldLight(PlayState* play, Player* player) {
    if (!mirrorLight.isActive) {
        InitMirrorShieldLight(play);
    }
    
    // Update light position to follow player
    Vec3f lightPos;
    lightPos.x = player->actor.world.pos.x;
    lightPos.y = player->actor.world.pos.y + LIGHT_HEIGHT_OFFSET;
    lightPos.z = player->actor.world.pos.z;
    
    // Adjust position based on player's facing direction
    // This makes the light appear to come from the shield
    f32 shieldOffsetX = Math_SinS(player->actor.shape.rot.y) * 20.0f;
    f32 shieldOffsetZ = Math_CosS(player->actor.shape.rot.y) * 20.0f;
    
    lightPos.x += shieldOffsetX;
    lightPos.z += shieldOffsetZ;
    
    // Update light properties
    mirrorLight.lightInfo.params.point.x = lightPos.x;
    mirrorLight.lightInfo.params.point.y = lightPos.y;
    mirrorLight.lightInfo.params.point.z = lightPos.z;
    
    // Set color
    mirrorLight.lightInfo.params.point.color.r = LIGHT_COLOR_R;
    mirrorLight.lightInfo.params.point.color.g = LIGHT_COLOR_G;
    mirrorLight.lightInfo.params.point.color.b = LIGHT_COLOR_B;
    
    // Set dynamic intensity if enabled
    float intensity = GetDynamicIntensity(play);
    mirrorLight.lightInfo.params.point.radius = LIGHT_RADIUS * intensity;
}

// ============================================
// Game Function Hooks
// ============================================

/**
 * Hook into player update to manage shield light
 * This runs every frame the player is active
 */
RECOMP_PATCH void Player_Update(Actor* thisx, PlayState* play) {
    Player* player = (Player*)thisx;
    
    // Check if we should emit light
    bool shouldEmitLight = IsMirrorShieldEquipped(player) && IsInDarkArea(play);
    
    #if REQUIRE_SHIELD_BLOCKING
    shouldEmitLight = shouldEmitLight && IsPlayerBlocking(player);
    #endif
    
    if (shouldEmitLight) {
        UpdateMirrorShieldLight(play, player);
        
        // Add light to the scene
        LightContext_InsertLight(play, &play->lightCtx, &mirrorLight.lightInfo);
    }
}

/**
 * Hook into scene initialization to set up our light system
 */
RECOMP_PATCH void Play_Init(PlayState* play) {
    // Initialize the mirror shield light system
    mirrorLight.isActive = false;
}

// ============================================
// Mod Entry Point
// ============================================

/**
 * Mod initialization function
 * Called when the mod is loaded
 */
RECOMP_EXPORT void recomp_main(void) {
    // Mod initialization
    // Any setup code goes here
}
