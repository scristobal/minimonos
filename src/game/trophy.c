/* The trophy scene: everything done, with or without the guide book. */
#include "minimonos.h"

bool everything_done(void)
{
    return game.ended && signatures() == 4 && games_played() == 2 && secrets_found() == 8;
}

bool trophy_scene(void)
{
    if (game.trophy != NO_TROPHY || !everything_done())
        return false;
    game.trophy = game.guide == GUIDE_READ ? PLASTIC_TROPHY : GOLDEN_TROPHY;
    wait(0.6f);
    face(COURIER, FRONT);
    if (game.trophy == GOLDEN_TROPHY) {
        play_sound(SOUND_FANFARE);
        say(NARRATOR, "Everything done, and not one hint. You are the real thing.");
        play_sound(SOUND_PICK);
        take(TROPHY);
        note("You got: the golden trophy");
        say(COURIER, "Did you hear that? The real thing. Me!");
    } else {
        say(NARRATOR, "You \"completed\" the game. \"Good job.\"");
        play_sound(SOUND_PICK);
        take(TROPHY);
        note("You got: a participation trophy");
        say(COURIER, "Next time I won't read the guide book.");
    }
    return true;
}
