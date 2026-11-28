/* The set: the treehouse, the things in it, and where each one is. */
#include "minimonos.h"
#include <stdio.h>
#include <string.h>

#define NONE ((Rect){ 0 })
/* the fireflies fly in this part of the doorway and the room */
#define AREA_FIREFLIES ((Rect){ 38, 75, 111, 16 })

float lamp_thrown_at = -1, fish_jumped_at = -1, trap_opened_at = -1;

static Actor courier = {
    .front = &ANIM_COURIER_FRONT, .front_talk = &ANIM_COURIER_FRONT_TALK, .side = &ANIM_COURIER_SIDE,
    .side_talk = &ANIM_COURIER_SIDE_TALK, .walk = &ANIM_COURIER_SIDE_WALK, .back = &ANIM_COURIER_BACK,
    .feet = COURIER_FEET, .body = COURIER_BODY, .head = 65, .shadow = &IMG_SHADOW, .speed = 62,
};
static Actor samu = { .front = &ANIM_SAMU_IDLE, .front_talk = &ANIM_SAMU_IDLE_TALK, .feet = SAMU_FEET, .body = SAMU_BODY, .head = 35 };
static Actor dago = { .front = &ANIM_DAGO_IDLE, .front_talk = &ANIM_DAGO_IDLE_TALK, .feet = DAGO_FEET, .body = DAGO_BODY, .head = 36 };
static Actor kartones = { .front = &ANIM_KARTONES_IDLE, .front_talk = &ANIM_KARTONES_IDLE_TALK, .feet = KARTONES_FEET, .body = KARTONES_BODY, .head = 36 };
static Actor lobo = { .front = &ANIM_LOBO_IDLE, .front_talk = &ANIM_LOBO_IDLE_TALK, .feet = LOBO_FEET, .body = LOBO_BODY, .head = 36 };
static Actor gopher = { .front = &ANIM_GOPHER_IDLE, .feet = GOPHER_FEET, .body = GOPHER_BODY, .head = 21, .shadow = &IMG_SHADOW_SMALL };
static Actor crab = { .side = &ANIM_CRAB_LIT_SIDE, .walk = &ANIM_CRAB_LIT_SIDE_WALK, .feet = CRAB_FEET, .body = CRAB_BODY, .head = 24, .speed = 26 };

