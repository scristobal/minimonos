#include "minimonos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const Uint32 LOOKS[5][4] = { { 0 }, LOOK_DMG, LOOK_VBOY, LOOK_CGA, LOOK_AMBER };

void load_art(void)
{
    char name[128];
    for (int i = 0; i < IMAGE_COUNT; i++) {
        snprintf(name, sizeof name, "art/%s", IMAGES[i]->file);
        SDL_Surface *png = SDL_LoadPNG(asset_path(name));
        if (!png) {
            fprintf(stderr, "minimonos: %s\n", SDL_GetError());
            exit(1);
        }
        IMAGES[i]->pixels = SDL_ConvertSurface(png, SDL_PIXELFORMAT_ARGB8888);
        SDL_DestroySurface(png);
    }
}

bool inside(Rect r, int x, int y)
{
    return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h;
}

static Uint32 pixel(const Image *image, int x, int y)
{
    const SDL_Surface *s = image->pixels;
    return ((const Uint32 *)((const Uint8 *)s->pixels + y * s->pitch))[x];
}

/* Puts colour over the screen pixel at (x, y), as opaque as the alpha of colour. */
static void put(int x, int y, Uint32 colour)
{
    if (x < 0 || y < 0 || x >= SCREEN_W || y >= SCREEN_H)
        return;
    Uint32 a = colour >> 24, under = screen[y][x];
    if (a == 0)
        return;
    if (a < 255) {
        Uint32 rb = (((colour & 0xff00ff) * a + (under & 0xff00ff) * (255 - a)) >> 8) & 0xff00ff;
        Uint32 g = (((colour & 0x00ff00) * a + (under & 0x00ff00) * (255 - a)) >> 8) & 0x00ff00;
        colour = rb | g;
    }
    screen[y][x] = 0xff000000 | colour;
}

void draw_frame(const Image *image, int frame, int x, int y, bool flip)
{
    int w = image->frame_w;
    for (int row = 0; row < image->frame_h; row++)
        for (int col = 0; col < w; col++)
            put(x + col, y + row, pixel(image, frame * w + (flip ? w - 1 - col : col), row));
}

void draw_anim(const Anim *anim, float t, int x, int y, bool flip)
{
    int frame = (int)(t * 1000 / anim->ms) % anim->count;
    draw_frame(anim->image, anim->first + frame, x, y, flip);
}

void draw_in_room(const Anim *anim, float t, Point at)
{
    draw_anim(anim, t, at.x - camera, at.y, false);
}

bool anim_over(const Anim *anim, float t)
{
    return t * 1000 >= anim->ms * anim->count;
}

/* Draws image stretched to w x h: the borders keep their size and the middle repeats. */
void draw_box(const Image *image, int x, int y, int w, int h, int left, int right, int top, int bottom)
{
    int iw = image->frame_w, ih = image->frame_h;
    for (int row = 0; row < h; row++) {
        int sy = row < top ? row : row >= h - bottom ? ih - (h - row) : top + (row - top) % (ih - top - bottom);
        for (int col = 0; col < w; col++) {
            int sx = col < left ? col : col >= w - right ? iw - (w - col) : left + (col - left) % (iw - left - right);
            put(x + col, y + row, pixel(image, sx, sy));
        }
    }
}

/* alpha: 0..255 */
void shade(int x, int y, int w, int h, Uint32 colour, int alpha)
{
    for (int row = y; row < y + h; row++)
        for (int col = x; col < x + w; col++)
            put(col, row, (Uint32)alpha << 24 | (colour & 0xffffff));
}

int text_width(const char *text)
{
    int width = 0;
    for (; *text; text++)
        width += FONT[*text & 127].advance;
    return width;
}

void draw_text(const char *text, int x, int y, Uint32 colour)
{
    for (; *text; text++) {
        const Glyph *g = &FONT[*text & 127];
        for (int row = 0; row < g->h; row++)
            for (int col = 0; col < g->w; col++)
                if (pixel(&IMG_FONT, g->x + col, g->y + row) >> 24)
                    put(x + g->dx + col, y + g->dy + row, colour);
        x += g->advance;
    }
}

void draw_text_outlined(const char *text, int x, int y, Uint32 colour)
{
    for (int dy = -1; dy <= 1; dy++)
        for (int dx = -1; dx <= 1; dx++)
            if (dx || dy)
                draw_text(text, x + dx, y + dy, INK_OUTLINE);
    draw_text(text, x, y, colour);
}

void draw_text_centred(const char *text, int y, Uint32 colour, bool outlined)
{
    int x = (SCREEN_W - text_width(text)) / 2;
    if (outlined)
        draw_text_outlined(text, x, y, colour);
    else
        draw_text(text, x, y, colour);
}

/* Breaks text into lines no wider than width pixels, at the spaces. Returns the number of lines. */
int wrap_text(const char *text, int width, char lines[][160], int most)
{
    int count = 0;
    char line[160] = "", longer[160];
    while (*text && count < most) {
        const char *end = text;     /* the next word, with the spaces before the word */
        while (*end == ' ')
            end++;
        while (*end && *end != ' ')
            end++;
        size_t used = strlen(line), added = SDL_min((size_t)(end - text), sizeof longer - 1 - used);
        memcpy(longer, line, used);
        memcpy(longer + used, text, added);
        longer[used + added] = 0;
        if (line[0] && text_width(longer) > width) {
            strcpy(lines[count++], line);
            line[0] = 0;
            while (*text == ' ')
                text++;
        } else {
            strcpy(line, longer);
            text = end;
        }
    }
    if (line[0] && count < most)
        strcpy(lines[count++], line);
    return count;
}

/* Lobo's consoles: every colour becomes one of four, by brightness. */
void apply_look(int look, Uint32 pixels[SCREEN_H][SCREEN_W])
{
    if (look <= 0 || look > 4)
        return;
    for (int y = 0; y < SCREEN_H; y++)
        for (int x = 0; x < SCREEN_W; x++) {
            Uint32 p = pixels[y][x];
            int brightness = (int)(((p >> 16) & 255) * 77 + ((p >> 8) & 255) * 150 + (p & 255) * 29) >> 8;
            pixels[y][x] = LOOKS[look][brightness >> 6];
        }
}
