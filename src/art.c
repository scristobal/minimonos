#include "minimonos.h"

Image IMG_ARROW_DOWN = { "arrow-down.png", 12, 10 };
const Anim ANIM_ARROW_DOWN_REST = { &IMG_ARROW_DOWN, 0, 1, 100 };
const Anim ANIM_ARROW_DOWN_HOT = { &IMG_ARROW_DOWN, 1, 1, 100 };
const Anim ANIM_ARROW_DOWN_OFF = { &IMG_ARROW_DOWN, 2, 1, 100 };

Image IMG_ARROW_UP = { "arrow-up.png", 12, 10 };
const Anim ANIM_ARROW_UP_REST = { &IMG_ARROW_UP, 0, 1, 100 };
const Anim ANIM_ARROW_UP_HOT = { &IMG_ARROW_UP, 1, 1, 100 };
const Anim ANIM_ARROW_UP_OFF = { &IMG_ARROW_UP, 2, 1, 100 };

Image IMG_BUTTON_BACK = { "button-back.png", 118, 16 };
const Anim ANIM_BUTTON_BACK_REST = { &IMG_BUTTON_BACK, 0, 1, 100 };
const Anim ANIM_BUTTON_BACK_HOT = { &IMG_BUTTON_BACK, 1, 1, 100 };

Image IMG_BUTTON_PLAY = { "button-play.png", 118, 18 };
const Anim ANIM_BUTTON_PLAY_REST = { &IMG_BUTTON_PLAY, 0, 1, 100 };
const Anim ANIM_BUTTON_PLAY_HOT = { &IMG_BUTTON_PLAY, 1, 1, 100 };

Image IMG_CART = { "cart.png", 8, 8 };

Image IMG_CURSOR = { "cursor.png", 9, 9 };

Image IMG_CURSOR_HOT = { "cursor-hot.png", 9, 9 };

Image IMG_DOT = { "dot.png", 4, 4 };
const Anim ANIM_DOT_OFF = { &IMG_DOT, 0, 1, 100 };
const Anim ANIM_DOT_ON = { &IMG_DOT, 1, 1, 100 };

Image IMG_HANDHELD = { "handheld.png", 320, 200 };

Image IMG_ITEMS = { "items.png", 31, 18 };
const Anim ANIM_ITEMS_BANANAS = { &IMG_ITEMS, 0, 1, 500 };
const Anim ANIM_ITEMS_SLIP = { &IMG_ITEMS, 1, 1, 500 };
const Anim ANIM_ITEMS_PEN = { &IMG_ITEMS, 2, 1, 500 };
const Anim ANIM_ITEMS_MUG = { &IMG_ITEMS, 3, 1, 500 };
const Anim ANIM_ITEMS_TIN = { &IMG_ITEMS, 4, 1, 500 };
const Anim ANIM_ITEMS_TIN_FLY = { &IMG_ITEMS, 5, 1, 500 };
const Anim ANIM_ITEMS_PEELED = { &IMG_ITEMS, 6, 1, 500 };
const Anim ANIM_ITEMS_LAMP = { &IMG_ITEMS, 7, 1, 500 };
const Anim ANIM_ITEMS_CARD = { &IMG_ITEMS, 8, 1, 500 };
const Anim ANIM_ITEMS_GUIDE = { &IMG_ITEMS, 9, 1, 500 };
const Anim ANIM_ITEMS_CUP = { &IMG_ITEMS, 10, 1, 500 };
const Anim ANIM_ITEMS_PLASTIC = { &IMG_ITEMS, 11, 1, 500 };
const Anim ANIM_ITEMS_SLIPS = { &IMG_ITEMS, 12, 4, 500 };
const Anim ANIM_ITEMS_BUNCH = { &IMG_ITEMS, 16, 4, 500 };

Image IMG_LIST_BOX = { "list-box.png", 312, 30 };

Image IMG_LOGO = { "logo.png", 198, 34 };

Image IMG_MENU = { "menu.png", 9, 9 };

Image IMG_MENU_BOX = { "menu-box.png", 280, 120 };

Image IMG_MONKEY = { "monkey.png", 9, 8 };

Image IMG_NOTE = { "note.png", 9, 8 };

Image IMG_NOTE_OFF = { "note-off.png", 9, 8 };

Image IMG_NOTE_BOX = { "note-box.png", 12, 14 };

