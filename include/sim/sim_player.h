// sim_player.h -- the RULES for player movement.
// No raylib in here, no GetFrameTime(). Fixed dt only.
// Coordinates: Y is up, ground is y = 0, (x, y, z) is the player's FEET.

#ifndef SIM_PLAYER_H
#define SIM_PLAYER_H

#include <stdbool.h>

#define SIM_TICK_DT       (1.0f / 60.0f)

#define SIM_GRAVITY       9.81f
#define SIM_JUMP_SPEED    4.0f
#define SIM_WALK_SPEED    4.5f
#define SIM_SPRINT_SPEED  7.0f
#define SIM_GROUND_ACCEL  50.0f
#define SIM_AIR_ACCEL     8.0f
#define SIM_EYE_HEIGHT    1.7f

/**
 * @brief Player structure and its info
 * 
 */
typedef struct {
    float x, y, z;       // position (feet)
    float vx, vy, vz;    // velocity
    float yaw, pitch;    // last view angles (radians)
    bool  on_ground;
} SimPlayer;

/**
 * @brief What the player WANTS to do this tick
 * 
 */
typedef struct {
    float move_x;        // -1 left .. +1 right
    float move_y;        // -1 back .. +1 forward
    float yaw, pitch;    // view angles (radians)
    bool jump;
    bool sprint;
    // Used for Q & E input to tilt head & body
    bool tilt_left;
    bool tilt_right;

    // Fire
    bool fire; // Fires gun
    bool zoom; // ADS
} SimInput;

/**
 * @brief Sets up the simulator for a player
 * 
 * @param p The player
 * @param x X position for the player (when spawned)
 * @param y Y position for the player (when spawned)
 * @param z Z position for the player (when spawned)
 */
void sim_player_init(SimPlayer *p, float x, float y, float z);

/**
 * @brief Ticks the simulator
 * 
 * @param p Player info
 * @param in Input from the player
 * @param dt How many seconds for this tick
 */
void sim_player_tick(SimPlayer *p, const SimInput *in, float dt);

#endif