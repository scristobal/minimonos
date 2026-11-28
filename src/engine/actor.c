#include "minimonos.h"
#include <math.h>

void update_actor(Actor *actor, float seconds)
{
    if (actor->acting) {
        actor->acting_left -= seconds;
        if (actor->acting_left <= 0)
            actor->acting = NULL;
    }
    if (actor->walking) {
        float dx = actor->to_x - actor->x, dy = actor->to_y - actor->y;
        float distance = sqrtf(dx * dx + dy * dy), step = actor->speed * seconds;
        if (fabsf(dx) >= 1)
            actor->facing = dx < 0 ? LEFT : RIGHT;
        if (distance <= step) {
            actor->x = actor->to_x;
            actor->y = actor->to_y;
            actor->walking = false;
        } else {
            actor->x += dx / distance * step;
            actor->y += dy / distance * step;
        }
    }
}

static const Anim *pose(const Actor *actor, bool *side)
{
    *side = false;
    if (actor->acting)
        return actor->acting;
    if (actor->walking && actor->walk)
        return *side = true, actor->walk;
    if (actor->facing == FRONT && actor->front)
        return actor->talking && actor->front_talk ? actor->front_talk : actor->front;
    if (actor->facing == BACK && actor->back)
        return actor->back;
    if (actor->side)
        return *side = true, actor->talking && actor->side_talk ? actor->side_talk : actor->side;
    return actor->talking && actor->front_talk ? actor->front_talk : actor->front;
}

/* The side poses face right, and face left mirrored. */
static bool mirrored(const Actor *actor)
{
    bool side;
    pose(actor, &side);
    return side && actor->facing == LEFT;
}

static int frame_left(const Actor *actor, int frame_w)
{
    return (int)lroundf(actor->x) - (mirrored(actor) ? frame_w - 1 - actor->feet.x : actor->feet.x);
}

void draw_actor(const Actor *actor)
{
    if (!actor->visible)
        return;
    bool side;
    const Anim *anim = pose(actor, &side);
    if (actor->shadow)
        draw_frame(actor->shadow, 0, (int)lroundf(actor->x) - camera - actor->shadow->frame_w / 2,
                   (int)lroundf(actor->y) - 1 - actor->shadow->frame_h / 2, false);
    draw_anim(anim, now, frame_left(actor, anim->image->frame_w) - camera, (int)lroundf(actor->y) - actor->feet.y,
              mirrored(actor));
}

Rect actor_body(const Actor *actor)
{
    bool side;
    int frame_w = pose(actor, &side)->image->frame_w;
    Rect body = actor->body;
    body.x = frame_left(actor, frame_w) + (mirrored(actor) ? frame_w - body.x - body.w : body.x);
    body.y += (int)lroundf(actor->y) - actor->feet.y;
    return body;
}