Image IMG_PANEL = { "panel.png", 320, 56 };
const Anim ANIM_PANEL_VERBS = { &IMG_PANEL, 0, 1, 100 };
const Anim ANIM_PANEL_BARE = { &IMG_PANEL, 1, 1, 100 };

Image IMG_QUESTION = { "question.png", 9, 8 };

Image IMG_SLOT = { "slot.png", 35, 20 };
const Anim ANIM_SLOT_REST = { &IMG_SLOT, 0, 1, 100 };
const Anim ANIM_SLOT_HOT = { &IMG_SLOT, 1, 1, 100 };

Image IMG_STAR = { "star.png", 9, 8 };

Image IMG_TALK = { "talk.png", 9, 7 };

Image IMG_TALK_OFF = { "talk-off.png", 9, 7 };

Image IMG_THE_END = { "the-end.png", 141, 34 };

Image IMG_TICK = { "tick.png", 7, 7 };
const Anim ANIM_TICK_TODO = { &IMG_TICK, 0, 1, 100 };
const Anim ANIM_TICK_DONE = { &IMG_TICK, 1, 1, 100 };

Image IMG_TROPHY = { "trophy.png", 9, 8 };

Image IMG_GRIMGATE = { "grimgate.png", 160, 144 };
const Anim ANIM_GRIMGATE = { &IMG_GRIMGATE, 0, 4, 4000 };

Image IMG_GRIMFISH = { "grimfish.png", 160, 144 };
const Anim ANIM_GRIMFISH = { &IMG_GRIMFISH, 0, 4, 5000 };

Image IMG_BULBS = { "bulbs.png", 98, 17 };
const Anim ANIM_BULBS = { &IMG_BULBS, 0, 4, 200 };

Image IMG_CAUGHT = { "caught.png", 6, 5 };

Image IMG_CRAB = { "crab.png", 18, 31 };
const Anim ANIM_CRAB_SIDE = { &IMG_CRAB, 0, 1, 500 };
const Anim ANIM_CRAB_SIDE_WALK = { &IMG_CRAB, 1, 2, 100 };
const Anim ANIM_CRAB_SIDE_WAIT = { &IMG_CRAB, 3, 1, 500 };

Image IMG_CRAB_LIT = { "crab-lit.png", 18, 31 };
const Anim ANIM_CRAB_LIT_SIDE = { &IMG_CRAB_LIT, 0, 1, 500 };
const Anim ANIM_CRAB_LIT_SIDE_WALK = { &IMG_CRAB_LIT, 1, 2, 100 };
const Anim ANIM_CRAB_LIT_SIDE_WAIT = { &IMG_CRAB_LIT, 3, 1, 500 };

Image IMG_DAGO_SCREEN = { "dago-screen.png", 11, 8 };
const Anim ANIM_DAGO_SCREEN = { &IMG_DAGO_SCREEN, 0, 28, 1000 };

Image IMG_DOOR_STARS = { "door-stars.png", 5, 5 };
const Anim ANIM_DOOR_STARS_DOOR_STAR1 = { &IMG_DOOR_STARS, 0, 6, 780 };
const Anim ANIM_DOOR_STARS_DOOR_STAR2 = { &IMG_DOOR_STARS, 6, 7, 660 };
const Anim ANIM_DOOR_STARS_DOOR_STAR3 = { &IMG_DOOR_STARS, 13, 5, 1120 };
const Anim ANIM_DOOR_STARS_DOOR_STAR4 = { &IMG_DOOR_STARS, 18, 5, 1000 };

Image IMG_FIREFLY1 = { "firefly1.png", 19, 15 };
const Anim ANIM_FIREFLY1 = { &IMG_FIREFLY1, 0, 28, 250 };

Image IMG_FIREFLY2 = { "firefly2.png", 13, 11 };
const Anim ANIM_FIREFLY2 = { &IMG_FIREFLY2, 0, 20, 250 };

Image IMG_FISH_JUMP = { "fish-jump.png", 39, 28 };
const Anim ANIM_FISH_JUMP = { &IMG_FISH_JUMP, 0, 45, 33 };

Image IMG_GAME_BOY_SCREEN = { "game-boy-screen.png", 6, 5 };
const Anim ANIM_GAME_BOY_SCREEN = { &IMG_GAME_BOY_SCREEN, 0, 2, 1072 };

Image IMG_GB_SCREEN = { "gb-screen.png", 40, 36 };
const Anim ANIM_GB_SCREEN = { &IMG_GB_SCREEN, 0, 4, 4000 };

