// Going to replace this with ACTUAL stuff that lets the server do it later, but this is an early WIP lol

#include <sim/sim_player.h>
#include <math.h>

static float approach(float cur, float target, float delta) {
    if (cur < target) {
        cur += delta;
        if (cur > target) cur = target;
    } else {
        cur -= delta;
        if (cur < target) cur = target;
    }
    return cur;
}

void sim_player_init(SimPlayer *p, float x, float y, float z) {
    *p = (SimPlayer){0};
    p->x = x;
    p->y = y;
    p->z = z;
    p->on_ground = (y <= 0.0f);
}

void sim_player_tick(SimPlayer *p, const SimInput *in, float dt) {
    p->yaw   = in->yaw;
    p->pitch = in->pitch;

    // Flat forward/right vectors from yaw (Y-up, yaw 0 faces +Z).
    float fx =  sinf(in->yaw), fz = cosf(in->yaw);
    float rx = -cosf(in->yaw), rz = sinf(in->yaw);

    // Wish direction
    float wx = rx * in->move_x + fx * in->move_y;
    float wz = rz * in->move_x + fz * in->move_y;
    float len = sqrtf(wx * wx + wz * wz);
    if (len > 1.0f) { wx /= len; wz /= len; }   // no faster diagonals

    float speed = in->sprint ? SIM_SPRINT_SPEED : SIM_WALK_SPEED;
    float accel = (p->on_ground ? SIM_GROUND_ACCEL : SIM_AIR_ACCEL) * dt;

    p->vx = approach(p->vx, wx * speed, accel);
    p->vz = approach(p->vz, wz * speed, accel);

    // Jump
    if (in->jump && p->on_ground) {
        p->vy = SIM_JUMP_SPEED;
        p->on_ground = false;
    }

    // Gravity + integrate
    p->vy -= SIM_GRAVITY * dt;
    p->x  += p->vx * dt;
    p->y  += p->vy * dt;
    p->z  += p->vz * dt;

    // Flat ground at y = 0
    if (p->y <= 0.0f) {
        p->y = 0.0f;
        p->vy = 0.0f;
        p->on_ground = true;
    } else {
        p->on_ground = false;
    }
}