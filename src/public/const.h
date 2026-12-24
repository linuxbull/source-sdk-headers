#pragma once

#define MAX_EDICT_BITS 11
#define MAX_EDICTS (1 << MAX_EDICT_BITS)
#define NUM_ENT_ENTRY_BITS (MAX_EDICT_BITS + 2)
#define NUM_ENT_ENTRIES (1 << NUM_ENT_ENTRY_BITS)
#define INVALID_EHANDLE_INDEX 0xFFFFFFFF
#define NUM_SERIAL_NUM_BITS 16
#define NUM_SERIAL_NUM_SHIFT_BITS (32 - NUM_SERIAL_NUM_BITS)
#define ENT_ENTRY_MASK ((1 << NUM_SERIAL_NUM_BITS) - 1)

enum MoveType_t {
  MOVETYPE_NONE = 0,   // never moves
  MOVETYPE_ISOMETRIC,  // For players -- in TF2 commander view, etc.
  MOVETYPE_WALK,       // Player only - moving on the ground
  MOVETYPE_STEP,       // gravity, special edge handling -- monsters use this
  MOVETYPE_FLY,        // No gravity, but still collides with stuff
  MOVETYPE_FLYGRAVITY, // flies through the air + is affected by gravity
  MOVETYPE_VPHYSICS,   // uses VPHYSICS for simulation
  MOVETYPE_PUSH,       // no clip to world, push and crush
  MOVETYPE_NOCLIP,     // No gravity, no collisions, still do velocity/avelocity
  MOVETYPE_LADDER,     // Used by players only when going onto a ladder
  MOVETYPE_OBSERVER,   // Observer movement, depends on player's observer mode
  MOVETYPE_CUSTOM,     // Allows the entity to describe its own physics

  // should always be defined as the last item in the list
  MOVETYPE_LAST = MOVETYPE_CUSTOM,

  MOVETYPE_MAX_BITS = 4
};

enum MoveCollide_t {
  MOVECOLLIDE_DEFAULT = 0,

  // These ones only work for MOVETYPE_FLY + MOVETYPE_FLYGRAVITY
  MOVECOLLIDE_FLY_BOUNCE, // bounces, reflects, based on elasticity of surface
                          // and object - applies friction (adjust velocity)
  MOVECOLLIDE_FLY_CUSTOM, // Touch() will modify the velocity however it likes
  MOVECOLLIDE_FLY_SLIDE, // slides along surfaces (no bounce) - applies friciton
                         // (adjusts velocity)

  MOVECOLLIDE_COUNT, // Number of different movecollides

  // When adding new movecollide types, make sure this is correct
  MOVECOLLIDE_MAX_BITS = 3
};

enum SolidType_t {
  SOLID_NONE = 0,     // no solid model
  SOLID_BSP = 1,      // a BSP tree
  SOLID_BBOX = 2,     // an AABB
  SOLID_OBB = 3,      // an OBB (not implemented yet)
  SOLID_OBB_YAW = 4,  // an OBB, constrained so that it can only yaw
  SOLID_CUSTOM = 5,   // Always call into the entity for tests
  SOLID_VPHYSICS = 6, // solid vphysics object, get vcollide from the model and
                      // collide with that
  SOLID_LAST,
};

enum RenderMode_t {
  kRenderNormal = 0,   // src
  kRenderTransColor,   // c*a+dest*(1-a)
  kRenderTransTexture, // src*a+dest*(1-a)
  kRenderGlow, // src*a+dest -- No Z buffer checks -- Fixed size in screen space
  kRenderTransAlpha,         // src*srca+dest*(1-srca)
  kRenderTransAdd,           // src*a+dest
  kRenderEnvironmental,      // not drawn, used for environmental effects
  kRenderTransAddFrameBlend, // use a fractional frame value to blend between
                             // animation frames
  kRenderTransAlphaAdd,      // src + dest*(1-a)
  kRenderWorldGlow, // Same as kRenderGlow but not fixed size in screen space
  kRenderNone,      // Don't render.

  kRenderModeCount, // must be last
};

#define MAX_AREA_STATE_BYTES 32
#define MAX_AREA_PORTAL_STATE_BYTES 24
#ifndef MAX_PATH
#define MAX_PATH 260
#endif

// a player name may have 31 chars + 0 on the PC.
// the 360 only allows 15 char + 0, but stick with the larger PC size for
// cross-platform communication
#define MAX_PLAYER_NAME_LENGTH 32

#define SIGNED_GUID_LEN                                                        \
  32 // Hashed CD Key (32 hex alphabetic chars + 0 terminator )

// a client can have up to 4 customization files (logo, sounds, models, txt).
#define MAX_CUSTOM_FILES 4          // max 4 files
#define MAX_CUSTOM_FILE_SIZE 524288 // Half a megabyte