Image IMG_GLINTS = { "glints.png", 19, 11 };
const Anim ANIM_GLINTS = { &IMG_GLINTS, 0, 24, 400 };

Image IMG_KARTONES_BUILT = { "kartones-built.png", 11, 8 };
const Anim ANIM_KARTONES_BUILT = { &IMG_KARTONES_BUILT, 0, 4, 500 };

Image IMG_KARTONES_SCREEN = { "kartones-screen.png", 11, 8 };
const Anim ANIM_KARTONES_SCREEN = { &IMG_KARTONES_SCREEN, 0, 18, 528 };

Image IMG_LAMP_THROW = { "lamp-throw.png", 34, 65 };
const Anim ANIM_LAMP_THROW = { &IMG_LAMP_THROW, 0, 23, 33 };

Image IMG_LANTERN = { "lantern.png", 19, 21 };
const Anim ANIM_LANTERN = { &IMG_LANTERN, 0, 2, 110 };

Image IMG_LED = { "led.png", 1, 2 };
const Anim ANIM_LED = { &IMG_LED, 0, 2, 833 };

Image IMG_LIGHTHOUSE_BEAM = { "lighthouse-beam.png", 86, 32 };
const Anim ANIM_LIGHTHOUSE_BEAM = { &IMG_LIGHTHOUSE_BEAM, 0, 12, 350 };

Image IMG_LOBO_BANANA = { "lobo-banana.png", 7, 4 };

Image IMG_MONITOR_CODE = { "monitor-code.png", 22, 17 };
const Anim ANIM_MONITOR_CODE = { &IMG_MONITOR_CODE, 0, 16, 625 };

Image IMG_MONITOR_CURSOR = { "monitor-cursor.png", 2, 1 };
const Anim ANIM_MONITOR_CURSOR = { &IMG_MONITOR_CURSOR, 0, 2, 333 };

Image IMG_MUG = { "mug.png", 6, 5 };

Image IMG_MUG_ICE = { "mug-ice.png", 6, 6 };

Image IMG_PEN = { "pen.png", 6, 4 };

Image IMG_STARS = { "stars.png", 5, 5 };
const Anim ANIM_STARS_STAR1 = { &IMG_STARS, 0, 7, 714 };
const Anim ANIM_STARS_STAR2 = { &IMG_STARS, 7, 5, 1396 };
const Anim ANIM_STARS_STAR3 = { &IMG_STARS, 12, 6, 757 };
const Anim ANIM_STARS_STAR4 = { &IMG_STARS, 18, 5, 1142 };
const Anim ANIM_STARS_STAR5 = { &IMG_STARS, 23, 7, 786 };
const Anim ANIM_STARS_STAR6 = { &IMG_STARS, 30, 7, 703 };
const Anim ANIM_STARS_STAR7 = { &IMG_STARS, 37, 5, 1257 };

Image IMG_STUCK_PIXEL = { "stuck-pixel.png", 1, 1 };
const Anim ANIM_STUCK_PIXEL = { &IMG_STUCK_PIXEL, 0, 2, 1667 };

Image IMG_TIN = { "tin.png", 5, 5 };

Image IMG_TRAP_DUST = { "trap-dust.png", 37, 84 };
const Anim ANIM_TRAP_DUST = { &IMG_TRAP_DUST, 0, 8, 200 };

Image IMG_TRAP_LIGHT = { "trap-light.png", 72, 104 };
const Anim ANIM_TRAP_LIGHT = { &IMG_TRAP_LIGHT, 0, 58, 434 };

Image IMG_TV_BAR = { "tv-bar.png", 40, 36 };
const Anim ANIM_TV_BAR = { &IMG_TV_BAR, 0, 17, 457 };

Image IMG_TV_SCREEN = { "tv-screen.png", 40, 36 };
const Anim ANIM_TV_SCREEN = { &IMG_TV_SCREEN, 0, 4, 5000 };

Image IMG_SHADOW = { "shadow.png", 19, 3 };

Image IMG_SHADOW_SMALL = { "shadow-small.png", 11, 3 };

