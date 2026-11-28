/* minimonos: Comomonos, a tiny point and click adventure, in plain C and SDL3.
   engine/ runs any game of this kind; game/ is Comomonos, one file per section of the writer's script. Every
   scene is a plain function: say() returns when the line is over. */

#include <SDL3/SDL.h>
#include <stdbool.h>

#define SCREEN_W 320
#define SCREEN_H 200
#define VIEW_H 144          /* the room shows in the top 144 rows, the panel below */
#define ROOM_W 480

typedef struct { int x, y; } Point;
typedef struct { int x, y, w, h; } Rect;

/* A picture: frames of frame_w x frame_h pixels, side by side in assets/art/<file>. */
typedef struct { const char *file; int frame_w, frame_h; SDL_Surface *pixels; } Image;
/* An animation: count frames from first, each shown for ms milliseconds. */
typedef struct { Image *image; int first, count, ms; } Anim;
typedef struct { short x, y, w, h, dx, dy, advance; } Glyph;

#include "art.h"

typedef enum { NO_VERB, GIVE, PICK_UP, USE, OPEN, LOOK_AT, PUSH, CLOSE, TALK_TO, PULL, WALK_TO } Verb;
typedef enum { FRONT, BACK, LEFT, RIGHT } Facing;

/* Everything that can be clicked, carried or heard. */
typedef enum {
    NOTHING,
    /* the characters */
    COURIER, SAMU, DAGO, KARTONES, LOBO, GOPHER, CRAB,
    /* the voices without a body */
    NARRATOR, VOICE_BELOW, COURIER_BELOW,
    /* the room */
    DOOR, CARVING, FIREFLIES, BOARD, PIXEL, LANTERN1, LANTERN2, HANGING_BANANAS, SIGN, MONITOR, POSTER1, POSTER2,
    POSTER3, SHELF, DUCK, WINDOW, MOON, LIGHTHOUSE, DAGO_LAPTOP, BUCKET, TELEVISION, GIANT_GAME_BOY, SKETCHES,
    CONSOLES, CARTRIDGES, LAPTOP, GAME_BOY, MAP, ROPE, CRATE, TRAPDOOR, RUG, KEYPAD,
    /* in the room or in the inventory */
    MUG, PEN, TIN,
    /* only in the inventory */
    BANANAS, SLIP, PEELED_BANANA, TIN_WITH_FIREFLY, LAMP, CARD, GUIDE, TROPHY,
    THING_COUNT
} ThingId;

typedef struct {
    const Anim *front, *front_talk, *side, *side_talk, *walk, *back;   /* NULL: the actor has no such pose */
    Point feet;                 /* the point of a frame that stands on (x, y) */
    Rect body;                  /* the clickable part of a frame */
    int head;                   /* the lines of the actor end this many pixels above the feet */
    Image *shadow;
    float x, y;                 /* the feet, in room pixels */
    float speed;                /* pixels per second */
    Facing facing;
    bool visible, walking, talking;
    float to_x, to_y;
    const Anim *acting;         /* a one-off animation, such as eating, for acting_left seconds */
    float acting_left;
} Actor;

/* A handler answers an action on a thing: Look at, or Use [with] on the thing. It returns false when it has no
   special answer, and the fallback lines play. */
typedef bool (*Handler)(Verb verb, ThingId with);

typedef struct {
    const char *name;
    Rect area;                  /* where a click finds the thing, in room pixels; empty: not in the room */
    Point stand;                /* where the courier stands to deal with the thing; {0, 0}: where the courier is */
    Facing facing;              /* where the courier faces there */
    Verb usual;                 /* the verb of a plain click; NO_VERB: Look at */
    Handler act;
    const Anim *icon;           /* the picture in the inventory */
    Actor *actor;               /* the body of a character */
    Point speaks_at;            /* the bottom of the lines of a speaker without a body; {0, 0}: the top */
    Uint32 colour;              /* the colour of the lines */
    const char *voice;          /* the voice clips are assets/voice/<voice>-<hash of the line>.wav */
} Thing;

extern Thing things[THING_COUNT];

typedef enum { HUNGRY, FED, SIGNED } MonkeyState;
typedef enum { MUG_ON_DESK, MUG_IN_POCKET, MUG_ON_LAPTOP } MugPlace;
typedef enum { PEN_ON_BOARD, PEN_DRY, PEN_INKED } PenState;
typedef enum { TIN_ON_SILL, TIN_TAKEN } TinPlace;
typedef enum { NOT_PEELED, PEELED, EATEN } PeeledState;
typedef enum { GUIDE_HIDDEN, GUIDE_UNREAD, GUIDE_READ } GuideState;
typedef enum { NO_TROPHY, PLASTIC_TROPHY, GOLDEN_TROPHY } TrophyKind;

