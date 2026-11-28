/* The mood of the courier: indifferent, curious, hooked or a superfan. */
#include "minimonos.h"

bool hooked(void)
{
    return game.mood >= 2;
}

/* The points of the writer's script, doubled to stay whole: a monkey met or a signature 2, a game 6, a secret 3,
   a question 1. The courier is curious from 6, hooked from 16 and a superfan from 28. */
static int mood_earned(void)
{
    int points = 2 * (monkeys_met() + signatures()) + 6 * games_played() + 3 * secrets_found() + questions_asked();
    return (points >= 6) + (points >= 16) + (points >= 28);
}

static void mood_scene(void)
{
    static const char *const NOTES[3] = { "Mood: curious", "Mood: hooked", "Mood: SUPERFAN" };
    wait(0.4f);
    face(COURIER, FRONT);
    note(NOTES[game.mood - 1]);
    if (game.mood == 1) {
        say(COURIER, "Huh.");
        say(COURIER, "I was meant to be in and out in two minutes. That was a while ago.");
    } else if (game.mood == 2) {
        say(COURIER, "Okay. I'll say it.");
        say(COURIER, "This is the best stop on my route. It isn't even close.");
    } else {
        play_sound(SOUND_FANFARE);
        act(COURIER, &ANIM_COURIER_FRONT_FIDGET3, 1.4f);
        say(COURIER, "That's it. I'm a fan. A big one!");
        say(COURIER, "I want the shirt. Is there a shirt? I will MAKE a shirt!");
        say(SAMU, "Somebody write that down. Shirts.");
    }
}

/* When the points pass two levels at once, the mood jumps, and only the scene of the new level plays. */
bool idle_scene(void)
{
    if (mood_earned() > game.mood) {
        game.mood = mood_earned();
        mood_scene();
        return true;
    }
    return trophy_scene();
}
