#include "minimonos.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Game game;
int camera;
ThingId current_target;

#define SPEECH_WIDTH 172
#define NOTE_SECONDS 3.4f
#define NOTE_TOP 12
#define AFTER_VOICE 0.22f       /* a voiced line ends this long after the clip */

static const Rect VERB_BOXES[9] = { PANEL_VERB1, PANEL_VERB2, PANEL_VERB3, PANEL_VERB4, PANEL_VERB5, PANEL_VERB6,
                                    PANEL_VERB7, PANEL_VERB8, PANEL_VERB9 };
static const Rect SLOT_BOXES[8] = { PANEL_SLOT1, PANEL_SLOT2, PANEL_SLOT3, PANEL_SLOT4, PANEL_SLOT5, PANEL_SLOT6,
                                    PANEL_SLOT7, PANEL_SLOT8 };
static const Rect ANSWER_BOXES[5] = { PANEL_ANSWER1, PANEL_ANSWER2, PANEL_ANSWER3, PANEL_ANSWER4, PANEL_ANSWER5 };
static const char *const VERB_NAMES[] = {
    [GIVE] = "Give", [PICK_UP] = "Pick up", [USE] = "Use", [OPEN] = "Open", [LOOK_AT] = "Look at",
    [PUSH] = "Push", [CLOSE] = "Close", [TALK_TO] = "Talk to", [PULL] = "Pull", [WALK_TO] = "Walk to",
};
/* the buttons at the top right, 9 x 9 pixels */
static const Point CORNERS[3] = { { 283, 2 }, { 296, 2 }, { 308, 2 } };
static const char *const CORNER_NAMES[3] = { "Menu", "Music on or off", "Voices on or off" };
/* the counters at the top left */
#define COUNTER_X 2
#define COUNTER_STEP 39
static const Rect COUNTER_BOX = { 0, 1, 36, 11 };

static Verb picked_verb;        /* the verb that the player picked in the verb bar */
static ThingId held;            /* the item that the player picked for Give or Use */
static bool busy;               /* an action or a scene runs: the player has no control */
static bool approaching;        /* the courier walks to the thing of an action, and a click may stop the walk */
static char running[128];       /* the sentence of the action that runs */
static Menu *menu_shown;
static int first_option;
static ThingId speaker;
static const char *line;
static char note_text[128];
static float note_left;

Uint32 hash_text(const char *text)
{
    Uint32 hash = 0x811c9dc5;
    for (; *text; text++)
        hash = (hash ^ (Uint8)*text) * 0x01000193;
    return hash;
}

/* ---------- what is under the pointer ---------- */

static Rect panel_box(Rect box)
{
    return (Rect){ box.x, box.y + VIEW_H, box.w, box.h };
}

int corner_at(int x, int y)
{
    for (int i = 0; i < 3; i++)
        if (inside((Rect){ CORNERS[i].x, CORNERS[i].y, 9, 9 }, x, y))
            return i;
    return -1;
}

static int counter_at(int x, int y)
{
    for (int i = 0; i < 4; i++)
        if (inside((Rect){ COUNTER_X + i * COUNTER_STEP, COUNTER_BOX.y, COUNTER_BOX.w, COUNTER_BOX.h }, x, y))
            return i;
    return -1;
}

static int verb_at(int x, int y)
{
    for (int i = 0; i < 9; i++)
        if (inside(panel_box(VERB_BOXES[i]), x, y))
            return GIVE + i;
    return NO_VERB;
}

static ThingId item_at(int x, int y)
{
    for (int i = 0; i < game.carried; i++)
        if (inside(panel_box(SLOT_BOXES[i]), x, y))
            return game.inventory[i];
    return NOTHING;
}

static int answer_at(int x, int y)
{
    for (int i = 0; i < 5; i++)
        if (first_option + i < menu_shown->count && inside(panel_box(ANSWER_BOXES[i]), x, y))
            return first_option + i;
    return -1;
}

