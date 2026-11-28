/* The art of the game: the PNG files in assets/art, with the frames of a picture side by side.
   An animation is a run of frames and the milliseconds of each frame. */

#define IMAGE_COUNT 80
extern Image *IMAGES[IMAGE_COUNT];

extern Image IMG_ARROW_DOWN;
extern const Anim ANIM_ARROW_DOWN_REST;
extern const Anim ANIM_ARROW_DOWN_HOT;
extern const Anim ANIM_ARROW_DOWN_OFF;

extern Image IMG_ARROW_UP;
extern const Anim ANIM_ARROW_UP_REST;
extern const Anim ANIM_ARROW_UP_HOT;
extern const Anim ANIM_ARROW_UP_OFF;

extern Image IMG_BUTTON_BACK;
extern const Anim ANIM_BUTTON_BACK_REST;
extern const Anim ANIM_BUTTON_BACK_HOT;

extern Image IMG_BUTTON_PLAY;
extern const Anim ANIM_BUTTON_PLAY_REST;
extern const Anim ANIM_BUTTON_PLAY_HOT;

extern Image IMG_CART;

extern Image IMG_CURSOR;

extern Image IMG_CURSOR_HOT;

extern Image IMG_DOT;
extern const Anim ANIM_DOT_OFF;
extern const Anim ANIM_DOT_ON;

extern Image IMG_HANDHELD;
#define HANDHELD_SCREEN ((Rect){ 16, 18, 160, 144 })
#define HANDHELD_PLAY ((Rect){ 196, 150, 118, 18 })
#define HANDHELD_BACK ((Rect){ 196, 174, 118, 16 })
#define HANDHELD_DOTS ((Point){ 96, 180 })
#define HANDHELD_TITLE ((Rect){ 196, 12, 118, 10 })
#define HANDHELD_WORDS ((Rect){ 196, 30, 118, 116 })
#define HANDHELD_KEYS ((Rect){ 196, 112, 118, 36 })

extern Image IMG_ITEMS;
extern const Anim ANIM_ITEMS_BANANAS;
extern const Anim ANIM_ITEMS_SLIP;
extern const Anim ANIM_ITEMS_PEN;
extern const Anim ANIM_ITEMS_MUG;
extern const Anim ANIM_ITEMS_TIN;
extern const Anim ANIM_ITEMS_TIN_FLY;
extern const Anim ANIM_ITEMS_PEELED;
extern const Anim ANIM_ITEMS_LAMP;
extern const Anim ANIM_ITEMS_CARD;
extern const Anim ANIM_ITEMS_GUIDE;
extern const Anim ANIM_ITEMS_CUP;
extern const Anim ANIM_ITEMS_PLASTIC;
extern const Anim ANIM_ITEMS_SLIPS;
extern const Anim ANIM_ITEMS_BUNCH;

extern Image IMG_LIST_BOX;
#define LIST_BOX_BOX ((Rect){ 0, 0, 312, 30 })

extern Image IMG_LOGO;

extern Image IMG_MENU;

extern Image IMG_MENU_BOX;

extern Image IMG_MONKEY;

extern Image IMG_NOTE;

extern Image IMG_NOTE_OFF;

extern Image IMG_NOTE_BOX;
#define NOTE_BOX_BOX ((Rect){ 0, 0, 12, 14 })

