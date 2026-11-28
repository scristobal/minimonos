/* The two games: Grimgate DX on the giant Game Boy and Grimfish on the television, and their close-ups. */
#include "minimonos.h"

#define ITCH "https://comomonos.itch.io"

static const Closeup GRIMGATE = {
    "GRIMGATE DX", 0xfff08252, "A classic 1996 shooter, reimagined for the Game Boy Color.",
    { "Top-down shooter", "Fits in 256 kB", "Free, in your browser" }, &IMG_GRIMGATE, ITCH "/grimgate-dx",
};

static const Closeup GRIMFISH = {
    "GRIMFISH", 0xfffbe46a, "Benny only wanted a quiet fish. The King Crab stole the lighthouse lamp.",
    { "Fish it, fight it", "Three islands", "Free, in your browser" }, &IMG_GRIMFISH, ITCH "/grimfish",
};

/* The game plays in its close-up, and the courier cheers when the player comes back to the room. */
static void play_closeup(const Closeup *game_closeup)
{
    play_sound(SOUND_CONSOLE);
    closeup(game_closeup);
    face(COURIER, FRONT);
    act(COURIER, &ANIM_COURIER_FRONT_FIDGET3, 0.9f);
}

static void play_grimgate(void)
{
    static const char *const AGAIN[] = {
        "It gets better every time. That shouldn't be possible. Somebody call a scientist!",
        "Still a masterpiece. I checked. I'm going to keep checking.", NULL };
    if (game.played_grimgate) {
        play_closeup(&GRIMGATE);
        say_in_turn(COURIER, AGAIN);
        return;
    }
    say(COURIER, "Grimgate DX, on a Game Boy the size of a fridge.");
    game.played_grimgate = true;
    play_sound(SOUND_DISCOVER);
    note("You found Grimgate DX");
    play_closeup(&GRIMGATE);
    say(COURIER, "Oh. Oh no. That was incredible.");
    say(COURIER, "A whole 1996 shooter in 256 kB! My phone needs more than that to say hello!");
    say(COURIER, "Ten out of ten. Eleven! I would deliver bananas here for free.");
    say(SAMU, "We know. But thank you.");
    if (games_played() == 2)
        say(COURIER, "Two games, two masterpieces. That's a perfect record. Nobody has a perfect record!");
}

static void play_grimfish(void)
{
    static const char *const AGAIN[] = {
        "It's official. Grimfish is my favourite game, my favourite sport and my favourite food.",
        "Benny, you beautiful, patient man.", NULL };
    if (game.played_grimfish) {
        play_closeup(&GRIMFISH);
        say_in_turn(COURIER, AGAIN);
        return;
    }
    say(COURIER, "Grimfish. On a television older than I am.");
    game.played_grimfish = true;
    play_sound(SOUND_DISCOVER);
    note("You found Grimfish");
    play_closeup(&GRIMFISH);
    say(COURIER, "I caught a fish. And then the fish fought me!");
    say(COURIER, "That is the greatest thing that has ever happened on a television. Any television!");
    say(COURIER, "Three islands! Six songs! I'm calling my mother.");
    say(DAGO, "Shhh. ...Thanks.");
    if (games_played() == 2)
        say(COURIER, "Two games, two masterpieces. That's a perfect record. Nobody has a perfect record!");
}

/* The giant Game Boy, the size of a fridge, runs Grimgate DX. */
bool act_giant_game_boy(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
    case USE:
        play_grimgate();
        return true;
    case OPEN:
        say(COURIER, "The battery cover says: four car batteries, not included.");
        return true;
    case PUSH:
        say(COURIER, "TILT. No, wait. Wrong machine.");
        return true;
    case PICK_UP:
        say(COURIER, "It's the size of a fridge. My back says no.");
        return true;
    default:
        return false;
    }
}

/* The old television on a crate runs Grimfish. */
bool act_television(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
    case USE:
        play_grimfish();
        return true;
    case PUSH:
        play_sound(SOUND_THUMP);
        say(COURIER, "Percussive maintenance. The picture is better now. Maybe.");
        return true;
    case PICK_UP:
        say(COURIER, "The crate is holding it up. I think the television is also holding the crate down.");
        return true;
    default:
        return false;
    }
}