/* Characters come before things, and a smaller area before a larger one. */
static ThingId thing_at(int x, int y)
{
    if (y < 0 || y >= VIEW_H || corner_at(x, y) >= 0 || counter_at(x, y) >= 0)
        return NOTHING;
    ThingId best = NOTHING;
    int best_size = 0;
    bool best_is_character = false;
    for (ThingId t = 1; t < THING_COUNT; t++) {
        const Thing *thing = &things[t];
        if (t == COURIER || has(t))
            continue;
        Rect area = thing->actor ? (thing->actor->visible ? actor_body(thing->actor) : (Rect){ 0 }) : thing->area;
        if (area.w == 0 || !inside(area, x + camera, y))
            continue;
        bool character = thing->actor != NULL;
        int size = area.w * area.h;
        if (best == NOTHING || (character && !best_is_character) || (character == best_is_character && size < best_size)) {
            best = t;
            best_size = size;
            best_is_character = character;
        }
    }
    return best;
}

static ThingId hovered(void)
{
    if (busy && !approaching)
        return NOTHING;
    if (input.y >= VIEW_H)
        return menu_shown ? NOTHING : item_at(input.x, input.y);
    return menu_shown ? NOTHING : thing_at(input.x, input.y);
}

static Verb usual_verb(ThingId t)
{
    if (has(t))
        return USE;
    return things[t].usual ? things[t].usual : LOOK_AT;
}

static void sentence(char *out, Verb verb, ThingId item, ThingId target)
{
    snprintf(out, 128, "%s", VERB_NAMES[verb]);
    if (item)
        snprintf(out + strlen(out), 128 - strlen(out), " %s %s", things[item].name, verb == GIVE ? "to" : "with");
    if (target)
        snprintf(out + strlen(out), 128 - strlen(out), " %s", things[target].name);
}

static void sentence_now(char *out)
{
    ThingId under = hovered();
    int corner = corner_at(input.x, input.y), count = counter_at(input.x, input.y);
    out[0] = 0;
    if (busy && !approaching)
        snprintf(out, 128, "%s", running);
    else if (corner >= 0)
        snprintf(out, 128, "%s", CORNER_NAMES[corner]);
    else if (count >= 0)
        snprintf(out, 128, "%s", counter(count).name);
    else if (held)
        sentence(out, picked_verb, held, under != held ? under : NOTHING);
    else if (picked_verb)
        sentence(out, picked_verb, NOTHING, under);
    else if (under)
        sentence(out, usual_verb(under), NOTHING, under);
    else if (input.y >= 0 && input.y < VIEW_H)
        snprintf(out, 128, "Walk to");
}

/* ---------- drawing ---------- */

void draw_corner_buttons(void)
{
    draw_frame(&IMG_MENU, 0, CORNERS[0].x, CORNERS[0].y, false);
    draw_frame(music_on ? &IMG_NOTE : &IMG_NOTE_OFF, 0, CORNERS[1].x, CORNERS[1].y, false);
    draw_frame(voices_on ? &IMG_TALK : &IMG_TALK_OFF, 0, CORNERS[2].x, CORNERS[2].y, false);
}

void draw_cursor(bool hot)
{
    draw_frame(hot ? &IMG_CURSOR_HOT : &IMG_CURSOR, 0, input.x - 4, input.y - 4, false);
}

static void draw_top_bar(void)
{
    char text[16];
    for (int i = 0; i < 4; i++) {
        Counter c = counter(i);
        int x = COUNTER_X + i * COUNTER_STEP;
        draw_frame(c.icon, 0, x + 1, COUNTER_BOX.y + 1, false);
        if (c.total) {
            snprintf(text, sizeof text, "%d/%d", c.count, c.total);
            draw_text_outlined(text, x + 12, COUNTER_BOX.y + 2, INK_HOT);
        }
    }
    draw_corner_buttons();
}