extern Image IMG_PANEL;
extern const Anim ANIM_PANEL_VERBS;
extern const Anim ANIM_PANEL_BARE;
#define PANEL_ANSWERS_DOWN ((Rect){ 2, 43, 12, 10 })
#define PANEL_ANSWERS_UP ((Rect){ 2, 3, 12, 10 })
#define PANEL_ANSWER5 ((Rect){ 16, 43, 302, 10 })
#define PANEL_ANSWER4 ((Rect){ 16, 33, 302, 10 })
#define PANEL_ANSWER3 ((Rect){ 16, 23, 302, 10 })
#define PANEL_ANSWER2 ((Rect){ 16, 13, 302, 10 })
#define PANEL_ANSWER1 ((Rect){ 16, 3, 302, 10 })
#define PANEL_SENTENCE ((Rect){ 0, 1, 320, 10 })
#define PANEL_VERB9 ((Rect){ 115, 38, 50, 14 })
#define PANEL_VERB8 ((Rect){ 55, 38, 60, 14 })
#define PANEL_VERB7 ((Rect){ 3, 38, 52, 14 })
#define PANEL_VERB6 ((Rect){ 115, 24, 50, 14 })
#define PANEL_VERB5 ((Rect){ 55, 24, 60, 14 })
#define PANEL_VERB4 ((Rect){ 3, 24, 52, 14 })
#define PANEL_VERB3 ((Rect){ 115, 10, 50, 14 })
#define PANEL_VERB2 ((Rect){ 55, 10, 60, 14 })
#define PANEL_VERB1 ((Rect){ 3, 10, 52, 14 })
#define PANEL_SLOT8 ((Rect){ 279, 33, 35, 20 })
#define PANEL_SLOT7 ((Rect){ 242, 33, 35, 20 })
#define PANEL_SLOT6 ((Rect){ 205, 33, 35, 20 })
#define PANEL_SLOT5 ((Rect){ 168, 33, 35, 20 })
#define PANEL_SLOT4 ((Rect){ 279, 11, 35, 20 })
#define PANEL_SLOT3 ((Rect){ 242, 11, 35, 20 })
#define PANEL_SLOT2 ((Rect){ 205, 11, 35, 20 })
#define PANEL_SLOT1 ((Rect){ 168, 11, 35, 20 })

extern Image IMG_QUESTION;

extern Image IMG_SLOT;
extern const Anim ANIM_SLOT_REST;
extern const Anim ANIM_SLOT_HOT;

extern Image IMG_STAR;

extern Image IMG_TALK;

extern Image IMG_TALK_OFF;

extern Image IMG_THE_END;

extern Image IMG_TICK;
extern const Anim ANIM_TICK_TODO;
extern const Anim ANIM_TICK_DONE;

extern Image IMG_TROPHY;

extern Image IMG_GRIMGATE;
extern const Anim ANIM_GRIMGATE;

extern Image IMG_GRIMFISH;
extern const Anim ANIM_GRIMFISH;

extern Image IMG_BULBS;
extern const Anim ANIM_BULBS;

extern Image IMG_CAUGHT;

extern Image IMG_CRAB;
extern const Anim ANIM_CRAB_SIDE;
extern const Anim ANIM_CRAB_SIDE_WALK;
extern const Anim ANIM_CRAB_SIDE_WAIT;
#define CRAB_BESIDE ((Point){ 24, 33 })
#define CRAB_STRIDE ((Rect){ 0, 0, 5, 1 })
#define CRAB_FEET ((Point){ 8, 31 })
#define CRAB_BODY ((Rect){ 0, 12, 18, 19 })

extern Image IMG_CRAB_LIT;
extern const Anim ANIM_CRAB_LIT_SIDE;
extern const Anim ANIM_CRAB_LIT_SIDE_WALK;
extern const Anim ANIM_CRAB_LIT_SIDE_WAIT;
#define CRAB_LIT_BESIDE ((Point){ 24, 33 })
#define CRAB_LIT_STRIDE ((Rect){ 0, 0, 5, 1 })
#define CRAB_LIT_FEET ((Point){ 8, 31 })
#define CRAB_LIT_BODY ((Rect){ 0, 12, 18, 19 })

extern Image IMG_DAGO_SCREEN;
extern const Anim ANIM_DAGO_SCREEN;

extern Image IMG_DOOR_STARS;
extern const Anim ANIM_DOOR_STARS_DOOR_STAR1;
extern const Anim ANIM_DOOR_STARS_DOOR_STAR2;
extern const Anim ANIM_DOOR_STARS_DOOR_STAR3;
extern const Anim ANIM_DOOR_STARS_DOOR_STAR4;

extern Image IMG_FIREFLY1;
extern const Anim ANIM_FIREFLY1;

extern Image IMG_FIREFLY2;
extern const Anim ANIM_FIREFLY2;

extern Image IMG_FISH_JUMP;
extern const Anim ANIM_FISH_JUMP;

extern Image IMG_GAME_BOY_SCREEN;
extern const Anim ANIM_GAME_BOY_SCREEN;

extern Image IMG_GB_SCREEN;
extern const Anim ANIM_GB_SCREEN;