Image IMG_COURIER = { "courier.png", 41, 60 };
const Anim ANIM_COURIER_FRONT = { &IMG_COURIER, 0, 2, 1700 };
const Anim ANIM_COURIER_FRONT_TALK = { &IMG_COURIER, 3, 2, 110 };
const Anim ANIM_COURIER_FRONT_FIDGET3 = { &IMG_COURIER, 21, 5, 300 };
const Anim ANIM_COURIER_BACK = { &IMG_COURIER, 26, 2, 1700 };
const Anim ANIM_COURIER_SIDE = { &IMG_COURIER, 34, 2, 1700 };
const Anim ANIM_COURIER_SIDE_TALK = { &IMG_COURIER, 36, 2, 110 };
const Anim ANIM_COURIER_SIDE_WALK = { &IMG_COURIER, 40, 8, 85 };

Image IMG_SAMU = { "samu.png", 27, 30 };
const Anim ANIM_SAMU_IDLE = { &IMG_SAMU, 0, 2, 125 };
const Anim ANIM_SAMU_IDLE_TALK = { &IMG_SAMU, 4, 2, 110 };
const Anim ANIM_SAMU_IDLE_EAT = { &IMG_SAMU, 13, 2, 200 };

Image IMG_DAGO = { "dago.png", 34, 54 };
const Anim ANIM_DAGO_IDLE = { &IMG_DAGO, 0, 13, 615 };
const Anim ANIM_DAGO_IDLE_TALK = { &IMG_DAGO, 14, 2, 110 };
const Anim ANIM_DAGO_IDLE_EAT = { &IMG_DAGO, 23, 2, 200 };

Image IMG_KARTONES = { "kartones.png", 24, 31 };
const Anim ANIM_KARTONES_IDLE = { &IMG_KARTONES, 0, 2, 125 };
const Anim ANIM_KARTONES_IDLE_TALK = { &IMG_KARTONES, 5, 2, 110 };
const Anim ANIM_KARTONES_IDLE_EAT = { &IMG_KARTONES, 14, 2, 200 };

Image IMG_LOBO = { "lobo.png", 29, 31 };
const Anim ANIM_LOBO_IDLE = { &IMG_LOBO, 0, 2, 143 };
const Anim ANIM_LOBO_IDLE_TALK = { &IMG_LOBO, 2, 2, 110 };

Image IMG_GOPHER = { "gopher.png", 14, 16 };
const Anim ANIM_GOPHER_IDLE = { &IMG_GOPHER, 0, 1, 500 };

Image IMG_ROOM_SKY = { "room-sky.png", 540, 144 };
Image IMG_ROOM_MID = { "room-mid.png", 540, 144 };
Image IMG_ROOM_DOOR_SKY = { "room-door-sky.png", 540, 144 };
Image IMG_ROOM_DOOR_BRANCHES = { "room-door-branches.png", 540, 144 };
Image IMG_ROOM_BG = { "room-bg.png", 540, 144 };
Image IMG_ROOM_HATCH_GLOW = { "room-hatch-glow.png", 540, 144 };
Image IMG_ROOM_RUG = { "room-rug.png", 540, 144 };
Image IMG_ROOM_DOOR = { "room-door.png", 540, 144 };
Image IMG_ROOM_LID = { "room-lid.png", 540, 144 };
Image IMG_ROOM_HATCH = { "room-hatch.png", 540, 144 };
Image IMG_ROOM_FORE = { "room-fore.png", 540, 144 };