/* Everything that a save holds. */
typedef struct {
    ThingId inventory[8];
    int carried;
    float courier_x, courier_y;
    Facing courier_facing;
    struct { Uint32 key; int said; } turns[48];   /* say_in_turn(): the lists of lines, by a hash of the first */
    Uint32 asked[48];                             /* the questions asked, by a hash of the text */
    int questions;
    int look;                   /* 0: the game's colours; 1 to 4: the looks of Lobo's consoles */

    MonkeyState monkey[THING_COUNT];    /* by monkey: game.monkey[SAMU] */
    bool met[THING_COUNT], greeted[THING_COUNT];
    MugPlace mug;
    PenState pen;
    TinPlace tin;
    PeeledState peeled;
    GuideState guide;
    TrophyKind trophy;
    bool door_open, bug_fixed, built, told_hot, asked_pen, tried_ice, lobo_asked, lamp_taken, lighthouse_lit,
         caught, saw_map, rug_moved, trap_open, ended, crab_due;
    int duck_talks, guide_tries, moon_pokes;
    bool played_grimgate, played_grimfish;
    bool secret_duck, secret_pixel, secret_moon, secret_lamp, secret_supongo, secret_trapdoor, secret_guide,
         secret_screens;
    bool seen_look[5];
    int mood;                   /* 0 indifferent, 1 curious, 2 hooked, 3 superfan */
} Game;

extern Game game;

typedef enum {
    SOUND_CLICK, SOUND_CRAB, SOUND_DISCOVER, SOUND_DOOR, SOUND_FANFARE, SOUND_CONSOLE, SOUND_MUNCH, SOUND_NOPE,
    SOUND_PICK, SOUND_QUACK, SOUND_RUG, SOUND_SPLASH, SOUND_STEP, SOUND_THROW, SOUND_THUMP, SOUND_COUNT
} Sound;

typedef struct {
    int x, y;                   /* the pointer, in screen pixels */
    bool left, right;           /* a click in this frame; whoever acts on a click sets it back to false */
    bool skip, escape, key;     /* space or '.', Escape, any key */
} Input;

extern Input input;
extern float now;               /* seconds since the start: the clock of the animations */
extern float frame_seconds;     /* the time since the last frame */
extern int camera;              /* the room pixel at the left edge of the screen */
extern ThingId current_target;  /* the thing of the action that runs */
extern Uint32 screen[SCREEN_H][SCREEN_W];

/* engine/main.c */
const char *asset_path(const char *name);
void show_frame(void);          /* shows the screen, waits for the next frame and reads the input */
void toggle_fullscreen(void);

/* engine/draw.c */
void load_art(void);
void draw_frame(const Image *image, int frame, int x, int y, bool flip);
void draw_anim(const Anim *anim, float t, int x, int y, bool flip);
void draw_in_room(const Anim *anim, float t, Point at);
bool anim_over(const Anim *anim, float t);
void draw_box(const Image *image, int x, int y, int w, int h, int left, int right, int top, int bottom);
void shade(int x, int y, int w, int h, Uint32 colour, int alpha);
int text_width(const char *text);
void draw_text(const char *text, int x, int y, Uint32 colour);
void draw_text_outlined(const char *text, int x, int y, Uint32 colour);
void draw_text_centred(const char *text, int y, Uint32 colour, bool outlined);
int wrap_text(const char *text, int width, char lines[][160], int most);
void apply_look(int look, Uint32 pixels[SCREEN_H][SCREEN_W]);
bool inside(Rect r, int x, int y);

/* engine/sound.c */
void start_sound(void);
void play_sound(Sound sound);
float play_voice(const char *voice, const char *text);   /* the length of the clip in seconds, or 0 */
void stop_voice(void);
void update_music(void);
extern bool music_on, voices_on;

/* engine/actor.c */
void update_actor(Actor *actor, float seconds);
void draw_actor(const Actor *actor);
Rect actor_body(const Actor *actor);

/* engine/play.c: the scenes */
void say(ThingId who, const char *text);
void mutter(ThingId who, const char *text);
void say_in_turn(ThingId who, const char *const lines[]);   /* lines end with NULL */
void wait(float seconds);
bool walk_to(ThingId who, Point to);                          /* false: the player clicked elsewhere */
void act(ThingId who, const Anim *anim, float seconds);
void face(ThingId who, Facing facing);
void note(const char *text);
void take(ThingId item);
void drop(ThingId item);
bool has(ThingId item);
bool in_control(void);
int questions_asked(void);

/* A dialogue menu: the player picks one line, and choose() returns the id of the line. */
typedef struct { int count; struct { int id; const char *text; bool unsaid, question; } options[10]; } Menu;
void option(Menu *menu, int id, const char *text);      /* the courier says the line */
void unsaid(Menu *menu, int id, const char *text);      /* the scene of the line starts with the same words */
void question(Menu *menu, int id, const char *text);    /* the courier says the line, and it counts towards the mood */
int choose(Menu *menu);

/* engine/play.c: the game loop */
void play(void);
void new_game(void);
bool save_exists(void);
bool load_game(void);
void save_game(void);
Uint32 hash_text(const char *text);
void draw_corner_buttons(void);
int corner_at(int x, int y);    /* 0 menu, 1 music, 2 voices, -1 none */
void press_corner(int corner);
void draw_cursor(bool hot);