extern Image IMG_GLINTS;
extern const Anim ANIM_GLINTS;

extern Image IMG_KARTONES_BUILT;
extern const Anim ANIM_KARTONES_BUILT;

extern Image IMG_KARTONES_SCREEN;
extern const Anim ANIM_KARTONES_SCREEN;

extern Image IMG_LAMP_THROW;
extern const Anim ANIM_LAMP_THROW;

extern Image IMG_LANTERN;
extern const Anim ANIM_LANTERN;

extern Image IMG_LED;
extern const Anim ANIM_LED;

extern Image IMG_LIGHTHOUSE_BEAM;
extern const Anim ANIM_LIGHTHOUSE_BEAM;

extern Image IMG_LOBO_BANANA;

extern Image IMG_MONITOR_CODE;
extern const Anim ANIM_MONITOR_CODE;

extern Image IMG_MONITOR_CURSOR;
extern const Anim ANIM_MONITOR_CURSOR;

extern Image IMG_MUG;

extern Image IMG_MUG_ICE;

extern Image IMG_PEN;

extern Image IMG_STARS;
extern const Anim ANIM_STARS_STAR1;
extern const Anim ANIM_STARS_STAR2;
extern const Anim ANIM_STARS_STAR3;
extern const Anim ANIM_STARS_STAR4;
extern const Anim ANIM_STARS_STAR5;
extern const Anim ANIM_STARS_STAR6;
extern const Anim ANIM_STARS_STAR7;

extern Image IMG_STUCK_PIXEL;
extern const Anim ANIM_STUCK_PIXEL;

extern Image IMG_TIN;

extern Image IMG_TRAP_DUST;
extern const Anim ANIM_TRAP_DUST;

extern Image IMG_TRAP_LIGHT;
extern const Anim ANIM_TRAP_LIGHT;

extern Image IMG_TV_BAR;
extern const Anim ANIM_TV_BAR;

extern Image IMG_TV_SCREEN;
extern const Anim ANIM_TV_SCREEN;

extern Image IMG_SHADOW;

extern Image IMG_SHADOW_SMALL;

extern Image IMG_COURIER;
extern const Anim ANIM_COURIER_FRONT;
extern const Anim ANIM_COURIER_FRONT_TALK;
extern const Anim ANIM_COURIER_FRONT_FIDGET3;
extern const Anim ANIM_COURIER_BACK;
extern const Anim ANIM_COURIER_SIDE;
extern const Anim ANIM_COURIER_SIDE_TALK;
extern const Anim ANIM_COURIER_SIDE_WALK;
#define COURIER_REACH ((Rect){ 0, 2, 41, 34 })
#define COURIER_BODY ((Rect){ 0, 0, 41, 60 })
#define COURIER_FEET ((Point){ 20, 60 })
#define COURIER_STRIDE ((Rect){ 0, 0, 46, 1 })

extern Image IMG_SAMU;
extern const Anim ANIM_SAMU_IDLE;
extern const Anim ANIM_SAMU_IDLE_TALK;
extern const Anim ANIM_SAMU_IDLE_EAT;
#define SAMU_BODY ((Rect){ 0, 0, 27, 30 })
#define SAMU_FEET ((Point){ 13, 30 })

extern Image IMG_DAGO;
extern const Anim ANIM_DAGO_IDLE;
extern const Anim ANIM_DAGO_IDLE_TALK;
extern const Anim ANIM_DAGO_IDLE_EAT;
#define DAGO_BODY ((Rect){ 10, 23, 24, 31 })
#define DAGO_FEET ((Point){ 22, 54 })

extern Image IMG_KARTONES;
extern const Anim ANIM_KARTONES_IDLE;
extern const Anim ANIM_KARTONES_IDLE_TALK;
extern const Anim ANIM_KARTONES_IDLE_EAT;
#define KARTONES_BODY ((Rect){ 0, 0, 24, 31 })
#define KARTONES_FEET ((Point){ 12, 31 })

extern Image IMG_LOBO;
extern const Anim ANIM_LOBO_IDLE;
extern const Anim ANIM_LOBO_IDLE_TALK;
#define LOBO_BODY ((Rect){ 0, 0, 29, 31 })
#define LOBO_FEET ((Point){ 14, 31 })

