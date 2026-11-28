#include "minimonos.h"
#include <stdio.h>
#include <string.h>

/* Every sound file is 16-bit mono at 22050 Hz; the voices are IMA ADPCM, which SDL_LoadWAV decodes. */
static const SDL_AudioSpec SPEC = { SDL_AUDIO_S16, 1, 22050 };
#define BYTES_PER_SECOND (22050 * 2)
/* The music plays from the start once, then repeats from here to the end. */
#define MUSIC_LOOP_START 41.6185f

static const char *const SOUND_FILES[SOUND_COUNT] = {
    [SOUND_CLICK] = "click", [SOUND_CRAB] = "crab", [SOUND_DISCOVER] = "discover", [SOUND_DOOR] = "door",
    [SOUND_FANFARE] = "fanfare", [SOUND_CONSOLE] = "gb", [SOUND_MUNCH] = "munch", [SOUND_NOPE] = "nope",
    [SOUND_PICK] = "pick", [SOUND_QUACK] = "quack", [SOUND_RUG] = "rug", [SOUND_SPLASH] = "splash",
    [SOUND_STEP] = "step", [SOUND_THROW] = "throw", [SOUND_THUMP] = "tv",
};

typedef struct { Uint8 *data; Uint32 bytes; } Clip;

static SDL_AudioDeviceID device;
static SDL_AudioStream *music_stream, *voice_stream, *effect_streams[4];
static Clip sounds[SOUND_COUNT], music;
bool music_on = true, voices_on = true;

static Clip load_clip(const char *name)
{
    SDL_AudioSpec spec;
    Clip clip = { 0 };
    if (!SDL_LoadWAV(asset_path(name), &spec, &clip.data, &clip.bytes))
        clip.bytes = 0;
    return clip;
}

static SDL_AudioStream *new_stream(void)
{
    SDL_AudioStream *stream = SDL_CreateAudioStream(&SPEC, NULL);
    SDL_BindAudioStream(device, stream);
    return stream;
}

void start_sound(void)
{
    device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &SPEC);
    if (!device) {
        fprintf(stderr, "minimonos: no sound: %s\n", SDL_GetError());
        return;
    }
    music_stream = new_stream();
    voice_stream = new_stream();
    for (int i = 0; i < 4; i++)
        effect_streams[i] = new_stream();
    char name[64];
    for (int i = 0; i < SOUND_COUNT; i++) {
        snprintf(name, sizeof name, "sound/%s.wav", SOUND_FILES[i]);
        sounds[i] = load_clip(name);
    }
    music = load_clip("music.wav");
    SDL_PutAudioStreamData(music_stream, music.data, (int)music.bytes);
}

void play_sound(Sound sound)
{
    static int next;
    if (!device)
        return;
    SDL_AudioStream *stream = effect_streams[next++ % 4];
    SDL_ClearAudioStream(stream);
    SDL_PutAudioStreamData(stream, sounds[sound].data, (int)sounds[sound].bytes);
}

/* The name of a voice clip is the voice and the FNV-1a hash of the line. */
float play_voice(const char *voice, const char *text)
{
    if (!device || !voices_on)
        return 0;
    Uint32 hash = 0x811c9dc5;
    for (const char *c = text; *c; c++)
        hash = (hash ^ (Uint8)*c) * 0x01000193;
    char name[96];
    snprintf(name, sizeof name, "voice/%s-%08x.wav", voice, hash);
    Clip clip = load_clip(name);
    if (!clip.bytes)
        return 0;
    SDL_ClearAudioStream(voice_stream);
    SDL_PutAudioStreamData(voice_stream, clip.data, (int)clip.bytes);
    SDL_free(clip.data);
    return clip.bytes / (float)BYTES_PER_SECOND;
}

void stop_voice(void)
{
    if (device)
        SDL_ClearAudioStream(voice_stream);
}

/* Keeps a second of music queued; music_on only turns the volume up or down. */
void update_music(void)
{
    if (!device || !music.bytes)
        return;
    SDL_SetAudioStreamGain(music_stream, music_on ? 1 : 0);
    if (SDL_GetAudioStreamQueued(music_stream) < BYTES_PER_SECOND) {
        Uint32 start = (Uint32)(MUSIC_LOOP_START * BYTES_PER_SECOND) & ~1u;
        SDL_PutAudioStreamData(music_stream, music.data + start, (int)(music.bytes - start));
    }
}