/* engine/screens.c */
typedef struct { const char *title; Uint32 colour; const char *tagline, *facts[3]; Image *shots; const char *url; } Closeup;
typedef struct { const char *name, *heading; Image *icon; int count, total; } Counter;   /* total 0: no count */
typedef struct { bool done; const char *text; } Row;
void title_screen(void);
int menu_screen(bool playing);  /* returns MENU_RESUME, MENU_NEW_GAME or MENU_QUIT */
enum { MENU_RESUME, MENU_NEW_GAME, MENU_QUIT };
void list_screen(int counter);
void closeup(const Closeup *closeup);
void credits(void);
void crash(void);               /* never returns */

/* The game answers these. */
void reset_game(void);                          /* game/room.c: the state of a new game */
void refresh_room(void);                        /* game/room.c: the names and areas of the things, from the state */
void draw_room(void);                           /* game/room.c */
void update_room(float seconds);                /* game/room.c: the crab's rounds */
void opening(void);                             /* game/opening.c */
bool idle_scene(void);                          /* game/mood.c: a mood change or the trophy, when the player has control */
void fallback(Verb verb, ThingId target, ThingId item);     /* game/fallback.c */
Counter counter(int index);                     /* game/lists.c: the four counters of the top bar, from the left */
int list_rows(int index, Row rows[]);           /* game/lists.c */
int monkeys_met(void);                          /* game/lists.c */
int games_played(void);                         /* game/lists.c */
int secrets_found(void);                        /* game/lists.c */

/* ---------- the game, one file per section of the writer's script ---------- */

/* game/room.c */
extern float lamp_thrown_at, fish_jumped_at, trap_opened_at;   /* when the animation started; < 0: not showing */

/* game/signatures.c */
void meet(ThingId monkey);
void feed(ThingId monkey);
void ask_to_sign(ThingId monkey);
bool hungry(ThingId monkey);
bool has_signed(ThingId monkey);
int signatures(void);
int bananas_left(void);

/* game/samu.c */
bool act_samu(Verb verb, ThingId with);
bool act_duck(Verb verb, ThingId with);
bool act_mug(Verb verb, ThingId with);
bool act_pen(Verb verb, ThingId with);
void dip_pen(void);

/* game/dago.c */
bool act_dago(Verb verb, ThingId with);
bool act_tin(Verb verb, ThingId with);
bool act_fireflies(Verb verb, ThingId with);
bool act_tin_with_firefly(Verb verb, ThingId with);
bool act_crab(Verb verb, ThingId with);
bool act_lamp(Verb verb, ThingId with);
bool act_lighthouse(Verb verb, ThingId with);
bool act_moon(Verb verb, ThingId with);
bool act_bucket(Verb verb, ThingId with);
bool act_dago_laptop(Verb verb, ThingId with);
bool act_window(Verb verb, ThingId with);
void relight_lighthouse(void);
void update_crab(float seconds);

/* game/kartones.c */
bool act_kartones(Verb verb, ThingId with);
bool act_laptop(Verb verb, ThingId with);
bool act_game_boy(Verb verb, ThingId with);
bool act_map(Verb verb, ThingId with);
bool act_rope(Verb verb, ThingId with);
bool act_crate(Verb verb, ThingId with);
bool act_gopher(Verb verb, ThingId with);
void cool_laptop(void);
void try_build(void);

/* game/lobo.c */
bool act_lobo(Verb verb, ThingId with);
bool act_sketches(Verb verb, ThingId with);
bool act_consoles(Verb verb, ThingId with);
bool act_cartridges(Verb verb, ThingId with);

/* game/walls.c */
bool act_pixel(Verb verb, ThingId with);
bool act_lantern1(Verb verb, ThingId with);
bool act_lantern2(Verb verb, ThingId with);
bool act_hanging_bananas(Verb verb, ThingId with);
bool act_carving(Verb verb, ThingId with);
bool act_sign(Verb verb, ThingId with);
bool act_board(Verb verb, ThingId with);
bool act_monitor(Verb verb, ThingId with);
bool act_poster1(Verb verb, ThingId with);
bool act_poster2(Verb verb, ThingId with);
bool act_poster3(Verb verb, ThingId with);
bool act_shelf(Verb verb, ThingId with);

/* game/games.c */
bool act_giant_game_boy(Verb verb, ThingId with);
bool act_television(Verb verb, ThingId with);

/* game/trapdoor.c */
bool act_rug(Verb verb, ThingId with);
bool act_trapdoor(Verb verb, ThingId with);
bool act_keypad(Verb verb, ThingId with);
void try_keypad(void);

/* game/door.c */
bool act_door(Verb verb, ThingId with);

/* game/items.c */
bool act_bananas(Verb verb, ThingId with);
bool act_peeled_banana(Verb verb, ThingId with);
bool act_slip(Verb verb, ThingId with);
bool act_card(Verb verb, ThingId with);
bool act_guide(Verb verb, ThingId with);
bool act_trophy(Verb verb, ThingId with);

/* game/mood.c */
bool hooked(void);                              /* the courier is hooked or a superfan: the late lines */

/* game/trophy.c */
bool everything_done(void);
bool trophy_scene(void);

/* game/lists.c */
bool find_secret(bool *found, const char *text);    /* true the first time: the note "Secret: ..." */