static void draw_panel(void)
{
    char text[128];
    bool in_control = !busy || approaching;
    ThingId under = hovered();
    draw_anim(&ANIM_PANEL_VERBS, 0, 0, VIEW_H, false);
    if (menu_shown) {
        int hot = answer_at(input.x, input.y);
        for (int i = 0; i < 5 && first_option + i < menu_shown->count; i++) {
            Rect box = panel_box(ANSWER_BOXES[i]);
            draw_text(menu_shown->options[first_option + i].text, box.x + 2, box.y + 1,
                      first_option + i == hot ? INK_HOT : INK_VERB);
        }
        Rect up = panel_box(PANEL_ANSWERS_UP), down = panel_box(PANEL_ANSWERS_DOWN);
        draw_anim(first_option == 0 ? &ANIM_ARROW_UP_OFF : inside(up, input.x, input.y) ? &ANIM_ARROW_UP_HOT
                  : &ANIM_ARROW_UP_REST, 0, up.x, up.y, false);
        draw_anim(first_option + 5 >= menu_shown->count ? &ANIM_ARROW_DOWN_OFF : inside(down, input.x, input.y)
                  ? &ANIM_ARROW_DOWN_HOT : &ANIM_ARROW_DOWN_REST, 0, down.x, down.y, false);
        return;
    }
    sentence_now(text);
    Rect box = panel_box(PANEL_SENTENCE);
    draw_text(text, box.x + (box.w - text_width(text)) / 2, box.y + 1, running[0] ? INK_PICKED : INK_SAID);

    Verb hint = in_control && !picked_verb && under && !has(under) ? usual_verb(under) : NO_VERB;
    Verb pointed = verb_at(input.x, input.y);
    for (int i = 0; i < 9; i++) {
        Verb verb = GIVE + i;
        Uint32 ink = !in_control ? INK_DIM : verb == picked_verb ? INK_PICKED
                     : verb == hint || verb == pointed ? INK_HOT : INK_VERB;
        Rect verb_box = panel_box(VERB_BOXES[i]);
        draw_text(VERB_NAMES[verb], verb_box.x + 3, verb_box.y + 3, ink);
    }
    for (int i = 0; i < 8; i++) {
        Rect slot = panel_box(SLOT_BOXES[i]);
        ThingId item = i < game.carried ? game.inventory[i] : NOTHING;
        bool hot = item && (item == held || (in_control && inside(slot, input.x, input.y)));
        draw_anim(hot ? &ANIM_SLOT_HOT : &ANIM_SLOT_REST, 0, slot.x, slot.y, false);
        if (item)
            draw_anim(things[item].icon, 0, slot.x + 2, slot.y + 1, false);
    }
}

/* The line shows above the speaker's head and inside the screen; a speaker without a place speaks at the top. */
static void draw_line(void)
{
    char lines[8][160];
    int count = wrap_text(line, SPEECH_WIDTH, lines, 8), height = count * FONT_LINE;
    const Thing *who = &things[speaker];
    Point anchor = { SCREEN_W / 2, 30 + height };
    if (who->actor)
        anchor = (Point){ (int)lroundf(who->actor->x) - camera, (int)lroundf(who->actor->y) - who->actor->head };
    else if (who->speaks_at.x || who->speaks_at.y)
        anchor = (Point){ who->speaks_at.x - camera, who->speaks_at.y };
    int width = 0;
    for (int i = 0; i < count; i++)
        width = SDL_max(width, text_width(lines[i]));
    int half = width / 2;
    int centre = SDL_clamp(anchor.x, 4 + half, SCREEN_W - 4 - half);
    int top = SDL_max(anchor.y - height, note_left > 0 ? 27 : 13);
    for (int i = 0; i < count; i++)
        draw_text_outlined(lines[i], centre - text_width(lines[i]) / 2, top + i * FONT_LINE, who->colour);
}