Image IMG_FONT = { "font.png", 128, 112 };
/* x, y, width, height, x offset, y offset, advance */
const Glyph FONT[128] = {
    [32] = { 0, 0, 0, 0, 0, 0, 4 },
    [33] = { 10, 0, 2, 8, 0, 0, 3 },
    [34] = { 16, 0, 5, 8, 0, 0, 6 },
    [35] = { 24, 0, 6, 8, 0, 0, 7 },
    [36] = { 32, 0, 6, 8, 0, 0, 7 },
    [37] = { 40, 0, 6, 8, 0, 0, 7 },
    [38] = { 48, 0, 6, 8, 0, 0, 7 },
    [39] = { 57, 0, 3, 8, 0, 0, 4 },
    [40] = { 65, 0, 4, 8, 0, 0, 5 },
    [41] = { 73, 0, 4, 8, 0, 0, 5 },
    [42] = { 80, 0, 6, 8, 0, 0, 7 },
    [43] = { 88, 0, 6, 8, 0, 0, 7 },
    [44] = { 97, 0, 3, 8, 0, 0, 4 },
    [45] = { 104, 0, 5, 8, 0, 0, 6 },
    [46] = { 114, 0, 2, 8, 0, 0, 3 },
    [47] = { 120, 0, 6, 8, 0, 0, 7 },
    [48] = { 0, 8, 6, 8, 0, 0, 7 },
    [49] = { 9, 8, 4, 8, 0, 0, 5 },
    [50] = { 16, 8, 6, 8, 0, 0, 7 },
    [51] = { 24, 8, 6, 8, 0, 0, 7 },
    [52] = { 32, 8, 6, 8, 0, 0, 7 },
    [53] = { 40, 8, 6, 8, 0, 0, 7 },
    [54] = { 48, 8, 6, 8, 0, 0, 7 },
    [55] = { 56, 8, 6, 8, 0, 0, 7 },
    [56] = { 64, 8, 6, 8, 0, 0, 7 },
    [57] = { 72, 8, 6, 8, 0, 0, 7 },
    [58] = { 82, 8, 2, 8, 0, 0, 3 },
    [59] = { 89, 8, 3, 8, 0, 0, 4 },
    [60] = { 96, 8, 5, 8, 0, 0, 6 },
    [61] = { 104, 8, 6, 8, 0, 0, 7 },
    [62] = { 113, 8, 5, 8, 0, 0, 6 },
    [63] = { 120, 8, 6, 8, 0, 0, 7 },
    [64] = { 0, 16, 6, 8, 0, 0, 7 },
    [65] = { 8, 16, 6, 8, 0, 0, 7 },
    [66] = { 16, 16, 6, 8, 0, 0, 7 },
    [67] = { 24, 16, 6, 8, 0, 0, 7 },
    [68] = { 32, 16, 6, 8, 0, 0, 7 },
    [69] = { 40, 16, 6, 8, 0, 0, 7 },
    [70] = { 48, 16, 6, 8, 0, 0, 7 },
    [71] = { 56, 16, 6, 8, 0, 0, 7 },
    [72] = { 64, 16, 6, 8, 0, 0, 7 },
    [73] = { 72, 16, 6, 8, 0, 0, 7 },
    [74] = { 80, 16, 6, 8, 0, 0, 7 },
    [75] = { 88, 16, 6, 8, 0, 0, 7 },
    [76] = { 96, 16, 6, 8, 0, 0, 7 },
    [77] = { 104, 16, 7, 8, 0, 0, 8 },
    [78] = { 112, 16, 6, 8, 0, 0, 7 },
    [79] = { 120, 16, 6, 8, 0, 0, 7 },
    [80] = { 0, 24, 6, 8, 0, 0, 7 },
    [81] = { 8, 24, 6, 8, 0, 0, 7 },
    [82] = { 16, 24, 6, 8, 0, 0, 7 },
    [83] = { 24, 24, 6, 8, 0, 0, 7 },
    [84] = { 32, 24, 6, 8, 0, 0, 7 },
    [85] = { 40, 24, 6, 8, 0, 0, 7 },
    [86] = { 48, 24, 6, 8, 0, 0, 7 },
    [87] = { 56, 24, 7, 8, 0, 0, 8 },
    [88] = { 64, 24, 6, 8, 0, 0, 7 },
    [89] = { 72, 24, 6, 8, 0, 0, 7 },
    [90] = { 80, 24, 6, 8, 0, 0, 7 },
    [91] = { 89, 24, 4, 8, 0, 0, 5 },
    [92] = { 96, 24, 6, 8, 0, 0, 7 },
    [93] = { 105, 24, 4, 8, 0, 0, 5 },
    [94] = { 112, 24, 6, 8, 0, 0, 7 },
    [95] = { 120, 24, 6, 8, 0, 0, 7 },
    [96] = { 1, 32, 3, 8, 0, 0, 4 },
    [97] = { 8, 32, 6, 8, 0, 0, 7 },
    [98] = { 16, 32, 6, 8, 0, 0, 7 },
    [99] = { 24, 32, 6, 8, 0, 0, 7 },
    [100] = { 32, 32, 6, 8, 0, 0, 7 },
    [101] = { 40, 32, 6, 8, 0, 0, 7 },
    [102] = { 48, 32, 5, 8, 0, 0, 6 },
    [103] = { 56, 32, 6, 8, 0, 0, 7 },
    [104] = { 64, 32, 6, 8, 0, 0, 7 },
    [105] = { 73, 32, 4, 8, 0, 0, 5 },
    [106] = { 80, 32, 6, 8, 0, 0, 7 },
    [107] = { 88, 32, 6, 8, 0, 0, 7 },
    [108] = { 97, 32, 4, 8, 0, 0, 5 },
    [109] = { 104, 32, 7, 8, 0, 0, 8 },
    [110] = { 112, 32, 6, 8, 0, 0, 7 },
    [111] = { 120, 32, 6, 8, 0, 0, 7 },
    [112] = { 0, 40, 6, 8, 0, 0, 7 },
    [113] = { 8, 40, 6, 8, 0, 0, 7 },
    [114] = { 16, 40, 6, 8, 0, 0, 7 },
    [115] = { 24, 40, 6, 8, 0, 0, 7 },
    [116] = { 32, 40, 5, 8, 0, 0, 6 },
    [117] = { 40, 40, 6, 8, 0, 0, 7 },
    [118] = { 48, 40, 6, 8, 0, 0, 7 },
    [119] = { 56, 40, 7, 8, 0, 0, 8 },
    [120] = { 64, 40, 6, 8, 0, 0, 7 },
    [121] = { 72, 40, 6, 8, 0, 0, 7 },
    [122] = { 80, 40, 6, 8, 0, 0, 7 },
    [123] = { 89, 40, 4, 8, 0, 0, 5 },
    [124] = { 98, 40, 2, 8, 0, 0, 3 },
    [125] = { 105, 40, 4, 8, 0, 0, 5 },
    [126] = { 112, 40, 6, 8, 0, 0, 7 },
    [127] = { 58, 72, 2, 8, 0, 0, 3 },
};

