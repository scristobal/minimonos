#include "minimonos.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHADE 0x07060d                  /* the dark layer over the room behind a screen */
static Uint32 behind[SCREEN_H][SCREEN_W];

/* ---------- the title screen ---------- */

void title_screen(void)
{
    static const char *const FOOT[3] = { "Samu  \x7f  Dago  \x7f  Kartones  \x7f  Lobo", "small games for old machines",
                                         "comomonos.itch.io" };
    static const Uint32 FOOT_INKS[3] = { INK_HOT, INK_SAID, INK_DIM };
    bool saved = save_exists();
    float shown = 0;
    for (;;) {
        camera = (int)((ROOM_W - SCREEN_W) / 2 * (1 - cosf(shown * 0.15f)));
        draw_room();
        shade(0, 0, SCREEN_W, VIEW_H, SHADE, 158);
        draw_frame(&IMG_LOGO, 0, (SCREEN_W - IMG_LOGO.frame_w) / 2, 27, false);
        draw_text_centred("a tiny point and click adventure", 64, INK_SAID, true);
        if ((int)(shown * 2) % 2)
            draw_text_centred(saved ? "CLICK TO CONTINUE" : "CLICK TO START", 90, INK_PLAIN, true);
        draw_text_centred("sound on: there is music, and they talk", 126, INK_VERB, true);
        draw_anim(&ANIM_PANEL_VERBS, 0, 0, VIEW_H, false);
        for (int i = 0; i < 3; i++)
            draw_text_centred(FOOT[i], 158 + i * 14, FOOT_INKS[i], false);
        draw_corner_buttons();
        draw_cursor(corner_at(input.x, input.y) >= 0);
        show_frame();
        shown += frame_seconds;

        int corner = input.left ? corner_at(input.x, input.y) : -1;
        if (corner > 0) {
            press_corner(corner);
        } else if (corner == 0 || input.escape) {
            int choice = menu_screen(false);
            if (choice == MENU_NEW_GAME) {
                new_game();
                return;
            }
            if (choice == MENU_QUIT)
                exit(0);
        } else if (input.left || input.skip) {
            input.left = false;
            if (!saved || !load_game())
                new_game();
            return;
        }
    }
}

/* ---------- the menu ---------- */

static const Rect MENU_BOX = { 110, 50, 100, 62 };

static int menu_row_at(int x, int y)
{
    for (int i = 0; i < 4; i++)
        if (inside((Rect){ MENU_BOX.x, MENU_BOX.y + 8 + i * 12, MENU_BOX.w, 12 }, x, y))
            return i;
    return -1;
}

int menu_screen(bool playing)
{
    static const char *const ROWS[4] = { "Play", "New", "Full screen", "Quit" };
    static const int CHOICES[4] = { MENU_RESUME, MENU_NEW_GAME, -1, MENU_QUIT };
    const Rect box = MENU_BOX;
    memcpy(behind, screen, sizeof screen);
    for (;;) {
        memcpy(screen, behind, sizeof screen);
        shade(0, 0, SCREEN_W, SCREEN_H, SHADE, 158);
        draw_box(&IMG_MENU_BOX, box.x, box.y, box.w, box.h, 1, 1, 1, 1);
        int hot = menu_row_at(input.x, input.y);
        for (int i = 0; i < 4; i++)
            draw_text(ROWS[i], box.x + (box.w - text_width(ROWS[i])) / 2, box.y + 10 + i * 12, i == hot ? INK_HOT : INK_VERB);
        draw_cursor(hot >= 0);
        show_frame();
        if (input.escape)
            return MENU_RESUME;
        hot = menu_row_at(input.x, input.y);   /* where the click is, in this frame */
        if (!input.left || hot < 0)
            continue;
        input.left = false;
        play_sound(SOUND_CLICK);
        if (CHOICES[hot] >= 0) {
            memcpy(screen, behind, sizeof screen);
            return CHOICES[hot] == MENU_RESUME && !playing ? MENU_RESUME : CHOICES[hot];
        }
        toggle_fullscreen();
    }
}

/* ---------- the list of a counter ---------- */