static void draw_note(void)
{
    int width = text_width(note_text) + 8, x = (SCREEN_W - width) / 2;
    draw_box(&IMG_NOTE_BOX, x, NOTE_TOP, width, IMG_NOTE_BOX.frame_h, 1, 1, 1, 1);
    draw_text(note_text, x + 4, NOTE_TOP + 3, INK_HOT);
}

static void draw_play(void)
{
    draw_room();
    draw_top_bar();
    draw_panel();
    if (line)
        draw_line();
    if (note_left > 0)
        draw_note();
    if (held && (!busy || approaching))
        draw_anim(things[held].icon, 0, input.x + 3, input.y + 2, false);
    bool hot = corner_at(input.x, input.y) >= 0 || (menu_shown ? answer_at(input.x, input.y) >= 0
               : (!busy || approaching) && (hovered() || verb_at(input.x, input.y) || counter_at(input.x, input.y) >= 0));
    draw_cursor(hot);
}

/* ---------- one frame of play ---------- */

static void update_world(float seconds)
{
    refresh_room();
    for (ThingId t = 1; t < THING_COUNT; t++)
        if (things[t].actor)
            update_actor(things[t].actor, seconds);
    update_room(seconds);
    /* the camera follows the courier's whole pixel, as draw_actor() does: the two never round apart */
    camera = SDL_clamp((int)lroundf(things[COURIER].actor->x) - SCREEN_W / 2, 0, ROOM_W - SCREEN_W);
    note_left -= seconds;
}

static void play_frame(void)
{
    update_world(frame_seconds);
    draw_play();
    show_frame();
}

/* ---------- the scenes ---------- */

static bool has_letter_or_digit(const char *text)
{
    for (; *text; text++)
        if (SDL_isalnum(*text))
            return true;
    return false;
}

static void speak(ThingId who, const char *text, bool voiced)
{
    Actor *actor = things[who].actor;
    if (who == COURIER && actor->facing == BACK)
        actor->facing = FRONT;
    float clip = voiced && things[who].voice && has_letter_or_digit(text) ? play_voice(things[who].voice, text) : 0;
    float left = clip > 0 ? SDL_max(clip + AFTER_VOICE, 0.6f) : !voiced ? 1.2f : SDL_max(1.4f, 0.8f + strlen(text) * 0.062f);
    speaker = who;
    line = text;
    if (actor)
        actor->talking = true;
    while (left > 0) {
        play_frame();
        left -= frame_seconds;
        if (input.left || input.right || input.skip || input.escape) {
            input.left = input.right = false;
            stop_voice();
            break;
        }
    }
    if (actor)
        actor->talking = false;
    line = NULL;
}

void say(ThingId who, const char *text)
{
    speak(who, text, true);
}

void mutter(ThingId who, const char *text)
{
    speak(who, text, false);
}

void say_in_turn(ThingId who, const char *const lines[])
{
    Uint32 key = hash_text(lines[0]);
    int count = 0, slot = 0;
    while (lines[count])
        count++;
    while (slot < 47 && game.turns[slot].key && game.turns[slot].key != key)
        slot++;
    game.turns[slot].key = key;
    say(who, lines[game.turns[slot].said++ % count]);
}

void wait(float seconds)
{
    while (seconds > 0) {
        play_frame();
        seconds -= frame_seconds;
    }
}

bool walk_to(ThingId who, Point to)
{
    Actor *actor = things[who].actor;
    actor->to_x = (float)to.x;
    actor->to_y = (float)to.y;
    actor->walking = true;
    while (actor->walking) {
        play_frame();
        if (approaching && (input.left || input.right)) {
            actor->walking = false;
            return false;
        }
    }
    return true;
}

void act(ThingId who, const Anim *anim, float seconds)
{
    Actor *actor = things[who].actor;
    actor->acting = anim;
    actor->acting_left = seconds;
    while (actor->acting)
        play_frame();
}

void face(ThingId who, Facing facing)
{
    things[who].actor->facing = facing;
}

void note(const char *text)
{
    snprintf(note_text, sizeof note_text, "%s", text);
    note_left = NOTE_SECONDS;
}