Image *IMAGES[IMAGE_COUNT] = {
    &IMG_ARROW_DOWN,
    &IMG_ARROW_UP,
    &IMG_BUTTON_BACK,
    &IMG_BUTTON_PLAY,
    &IMG_CART,
    &IMG_CURSOR,
    &IMG_CURSOR_HOT,
    &IMG_DOT,
    &IMG_HANDHELD,
    &IMG_ITEMS,
    &IMG_LIST_BOX,
    &IMG_LOGO,
    &IMG_MENU,
    &IMG_MENU_BOX,
    &IMG_MONKEY,
    &IMG_NOTE,
    &IMG_NOTE_OFF,
    &IMG_NOTE_BOX,
    &IMG_PANEL,
    &IMG_QUESTION,
    &IMG_SLOT,
    &IMG_STAR,
    &IMG_TALK,
    &IMG_TALK_OFF,
    &IMG_THE_END,
    &IMG_TICK,
    &IMG_TROPHY,
    &IMG_GRIMGATE,
    &IMG_GRIMFISH,
    &IMG_BULBS,
    &IMG_CAUGHT,
    &IMG_CRAB,
    &IMG_CRAB_LIT,
    &IMG_DAGO_SCREEN,
    &IMG_DOOR_STARS,
    &IMG_FIREFLY1,
    &IMG_FIREFLY2,
    &IMG_FISH_JUMP,
    &IMG_GAME_BOY_SCREEN,
    &IMG_GB_SCREEN,
    &IMG_GLINTS,
    &IMG_KARTONES_BUILT,
    &IMG_KARTONES_SCREEN,
    &IMG_LAMP_THROW,
    &IMG_LANTERN,
    &IMG_LED,
    &IMG_LIGHTHOUSE_BEAM,
    &IMG_LOBO_BANANA,
    &IMG_MONITOR_CODE,
    &IMG_MONITOR_CURSOR,
    &IMG_MUG,
    &IMG_MUG_ICE,
    &IMG_PEN,
    &IMG_STARS,
    &IMG_STUCK_PIXEL,
    &IMG_TIN,
    &IMG_TRAP_DUST,
    &IMG_TRAP_LIGHT,
    &IMG_TV_BAR,
    &IMG_TV_SCREEN,
    &IMG_SHADOW,
    &IMG_SHADOW_SMALL,
    &IMG_COURIER,
    &IMG_SAMU,
    &IMG_DAGO,
    &IMG_KARTONES,
    &IMG_LOBO,
    &IMG_GOPHER,
    &IMG_ROOM_SKY,
    &IMG_ROOM_MID,
    &IMG_ROOM_DOOR_SKY,
    &IMG_ROOM_DOOR_BRANCHES,
    &IMG_ROOM_BG,
    &IMG_ROOM_HATCH_GLOW,
    &IMG_ROOM_RUG,
    &IMG_ROOM_DOOR,
    &IMG_ROOM_LID,
    &IMG_ROOM_HATCH,
    &IMG_ROOM_FORE,
    &IMG_FONT,
};