void list_screen(int index)
{
    enum { X = 4, WIDTH = 312, ROWS_TOP = 23, TEXT_WIDTH = 284, ROW_GAP = 3 };
    Counter c = counter(index);
    Row rows[8];
    int count = list_rows(index, rows);
    char lines[8][4][160];
    int line_count[8], height = ROWS_TOP + 5;
    for (int i = 0; i < count; i++) {
        line_count[i] = wrap_text(rows[i].text, TEXT_WIDTH, lines[i], 4);
        height += line_count[i] * FONT_LINE + ROW_GAP;
    }
    int top = SDL_max(14, (SDL_max(VIEW_H, height + 20) - height) / 2 + 5);
    char text[32];
    memcpy(behind, screen, sizeof screen);
    for (;;) {
        memcpy(screen, behind, sizeof screen);
        shade(0, 0, SCREEN_W, SDL_max(VIEW_H, top + height + 4), SHADE, 153);
        draw_box(&IMG_LIST_BOX, X, top, WIDTH, height, 8, 8, 18, 1);
        draw_frame(c.icon, 0, X + 9, top + 5, false);
        draw_text(c.heading, X + 23, top + 6, INK_HOT);
        if (c.total) {
            snprintf(text, sizeof text, "%d of %d", c.count, c.total);
            draw_text(text, X + 303 - text_width(text), top + 6, INK_SAID);
        }
        int y = top + ROWS_TOP;
        for (int i = 0; i < count; i++) {
            draw_anim(rows[i].done ? &ANIM_TICK_DONE : &ANIM_TICK_TODO, 0, X + 10, y, false);
            for (int l = 0; l < line_count[i]; l++)
                draw_text(lines[i][l], X + 21, y + l * FONT_LINE, rows[i].done ? INK_PLAIN : INK_VERB);
            y += line_count[i] * FONT_LINE + ROW_GAP;
        }
        draw_cursor(false);
        show_frame();
        if (input.left || input.right || input.key) {
            input.left = input.right = false;
            play_sound(SOUND_CLICK);
            memcpy(screen, behind, sizeof screen);
            return;
        }
    }
}

/* ---------- the close-up of a game ---------- */

static void draw_button(const Anim *rest, const Anim *hot, Rect box, const char *label)
{
    bool over = inside(box, input.x, input.y);
    draw_anim(over ? hot : rest, 0, box.x, box.y, false);
    draw_text(label, box.x + (box.w - text_width(label)) / 2, box.y + (box.h - 8) / 2 + 1, over ? INK_HOT : INK_PLAIN);
}

void closeup(const Closeup *game_closeup)
{
    const int slides = game_closeup->shots->pixels->w / game_closeup->shots->frame_w;
    const Rect screen_box = HANDHELD_SCREEN, words = HANDHELD_WORDS, title = HANDHELD_TITLE;
    const Point dots = HANDHELD_DOTS;
    char lines[8][160];
    int slide = 0;
    float slide_time = 0;
    for (;;) {
        draw_frame(&IMG_HANDHELD, 0, 0, 0, false);
        draw_frame(game_closeup->shots, slide % slides, screen_box.x, screen_box.y, false);
        for (int i = 0; i < slides; i++)
            draw_anim(i == slide % slides ? &ANIM_DOT_ON : &ANIM_DOT_OFF, 0, dots.x - slides * 4 + i * 8, dots.y, false);
        draw_text(game_closeup->title, title.x + 1, title.y + 1, INK_SHADOW);
        draw_text(game_closeup->title, title.x, title.y, game_closeup->colour);
        int y = words.y, count = wrap_text(game_closeup->tagline, words.w, lines, 8);
        for (int i = 0; i < count; i++, y += FONT_LINE)
            draw_text(lines[i], words.x, y, INK_PLAIN);
        y += 5;
        for (int f = 0; f < 3 && game_closeup->facts[f]; f++, y += 2) {
            count = wrap_text(game_closeup->facts[f], words.w, lines, 8);
            for (int i = 0; i < count; i++, y += FONT_LINE)
                draw_text(lines[i], words.x, y, INK_SAID);
        }
        draw_button(&ANIM_BUTTON_PLAY_REST, &ANIM_BUTTON_PLAY_HOT, HANDHELD_PLAY, "PLAY ON ITCH.IO");
        draw_button(&ANIM_BUTTON_BACK_REST, &ANIM_BUTTON_BACK_HOT, HANDHELD_BACK, "BACK");
        draw_cursor(false);
        show_frame();

        slide_time += frame_seconds;
        if (slide_time > 3.2f)
            slide++, slide_time = 0;
        if (input.escape)
            return;
        if (!input.left)
            continue;
        input.left = false;
        if (inside(HANDHELD_PLAY, input.x, input.y)) {
            play_sound(SOUND_PICK);
            SDL_OpenURL(game_closeup->url);
        } else if (inside(HANDHELD_BACK, input.x, input.y)) {
            play_sound(SOUND_CLICK);
            return;
        } else if (inside(screen_box, input.x, input.y)) {
            play_sound(SOUND_CLICK);
            slide++, slide_time = 0;
        }
    }
}

/* ---------- the credits ---------- */

typedef enum { PICTURE, BLANK, HEADING, NAME, DETAIL, SCORE } RowStyle;

