#include "minimonos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Input input;
float now, frame_seconds;
Uint32 screen[SCREEN_H][SCREEN_W];

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static Uint64 last_frame;

const char *asset_path(const char *name)
{
    static char path[1024];
    snprintf(path, sizeof path, "%sassets/%s", SDL_GetBasePath(), name);
    return path;
}

void toggle_fullscreen(void)
{
    SDL_SetWindowFullscreen(window, !(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN));
}

void show_frame(void)
{
    static Uint32 shown[SCREEN_H][SCREEN_W];
    memcpy(shown, screen, sizeof screen);
    apply_look(game.look, shown);
    SDL_UpdateTexture(texture, NULL, shown, sizeof shown[0]);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);

    input.left = input.right = input.skip = input.escape = input.key = false;
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        SDL_ConvertEventToRenderCoordinates(renderer, &event);
        switch (event.type) {
        case SDL_EVENT_QUIT:
            exit(0);
        case SDL_EVENT_MOUSE_MOTION:
            input.x = (int)event.motion.x;
            input.y = (int)event.motion.y;
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            input.x = (int)event.button.x;
            input.y = (int)event.button.y;
            input.left |= event.button.button == SDL_BUTTON_LEFT;
            input.right |= event.button.button == SDL_BUTTON_RIGHT;
            break;
        case SDL_EVENT_KEY_DOWN:
            if (event.key.repeat)
                break;
            if (event.key.key == SDLK_F11 || (event.key.key == SDLK_RETURN && (event.key.mod & SDL_KMOD_ALT))) {
                toggle_fullscreen();
                break;
            }
            input.key = true;
            input.escape |= event.key.key == SDLK_ESCAPE;
            input.skip |= event.key.key == SDLK_SPACE || event.key.key == SDLK_PERIOD;
            break;
        }
    }

    /* the frame waits for the screen's refresh; without one, at least 4 ms pass between two frames */
    Uint64 time = SDL_GetTicksNS();
    if (time - last_frame < 4000000)
        SDL_DelayNS(4000000 - (time - last_frame));
    time = SDL_GetTicksNS();
    frame_seconds = SDL_min((time - last_frame) / 1e9f, 0.1f);
    last_frame = time;
    now += frame_seconds;
    update_music();
}

int main(int argc, char **argv)
{
    (void)argc, (void)argv;
    /* SDL_WINDOW_HIGH_PIXEL_DENSITY: on a scaled desktop the window draws to the screen's own pixels, so the
       desktop does not stretch, and blur, a smaller picture */
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) ||
        !SDL_CreateWindowAndRenderer("Comomonos", SCREEN_W * 3, SCREEN_H * 3,
                                     SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY, &window, &renderer)) {
        fprintf(stderr, "minimonos: %s\n", SDL_GetError());
        return 1;
    }
    SDL_SetRenderVSync(renderer, 1);
    SDL_SetRenderLogicalPresentation(renderer, SCREEN_W, SCREEN_H, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_W, SCREEN_H);
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    SDL_HideCursor();
    load_art();
    start_sound();
    last_frame = SDL_GetTicksNS();

    reset_game();
    title_screen();
    play();
    return 0;
}