Thing things[THING_COUNT] = {
    [COURIER] = { "courier", .actor = &courier, .colour = 0xfff6f4e6, .voice = "player" },
    [SAMU] = { "Samu", .stand = AT_SAMU_STAND, .facing = LEFT, .usual = TALK_TO, .act = act_samu, .actor = &samu, .colour = 0xff7ed4ae, .voice = "samu" },
    [DAGO] = { "Dago", .stand = AT_DAGO_STAND, .facing = RIGHT, .usual = TALK_TO, .act = act_dago, .actor = &dago, .colour = 0xfffbe46a, .voice = "dago" },
    [KARTONES] = { "Kartones", .stand = AT_KARTONES_STAND, .facing = RIGHT, .usual = TALK_TO, .act = act_kartones, .actor = &kartones, .colour = 0xfff08252, .voice = "kartones" },
    [LOBO] = { "Lobo", .stand = AT_LOBO_STAND, .facing = RIGHT, .usual = TALK_TO, .act = act_lobo, .actor = &lobo, .colour = 0xffa9c4f0, .voice = "lobo" },
    [GOPHER] = { "gopher", .stand = AT_GOPHER_STAND, .facing = RIGHT, .act = act_gopher, .actor = &gopher, .colour = INK_SAID },
    [CRAB] = { "crab with a lamp", .usual = PICK_UP, .act = act_crab, .actor = &crab, .colour = 0xffe0553c },

    [NARRATOR] = { "narrator", .colour = INK_SAID, .voice = "narrator" },
    [VOICE_BELOW] = { "voice below", .speaks_at = AT_VOICE_BELOW_TEXT, .colour = INK_SAID, .voice = "narrator" },
    [COURIER_BELOW] = { "courier below", .speaks_at = AT_COURIER_BELOW_TEXT, .colour = 0xfff6f4e6, .voice = "player" },

    [DOOR] = { "door", AREA_DOOR, AT_DOOR_STAND, BACK, .usual = WALK_TO, .act = act_door },
    [CARVING] = { "carving", AREA_DOOR_SIGN, AT_DOOR_SIGN_STAND, BACK, .act = act_carving },
    [FIREFLIES] = { "fireflies", AREA_FIREFLIES, AT_FIREFLIES_STAND, LEFT, .act = act_fireflies },
    [BOARD] = { "cork board", AREA_BOARD, AT_BOARD_STAND, LEFT, .act = act_board },
    [PIXEL] = { "stuck pixel", AREA_PIXEL, AT_PIXEL_STAND, BACK, .act = act_pixel },
    [LANTERN1] = { "lantern", AREA_LANTERN1, AT_LANTERN_STAND, BACK, .act = act_lantern1 },
    [LANTERN2] = { "lantern", AREA_LANTERN2, AT_LANTERN2_STAND, BACK, .act = act_lantern2 },
    [HANGING_BANANAS] = { "hanging bananas", AREA_BANANAS, AT_HANGING_BANANAS_STAND, BACK, .act = act_hanging_bananas },
    [SIGN] = { "sign", AREA_SIGN, AT_SIGN_STAND, BACK, .act = act_sign },
    [MONITOR] = { "monitor", AREA_MONITOR, AT_MONITOR_STAND, RIGHT, .act = act_monitor },
    [POSTER1] = { "poster", AREA_POSTER1, AT_POSTER1_STAND, BACK, .act = act_poster1 },
    [POSTER2] = { "poster", AREA_POSTER2, AT_POSTER2_STAND, BACK, .act = act_poster2 },
    [POSTER3] = { "poster", AREA_POSTER3, AT_POSTER3_STAND, BACK, .act = act_poster3 },
    [SHELF] = { "shelf of games", AREA_SHELF, AT_SHELF_STAND, RIGHT, .act = act_shelf },
    [DUCK] = { "rubber duck", AREA_DUCK, AT_DUCK_STAND, RIGHT, .act = act_duck, .speaks_at = AT_DUCK_TEXT, .colour = 0xfffbe46a, .voice = "duck" },
    [WINDOW] = { "window", AREA_WINDOW, AT_WINDOW_STAND, RIGHT, .act = act_window },
    [MOON] = { "moon", AREA_MOON, AT_MOON_STAND, BACK, .act = act_moon },
    [LIGHTHOUSE] = { "lighthouse", AREA_LIGHTHOUSE, AT_LIGHTHOUSE_STAND, RIGHT, .act = act_lighthouse },
    [DAGO_LAPTOP] = { "Dago's laptop", AREA_DAGO_LAPTOP, AT_DAGO_LAPTOP_STAND, RIGHT, .act = act_dago_laptop },
    [BUCKET] = { "bucket", AREA_BUCKET, AT_BUCKET_STAND, RIGHT, .act = act_bucket },
    [TELEVISION] = { "television", AREA_TV, AT_TV_STAND, RIGHT, .act = act_television },
    [GIANT_GAME_BOY] = { "giant Game Boy", AREA_GB, AT_GB_STAND, BACK, .act = act_giant_game_boy },
    [SKETCHES] = { "level sketches", AREA_SKETCHES, AT_SKETCHES_STAND, RIGHT, .act = act_sketches },
    [CONSOLES] = { "old consoles", AREA_CONSOLES, AT_CONSOLES_STAND, RIGHT, .act = act_consoles },
    [CARTRIDGES] = { "cartridges", AREA_CARTRIDGES, AT_CARTRIDGES_STAND, LEFT, .act = act_cartridges },
    [LAPTOP] = { "Kartones's laptop", AREA_KARTONES_LAPTOP, AT_LAPTOP_STAND, RIGHT, .act = act_laptop },
    [GAME_BOY] = { "Game Boy", AREA_GAME_BOY, AT_GAME_BOY_STAND, RIGHT, .act = act_game_boy },
    [MAP] = { "map", AREA_MAP, AT_MAP_STAND, BACK, .act = act_map },
    [ROPE] = { "rope", AREA_ROPE, AT_ROPE_STAND, RIGHT, .act = act_rope },
    [CRATE] = { "crate", AREA_CRATE, AT_CRATE_STAND, RIGHT, .act = act_crate },
    [TRAPDOOR] = { "trapdoor", NONE, AT_TRAPDOOR_STAND, RIGHT, .act = act_trapdoor },
    [RUG] = { "rug", AREA_RUG, AT_RUG_STAND, RIGHT, .act = act_rug },
    [KEYPAD] = { "keypad", NONE, AT_KEYPAD_STAND, RIGHT, .usual = USE, .act = act_keypad },

    [MUG] = { "mug", AREA_MUG, AT_MUG_STAND, LEFT, .act = act_mug, .icon = &ANIM_ITEMS_MUG },
    [PEN] = { "pen", AREA_PEN, AT_PEN_STAND, LEFT, .act = act_pen, .icon = &ANIM_ITEMS_PEN },
    [TIN] = { "bait tin", AREA_TIN, AT_TIN_STAND, RIGHT, .act = act_tin, .icon = &ANIM_ITEMS_TIN },

    [BANANAS] = { "bananas", .act = act_bananas, .icon = &ANIM_ITEMS_BANANAS },
    [SLIP] = { "delivery slip", .act = act_slip, .icon = &ANIM_ITEMS_SLIP },
    [PEELED_BANANA] = { "peeled banana", .act = act_peeled_banana, .icon = &ANIM_ITEMS_PEELED },
    [TIN_WITH_FIREFLY] = { "tin with a firefly", .act = act_tin_with_firefly, .icon = &ANIM_ITEMS_TIN_FLY },
    [LAMP] = { "lighthouse lamp", .act = act_lamp, .icon = &ANIM_ITEMS_LAMP },
    [CARD] = { "troop card", .act = act_card, .icon = &ANIM_ITEMS_CARD },
    [GUIDE] = { "guide book", .act = act_guide, .icon = &ANIM_ITEMS_GUIDE },
    [TROPHY] = { "participation trophy", .act = act_trophy, .icon = &ANIM_ITEMS_PLASTIC },
};