bool has(ThingId item)
{
    for (int i = 0; i < game.carried; i++)
        if (game.inventory[i] == item)
            return true;
    return false;
}

void take(ThingId item)
{
    if (!has(item) && game.carried < 8)
        game.inventory[game.carried++] = item;
}

void drop(ThingId item)
{
    for (int i = 0; i < game.carried; i++)
        if (game.inventory[i] == item) {
            memmove(&game.inventory[i], &game.inventory[i + 1], (game.carried - i - 1) * sizeof item);
            game.carried--;
        }
}

bool in_control(void)
{
    return !busy;
}

int questions_asked(void)
{
    return game.questions;
}

static void add_option(Menu *menu, int id, const char *text, bool unsaid, bool question)
{
    menu->options[menu->count].id = id;
    menu->options[menu->count].text = text;
    menu->options[menu->count].unsaid = unsaid;
    menu->options[menu->count].question = question;
    menu->count++;
}

void option(Menu *menu, int id, const char *text) { add_option(menu, id, text, false, false); }
void unsaid(Menu *menu, int id, const char *text) { add_option(menu, id, text, true, false); }
void question(Menu *menu, int id, const char *text) { add_option(menu, id, text, false, true); }

static void count_question(const char *text)
{
    Uint32 key = hash_text(text);
    for (int i = 0; i < game.questions; i++)
        if (game.asked[i] == key)
            return;
    if (game.questions < 48)
        game.asked[game.questions++] = key;
}

int choose(Menu *menu)
{
    menu_shown = menu;
    first_option = 0;
    int picked = -1;
    while (picked < 0) {
        play_frame();
        if (!input.left)
            continue;
        input.left = false;
        if (inside(panel_box(PANEL_ANSWERS_UP), input.x, input.y) && first_option > 0)
            first_option--;
        else if (inside(panel_box(PANEL_ANSWERS_DOWN), input.x, input.y) && first_option + 5 < menu->count)
            first_option++;
        else
            picked = answer_at(input.x, input.y);
    }
    menu_shown = NULL;
    if (menu->options[picked].question)
        count_question(menu->options[picked].text);
    if (!menu->options[picked].unsaid)
        say(COURIER, menu->options[picked].text);
    return menu->options[picked].id;
}

/* ---------- the player's actions ---------- */

static void finish(void)
{
    current_target = NOTHING;
    approaching = false;
    running[0] = 0;
    while (idle_scene())
        ;
    busy = false;
    input.left = input.right = false;
    save_game();
}

/* Walks the courier to target and runs the handler of verb: target with item, or item with target. */
static void perform(Verb verb, ThingId target, ThingId item, Point point)
{
    picked_verb = NO_VERB;
    held = NOTHING;
    busy = approaching = true;
    if (target == NOTHING) {
        Rect floor = AREA_FLOOR;
        point.x = SDL_clamp(point.x, floor.x, floor.x + floor.w - 1);
        point.y = SDL_clamp(point.y, floor.y, floor.y + floor.h - 1);
        if (walk_to(COURIER, point))
            finish();
        else
            busy = approaching = false;
        return;
    }
    sentence(running, verb, item, target);
    const Thing *thing = &things[target];
    bool needs_item = verb == GIVE && !item;
    if (!has(target) && !needs_item) {
        current_target = target;
        if (thing->stand.x || thing->stand.y) {
            if (!walk_to(COURIER, thing->stand)) {
                busy = approaching = false;
                running[0] = 0;
                current_target = NOTHING;
                return;
            }
            face(COURIER, thing->facing);
        } else if (thing->actor) {
            face(COURIER, thing->actor->x < things[COURIER].actor->x ? LEFT : RIGHT);
        }
    }
    approaching = false;
    bool answered = false;
    if (needs_item)
        answered = false;
    else if (item)
        answered = thing->act(verb, item) || things[item].act(verb, target);
    else
        answered = thing->act(verb, NOTHING);
    if (!answered && verb != WALK_TO)
        fallback(verb, target, item);
    finish();
}