extern Image IMG_GOPHER;
extern const Anim ANIM_GOPHER_IDLE;
#define GOPHER_BODY ((Rect){ 0, 0, 14, 16 })
#define GOPHER_FEET ((Point){ 7, 16 })

/* the room: 540 x 144 pixels, layers from back to front */
extern Image IMG_ROOM_SKY;
extern Image IMG_ROOM_MID;
extern Image IMG_ROOM_DOOR_SKY;
extern Image IMG_ROOM_DOOR_BRANCHES;
extern Image IMG_ROOM_BG;
extern Image IMG_ROOM_HATCH_GLOW;
extern Image IMG_ROOM_RUG;
extern Image IMG_ROOM_DOOR;
extern Image IMG_ROOM_LID;
extern Image IMG_ROOM_HATCH;
extern Image IMG_ROOM_FORE;

/* places in the room, in room pixels: a point, or an area */
#define AT_RUG_OPEN ((Point){ 367, 112 })
#define AT_RUG_CLOSED ((Point){ 283, 112 })
#define AT_PARALLAX_FROM ((Point){ 70, 0 })
#define AT_OVER_ACTORS ((Point){ 290, 143 })
#define AT_PEEL_DEPTH ((Point){ 353, 107 })
#define AT_LID_DEPTH ((Point){ 318, 114 })
#define AT_SIGN_PICTURE ((Point){ 181, 12 })
#define AT_MONITOR_CURSOR_PICTURE ((Point){ 78, 89 })
#define AT_LANTERN2_PICTURE ((Point){ 339, 9 })
#define AT_LANTERN1_PICTURE ((Point){ 157, 9 })
#define AT_STUCK_PIXEL_PICTURE ((Point){ 156, 61 })
#define AT_CAUGHT_PICTURE ((Point){ 246, 90 })
#define AT_FISH_JUMP_PICTURE ((Point){ 208, 34 })
#define AT_LAMP_THROW_PICTURE ((Point){ 171, 13 })
#define AT_TIN_PICTURE ((Point){ 233, 70 })
#define AT_PEN_PICTURE ((Point){ 118, 38 })
#define AT_MUG_PICTURE ((Point){ 135, 97 })
#define AT_MUG_PICTURE_LAPTOP ((Point){ 406, 75 })
#define AT_DOOR_STAND ((Point){ 46, 109 })
#define AT_KEYPAD_STAND ((Point){ 292, 124 })
#define AT_RUG_STAND ((Point){ 270, 124 })
#define AT_RUG_STAND_MOVED ((Point){ 357, 124 })
#define AT_TRAPDOOR_STAND ((Point){ 292, 124 })
#define AT_GB_STAND ((Point){ 380, 110 })
#define AT_TV_STAND ((Point){ 278, 114 })
#define AT_SHELF_STAND ((Point){ 140, 113 })
#define AT_POSTER3_STAND ((Point){ 172, 111 })
#define AT_POSTER2_STAND ((Point){ 156, 111 })
#define AT_POSTER1_STAND ((Point){ 138, 111 })
#define AT_MONITOR_STAND ((Point){ 56, 116 })
#define AT_BOARD_STAND ((Point){ 142, 113 })
#define AT_SIGN_STAND ((Point){ 230, 109 })
#define AT_DOOR_SIGN_STAND ((Point){ 46, 109 })
#define AT_HANGING_BANANAS_STAND ((Point){ 150, 110 })
#define AT_LANTERN2_STAND ((Point){ 348, 112 })
#define AT_LANTERN_STAND ((Point){ 166, 110 })
#define AT_PIXEL_STAND ((Point){ 158, 110 })
#define AT_CARTRIDGES_STAND ((Point){ 388, 118 })
#define AT_CONSOLES_STAND ((Point){ 288, 118 })
#define AT_SKETCHES_STAND ((Point){ 322, 120 })
#define AT_LOBO_STAND ((Point){ 310, 120 })
#define AT_GOPHER_STAND ((Point){ 442, 124 })
#define AT_CRATE_STAND ((Point){ 398, 118 })
#define AT_ROPE_STAND ((Point){ 400, 118 })
#define AT_MAP_STAND ((Point){ 444, 122 })
#define AT_GAME_BOY_STAND ((Point){ 428, 130 })
#define AT_LAPTOP_STAND ((Point){ 398, 118 })
#define AT_KARTONES_STAND ((Point){ 398, 118 })
#define AT_WINDOW_STAND ((Point){ 176, 112 })
#define AT_DAGO_LAPTOP_STAND ((Point){ 194, 112 })
#define AT_BUCKET_STAND ((Point){ 226, 114 })
#define AT_MOON_STAND ((Point){ 226, 109 })
#define AT_LIGHTHOUSE_STAND ((Point){ 176, 112 })
#define AT_FIREFLIES_STAND ((Point){ 62, 112 })
#define AT_TIN_STAND ((Point){ 214, 112 })
#define AT_DAGO_STAND ((Point){ 228, 114 })
#define AT_PEN_STAND ((Point){ 142, 113 })
#define AT_MUG_STAND ((Point){ 156, 114 })
#define AT_MUG_STAND_LAPTOP ((Point){ 398, 118 })
#define AT_DUCK_STAND ((Point){ 56, 116 })
#define AT_SAMU_STAND ((Point){ 150, 113 })
#define AT_LOBO_FEET ((Point){ 348, 107 })
#define AT_GOPHER_FEET ((Point){ 464, 109 })
#define AT_KARTONES_FEET ((Point){ 435, 89 })
#define AT_DAGO_FEET ((Point){ 262, 84 })
#define AT_DUCK_TEXT ((Point){ 87, 62 })
#define AT_SAMU_FEET ((Point){ 120, 108 })
#define AT_COURIER_BELOW_TEXT ((Point){ 326, 114 })
#define AT_VOICE_BELOW_TEXT ((Point){ 330, 118 })
#define AT_LADDER_BOTTOM ((Point){ 321, 191 })
#define AT_LADDER_CLIP ((Point){ 321, 129 })
#define AT_LADDER_TOP ((Point){ 321, 126 })
#define AT_COURIER_DELIVERY ((Point){ 58, 118 })
#define AT_COURIER_START ((Point){ 46, 104 })
#define AT_DOOR_STAR4 ((Point){ 34, 49 })
#define AT_DOOR_STAR3 ((Point){ 45, 34 })
#define AT_DOOR_STAR2 ((Point){ 51, 46 })
#define AT_DOOR_STAR1 ((Point){ 38, 39 })
#define AT_CRAB_RIGHT ((Point){ 462, 112 })
#define AT_CRAB_STOP2 ((Point){ 318, 112 })
#define AT_CRAB_STOP1 ((Point){ 171, 112 })
#define AT_CRAB_LEFT ((Point){ 18, 112 })
#define AT_GB_LIGHT ((Point){ 357, 30 })
#define AT_PEEL ((Point){ 353, 101 })
#define AREA_MUG_ON_LAPTOP ((Rect){ 405, 74, 8, 7 })
#define AREA_RUG_ASIDE ((Rect){ 367, 112, 94, 20 })
#define AT_GLINTS ((Point){ 215, 63 })
#define AT_STAR7 ((Point){ 214, 52 })
#define AT_STAR6 ((Point){ 201, 47 })
#define AT_STAR5 ((Point){ 231, 48 })
#define AT_STAR4 ((Point){ 246, 41 })
#define AT_STAR3 ((Point){ 238, 29 })
#define AT_STAR2 ((Point){ 210, 31 })
#define AT_STAR1 ((Point){ 193, 34 })
#define AREA_KEYPAD ((Rect){ 309, 122, 11, 8 })
#define AREA_TRAPDOOR ((Rect){ 296, 113, 64, 18 })
#define AREA_RUG ((Rect){ 283, 112, 94, 20 })
#define AREA_CARTRIDGES ((Rect){ 363, 94, 10, 13 })
#define AREA_CONSOLES ((Rect){ 302, 94, 30, 13 })
#define AREA_SKETCHES ((Rect){ 341, 29, 14, 33 })
#define AREA_ROPE ((Rect){ 412, 43, 13, 15 })
#define AREA_MAP ((Rect){ 428, 34, 28, 26 })
#define AT_DAGO_SCREEN ((Point){ 211, 65 })
#define AREA_DAGO_LAPTOP ((Rect){ 207, 63, 19, 13 })
#define AT_KARTONES_SCREEN ((Point){ 413, 70 })
#define AREA_KARTONES_LAPTOP ((Rect){ 410, 68, 16, 12 })
#define AT_GAME_BOY_SCREEN ((Point){ 448, 77 })
#define AREA_GAME_BOY ((Rect){ 445, 73, 12, 30 })
#define AREA_CRATE ((Rect){ 410, 80, 32, 23 })
#define AT_GB_SCREEN ((Point){ 360, 24 })
#define AREA_GB ((Rect){ 356, 18, 49, 84 })
#define AT_TV_SCREEN ((Point){ 293, 43 })
#define AREA_TV ((Rect){ 290, 26, 50, 77 })
#define AREA_BUCKET ((Rect){ 244, 93, 10, 10 })
#define AREA_LIGHTHOUSE_LAMP ((Rect){ 198, 34, 6, 5 })
#define AREA_LIGHTHOUSE ((Rect){ 194, 29, 14, 30 })
#define AREA_MOON ((Rect){ 219, 33, 15, 15 })
#define AREA_WINDOW ((Rect){ 187, 29, 86, 46 })
#define AREA_SIGN ((Rect){ 181, 12, 98, 17 })
#define AREA_LANTERN2 ((Rect){ 344, 14, 9, 11 })
#define AREA_LANTERN1 ((Rect){ 162, 14, 9, 11 })
#define AREA_BANANAS ((Rect){ 145, 9, 10, 11 })
#define AREA_TIN ((Rect){ 232, 69, 7, 6 })
#define AREA_PEN ((Rect){ 117, 37, 8, 7 })
#define AREA_SHELF ((Rect){ 144, 60, 34, 41 })
#define AREA_POSTER3 ((Rect){ 166, 27, 15, 22 })
#define AREA_POSTER2 ((Rect){ 148, 30, 16, 22 })
#define AREA_POSTER1 ((Rect){ 130, 27, 16, 22 })
#define AREA_PIXEL ((Rect){ 154, 59, 5, 5 })
#define AREA_DUCK ((Rect){ 82, 62, 10, 9 })
#define AREA_MUG ((Rect){ 135, 98, 6, 5 })
#define AT_MONITOR_SCREEN ((Point){ 75, 73 })
#define AREA_MONITOR ((Rect){ 66, 70, 35, 32 })
#define AREA_BOARD ((Rect){ 80, 19, 46, 28 })
#define AREA_DOOR_SIGN ((Rect){ 29, 12, 34, 15 })
#define AREA_DOOR ((Rect){ 30, 34, 30, 66 })
#define AREA_FLOOR ((Rect){ 28, 108, 437, 32 })
#define AT_BEAM_REACH ((Point){ 187, 29 })
#define AT_FIREFLY1 ((Point){ 36, 75 })
#define AT_FIREFLY2 ((Point){ 43, 80 })
#define AT_DUST ((Point){ 308, 28 })
#define AT_TRAP_LIGHT ((Point){ 290, 12 })
#define AREA_ROOM ((Rect){ 0, 0, 480, 144 })

/* the colours of the text: 0xAARRGGBB */
#define INK_SHADOW 0xff20123fu
#define INK_DIM 0xff4b2a8cu
#define INK_OUTLINE 0xff110d1cu
#define INK_PLAIN 0xfff6f4e6u
#define INK_SAID 0xffb698ecu
#define INK_PICKED 0xfff6f4e6u
#define INK_HOT 0xfffbe46au
#define INK_VERB 0xff3cae94u

/* the four colours of each look of Lobo's consoles, from dark to light */
#define LOOK_DMG { 0xff0f380fu, 0xff306230u, 0xff8bac0fu, 0xff9bbc0fu }
#define LOOK_VBOY { 0xff050000u, 0xff610000u, 0xffb80303u, 0xffff140fu }
#define LOOK_CGA { 0xff030305u, 0xffff54ffu, 0xff54ffffu, 0xffffffffu }
#define LOOK_AMBER { 0xff0d0600u, 0xff6b4500u, 0xffc78205u, 0xffffb814u }

/* the font: assets/art/font.png. A line is 9 pixels high. Code 127 is the middle dot. */
#define FONT_LINE 9
extern Image IMG_FONT;
extern const Glyph FONT[128];