void reset_game(void)
{
    memset(&game, 0, sizeof game);
    game.door_open = true;
    lamp_thrown_at = fish_jumped_at = trap_opened_at = -1;
    const struct { Actor *actor; Point feet; } PLACES[] = {
        { &samu, AT_SAMU_FEET }, { &dago, AT_DAGO_FEET }, { &kartones, AT_KARTONES_FEET }, { &lobo, AT_LOBO_FEET },
        { &gopher, AT_GOPHER_FEET }, { &courier, AT_COURIER_START }, { &crab, AT_CRAB_LEFT },
    };
    for (int i = 0; i < (int)(sizeof PLACES / sizeof PLACES[0]); i++) {
        Actor *actor = PLACES[i].actor;
        actor->x = (float)PLACES[i].feet.x;
        actor->y = (float)PLACES[i].feet.y;
        actor->facing = FRONT;
        actor->visible = true;
        actor->walking = actor->talking = false;
        actor->acting = NULL;
    }
    courier.visible = crab.visible = false;
}

void refresh_room(void)
{
    static char bananas[32];
    snprintf(bananas, sizeof bananas, "bananas (%d)", bananas_left());
    things[BANANAS].name = bananas;

    things[MUG].name = has(MUG) ? "mug of frozen coffee" : "mug";
    things[MUG].area = game.mug == MUG_ON_DESK ? AREA_MUG : game.mug == MUG_ON_LAPTOP ? AREA_MUG_ON_LAPTOP : NONE;
    things[MUG].stand = game.mug == MUG_ON_LAPTOP ? AT_MUG_STAND_LAPTOP : AT_MUG_STAND;
    things[MUG].facing = game.mug == MUG_ON_LAPTOP ? RIGHT : LEFT;
    things[PEN].area = game.pen == PEN_ON_BOARD ? AREA_PEN : NONE;
    things[TIN].area = game.tin == TIN_ON_SILL ? AREA_TIN : NONE;
    things[FIREFLIES].area = game.door_open ? AREA_FIREFLIES : NONE;
    things[RUG].area = game.rug_moved ? AREA_RUG_ASIDE : AREA_RUG;
    things[RUG].stand = game.rug_moved ? AT_RUG_STAND_MOVED : AT_RUG_STAND;
    things[TRAPDOOR].area = game.rug_moved ? AREA_TRAPDOOR : NONE;
    things[KEYPAD].area = game.rug_moved && !game.trap_open ? AREA_KEYPAD : NONE;

    things[CRAB].name = game.lamp_taken ? "crab" : "crab with a lamp";
    crab.side = game.lamp_taken ? &ANIM_CRAB_SIDE : &ANIM_CRAB_LIT_SIDE;
    crab.walk = game.lamp_taken ? &ANIM_CRAB_SIDE_WALK : &ANIM_CRAB_LIT_SIDE_WALK;

    things[TROPHY].name = game.trophy == GOLDEN_TROPHY ? "golden trophy" : "participation trophy";
    things[TROPHY].icon = game.trophy == GOLDEN_TROPHY ? &ANIM_ITEMS_CUP : &ANIM_ITEMS_PLASTIC;
}