void credits(void)
{
    char score[64];
    snprintf(score, sizeof score, "%d/4 monkeys   %d/2 games   %d/8 secrets", monkeys_met(), games_played(),
             secrets_found());
    const struct { RowStyle style; const char *text; Image *picture; } ROWS[] = {
        { PICTURE, NULL, &IMG_LOGO }, { DETAIL, "a tiny point and click adventure" }, { BLANK },
        { HEADING, "THE TROOP" },
        { NAME, "Dago" }, { DETAIL, "Grimfish, and whatever bites" },
        { NAME, "Kartones" }, { DETAIL, "a secret expedition" },
        { NAME, "Lobo" }, { DETAIL, "art, levels, release order" },
        { NAME, "Samu" }, { DETAIL, "Grimgate DX, GrimStudio, armour" }, { BLANK },
        { HEADING, "THE GAMES" },
        { NAME, "Grimgate DX" }, { NAME, "Grimfish" }, { DETAIL, "both at comomonos.itch.io" }, { BLANK },
        { HEADING, "AND" },
        { NAME, "one courier" }, { DETAIL, "member number five" }, { BLANK },
        { HEADING, "MADE WITH" },
        { NAME, "the goat C language" }, { DETAIL, "by Dennis Ritchie" },
        { NAME, "SDL" }, { DETAIL, "by Sam Lantinga" },
        { NAME, "The Go gopher" }, { DETAIL, "designed by Renee French" }, { BLANK },
        { SCORE, score }, { BLANK },
        { DETAIL, "No bananas were harmed. Four were eaten." }, { BLANK }, { BLANK },
        { PICTURE, NULL, &IMG_THE_END }, { DETAIL, "and this is just the beginning..." },
    };
    enum { COUNT = sizeof ROWS / sizeof ROWS[0], SPEED = 17, STOP_Y = 62 };
    static const int HEIGHT[] = { [BLANK] = 12, [HEADING] = 18, [NAME] = 11, [DETAIL] = 11, [SCORE] = 14 };
    static const Uint32 INK[] = { [HEADING] = INK_SAID, [NAME] = INK_PLAIN, [DETAIL] = INK_VERB, [SCORE] = INK_HOT };

    int stop = 0, y = 0, rows_y[COUNT];
    for (int i = 0; i < COUNT; i++) {
        rows_y[i] = y;
        if (ROWS[i].style == PICTURE)
            stop = y, y += ROWS[i].picture->frame_h;
        else
            y += HEIGHT[ROWS[i].style];
    }
    stop += SCREEN_H - STOP_Y;
    for (float t = 0; t * SPEED < stop + SPEED * 4.5f; t += frame_seconds) {
        draw_room();
        shade(0, 0, SCREEN_W, SCREEN_H, SHADE, (int)SDL_min(t * 0.7f * 255, 214));
        draw_anim(&ANIM_PANEL_BARE, 0, 0, VIEW_H, false);
        int climbed = (int)SDL_min(t * SPEED, stop);
        for (int i = 0; i < COUNT; i++) {
            int row_y = SCREEN_H + rows_y[i] - climbed;
            if (row_y > SCREEN_H || row_y < -40)
                continue;
            if (ROWS[i].style == PICTURE)
                draw_frame(ROWS[i].picture, 0, (SCREEN_W - ROWS[i].picture->frame_w) / 2, row_y, false);
            else if (ROWS[i].style != BLANK)
                draw_text_centred(ROWS[i].text, row_y + (ROWS[i].style == HEADING ? 6 : 0), INK[ROWS[i].style], true);
        }
        show_frame();
        if (t > 1.5f && (input.left || input.escape || input.skip)) {
            input.left = false;
            return;
        }
    }
}

/* ---------- the crash screen ---------- */

void crash(void)
{
    static const char *const LINES[] = {
        "A fatal exception 0E has occurred at 0256:C0M0N05 in VXD SECRETS(08) + 00000008. "
        "The current adventure will be terminated.",
        "",
        "* SECRET_OVERFLOW_ERROR: every secret was found without a hint, and then somebody opened the guide anyway.",
        "",
        "* Press any key to continue. It will not help.",
        "* Relaunch the game and select CONTINUE to get your treehouse back.",
    };
    enum { BLUE = 0x0000a8, GREY = 0xa8a8a8, PAPER = 0xffffffff };
    char lines[4][160];
    for (float t = 0;; t += frame_seconds) {
        shade(0, 0, SCREEN_W, SCREEN_H, BLUE, 255);
        const char *title = " COMOMONOS ";
        int width = text_width(title) + 9;
        shade((SCREEN_W - width) / 2, 20, width, 12, GREY, 255);
        draw_text_centred(title, 22, 0xff000000 | BLUE, false);
        int y = 44;
        for (int i = 0; i < (int)(sizeof LINES / sizeof LINES[0]); i++) {
            if (!LINES[i][0]) {
                y += 9;
                continue;
            }
            int count = wrap_text(LINES[i], SCREEN_W - 32, lines, 4);
            for (int l = 0; l < count; l++, y += 10)
                draw_text(lines[l], 16, y, PAPER);
        }
        const char *prompt = (int)(t / 0.45f) % 2 ? "Press any key to continue  " : "Press any key to continue _";
        draw_text(prompt, (SCREEN_W - text_width(prompt)) / 2, y + 18, PAPER);
        show_frame();
    }
}