static void click_on(ThingId target)
{
    if (held) {
        if (target != held)
            perform(picked_verb, target, held, (Point){ 0, 0 });
        return;
    }
    Verb verb = picked_verb ? picked_verb : usual_verb(target);
    if ((verb == GIVE || verb == USE) && has(target)) {
        held = target;
        picked_verb = verb;
        play_sound(SOUND_CLICK);
        return;
    }
    perform(verb, target, NOTHING, (Point){ 0, 0 });
}

static void open_menu(void)
{
    int choice = menu_screen(true);
    if (choice == MENU_NEW_GAME)
        new_game();
    else if (choice == MENU_QUIT)
        exit(0);
}

void press_corner(int corner)
{
    play_sound(SOUND_CLICK);
    if (corner == 1)
        music_on = !music_on;
    else if (corner == 2)
        voices_on = !voices_on;
}

static void handle_click(void)
{
    if (input.escape) {
        input.escape = false;
        open_menu();
        return;
    }
    if (!input.left && !input.right)
        return;
    bool left = input.left;
    int x = input.x, y = input.y;
    input.left = input.right = false;
    int corner = corner_at(x, y), count = counter_at(x, y);
    if (corner >= 0) {
        if (corner == 0)
            open_menu();
        else
            press_corner(corner);
        return;
    }
    if (count >= 0) {
        play_sound(SOUND_CLICK);
        list_screen(count);
        return;
    }
    if (y >= VIEW_H) {
        Verb verb = verb_at(x, y);
        ThingId item = item_at(x, y);
        if (verb && left) {
            picked_verb = picked_verb == verb && !held ? NO_VERB : verb;
            held = NOTHING;
            play_sound(SOUND_CLICK);
        } else if (item) {
            if (!left && !held)
                perform(LOOK_AT, item, NOTHING, (Point){ 0, 0 });
            else
                click_on(item);
        }
        return;
    }
    ThingId target = thing_at(x, y);
    if (!target) {
        if (picked_verb || held)
            picked_verb = NO_VERB, held = NOTHING;
        else
            perform(WALK_TO, NOTHING, NOTHING, (Point){ x + camera, y });
    } else if (!left && !held) {
        perform(LOOK_AT, target, NOTHING, (Point){ 0, 0 });
    } else {
        click_on(target);
    }
}

void play(void)
{
    for (;;) {
        handle_click();
        play_frame();
    }
}

/* ---------- saves ---------- */

static const char *save_path(void)
{
    static char path[1024];
    if (!path[0]) {
        char *folder = SDL_GetPrefPath("comomonos", "minimonos");
        snprintf(path, sizeof path, "%ssave", folder ? folder : "");
        SDL_free(folder);
    }
    return path;
}

void save_game(void)
{
    const Actor *courier = things[COURIER].actor;
    game.courier_x = courier->x;
    game.courier_y = courier->y;
    game.courier_facing = courier->facing;
    SDL_SaveFile(save_path(), &game, sizeof game);
}

bool save_exists(void)
{
    SDL_PathInfo info;
    return SDL_GetPathInfo(save_path(), &info) && info.size == sizeof game;
}

/* A save of another size comes from another version of the game, and does not load. */
bool load_game(void)
{
    size_t size = 0;
    void *data = SDL_LoadFile(save_path(), &size);
    bool loaded = data && size == sizeof game;
    if (loaded) {
        reset_game();
        memcpy(&game, data, sizeof game);
        Actor *courier = things[COURIER].actor;
        courier->x = game.courier_x;
        courier->y = game.courier_y;
        courier->facing = game.courier_facing;
        courier->visible = true;
    }
    SDL_free(data);
    return loaded;
}

void new_game(void)
{
    reset_game();
    picked_verb = NO_VERB;
    held = NOTHING;
    busy = true;
    opening();
    finish();
}