static void draw_layer(const Image *layer, int dx)
{
    draw_frame(layer, 0, dx - camera, 0, false);
}

static void draw_image(const Image *image, Point at)
{
    draw_frame(image, 0, at.x - camera, at.y, false);
}

/* A picture that plays once from started and then stays on the last frame. */
static void draw_once(const Anim *anim, float started, Point at)
{
    float t = SDL_min(now - started, (anim->count - 1) * anim->ms / 1000.0f);
    draw_in_room(anim, t, at);
}

void draw_room(void)
{
    static const Anim *const STARS[7] = { &ANIM_STARS_STAR1, &ANIM_STARS_STAR2, &ANIM_STARS_STAR3,
        &ANIM_STARS_STAR4, &ANIM_STARS_STAR5, &ANIM_STARS_STAR6, &ANIM_STARS_STAR7 };
    static const Point STARS_AT[7] = { AT_STAR1, AT_STAR2, AT_STAR3, AT_STAR4, AT_STAR5, AT_STAR6, AT_STAR7 };
    static const Anim *const DOOR_STARS[4] = { &ANIM_DOOR_STARS_DOOR_STAR1, &ANIM_DOOR_STARS_DOOR_STAR2,
        &ANIM_DOOR_STARS_DOOR_STAR3, &ANIM_DOOR_STARS_DOOR_STAR4 };
    static const Point DOOR_STARS_AT[4] = { AT_DOOR_STAR1, AT_DOOR_STAR2, AT_DOOR_STAR3, AT_DOOR_STAR4 };

    /* outside: the sky, the sea and the lighthouse through the window, the night through the door */
    draw_layer(&IMG_ROOM_SKY, 0);
    for (int i = 0; i < 7; i++)
        draw_in_room(STARS[i], now, STARS_AT[i]);
    draw_in_room(&ANIM_GLINTS, now, AT_GLINTS);
    draw_layer(&IMG_ROOM_MID, 0);
    if (game.lighthouse_lit)
        draw_in_room(&ANIM_LIGHTHOUSE_BEAM, now, AT_BEAM_REACH);
    if (fish_jumped_at >= 0 && !anim_over(&ANIM_FISH_JUMP, now - fish_jumped_at))
        draw_in_room(&ANIM_FISH_JUMP, now - fish_jumped_at, AT_FISH_JUMP_PICTURE);
    draw_layer(&IMG_ROOM_DOOR_SKY, 0);
    for (int i = 0; i < 4; i++)
        draw_in_room(DOOR_STARS[i], now, DOOR_STARS_AT[i]);
    draw_layer(&IMG_ROOM_DOOR_BRANCHES, 0);

    /* the room */
    draw_layer(&IMG_ROOM_BG, 0);
    if (game.trap_open)
        draw_layer(&IMG_ROOM_HATCH_GLOW, 0);
    draw_layer(&IMG_ROOM_RUG, game.rug_moved ? AT_RUG_OPEN.x - AT_RUG_CLOSED.x : 0);
    if (!game.door_open)
        draw_layer(&IMG_ROOM_DOOR, 0);
    draw_in_room(&ANIM_BULBS, now, AT_SIGN_PICTURE);
    draw_in_room(&ANIM_MONITOR_CODE, now, AT_MONITOR_SCREEN);
    draw_in_room(&ANIM_MONITOR_CURSOR, now, AT_MONITOR_CURSOR_PICTURE);
    draw_in_room(&ANIM_LANTERN, now, AT_LANTERN1_PICTURE);
    draw_in_room(&ANIM_LANTERN, now + 0.37f, AT_LANTERN2_PICTURE);
    draw_in_room(&ANIM_STUCK_PIXEL, now, AT_STUCK_PIXEL_PICTURE);
    draw_in_room(&ANIM_DAGO_SCREEN, now, AT_DAGO_SCREEN);
    draw_in_room(game.built ? &ANIM_KARTONES_BUILT : &ANIM_KARTONES_SCREEN, now, AT_KARTONES_SCREEN);
    draw_in_room(&ANIM_GAME_BOY_SCREEN, now, AT_GAME_BOY_SCREEN);
    draw_in_room(&ANIM_GB_SCREEN, now, AT_GB_SCREEN);
    draw_in_room(&ANIM_LED, now, AT_GB_LIGHT);
    draw_in_room(&ANIM_TV_SCREEN, now, AT_TV_SCREEN);
    draw_in_room(&ANIM_TV_BAR, now, AT_TV_SCREEN);
    if (game.door_open) {
        draw_in_room(&ANIM_FIREFLY1, now, AT_FIREFLY1);
        if (game.tin == TIN_ON_SILL || has(TIN))   /* until the tin catches one */
            draw_in_room(&ANIM_FIREFLY2, now, AT_FIREFLY2);
    }
    if (game.mug == MUG_ON_DESK)
        draw_image(&IMG_MUG_ICE, AT_MUG_PICTURE);
    if (game.mug == MUG_ON_LAPTOP)
        draw_image(&IMG_MUG, AT_MUG_PICTURE_LAPTOP);
    if (game.pen == PEN_ON_BOARD)
        draw_image(&IMG_PEN, AT_PEN_PICTURE);
    if (game.tin == TIN_ON_SILL)
        draw_image(&IMG_TIN, AT_TIN_PICTURE);
    if (game.caught)
        draw_image(&IMG_CAUGHT, AT_CAUGHT_PICTURE);
    if (game.trap_open) {
        draw_layer(&IMG_ROOM_LID, 0);
        draw_layer(&IMG_ROOM_HATCH, 0);
    }

    /* the characters: the monkeys sit behind the floor; the crab and the courier walk on the floor */
    draw_actor(&samu);
    draw_actor(&dago);
    draw_actor(&kartones);
    draw_actor(&lobo);
    if (!hungry(LOBO))
        draw_image(&IMG_LOBO_BANANA, AT_PEEL);
    draw_actor(&gopher);
    if (crab.y <= courier.y) {
        draw_actor(&crab);
        draw_actor(&courier);
    } else {
        draw_actor(&courier);
        draw_actor(&crab);
    }

    /* in front of everybody */
    if (game.trap_open) {
        draw_once(&ANIM_TRAP_LIGHT, trap_opened_at, AT_TRAP_LIGHT);
        draw_in_room(&ANIM_TRAP_DUST, now, AT_DUST);
    }
    if (lamp_thrown_at >= 0 && !anim_over(&ANIM_LAMP_THROW, now - lamp_thrown_at))
        draw_in_room(&ANIM_LAMP_THROW, now - lamp_thrown_at, AT_LAMP_THROW_PICTURE);
    draw_layer(&IMG_ROOM_FORE, 0);
}

void update_room(float seconds)
{
    update_crab(seconds);
}
