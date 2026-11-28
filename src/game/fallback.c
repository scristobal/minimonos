/* The actions with no special answer. */
#include "minimonos.h"

void fallback(Verb verb, ThingId target, ThingId item)
{
    static const char *const LOOK[2][2] = { { "Nothing special about it.", NULL },
        { "Nothing special about it. Which, in here, makes it special.", NULL } };
    static const char *const PICK[2][4] = { { "I can't pick that up.", "That stays where it is.", "My pockets have limits.", NULL },
        { "I can't pick that up. It belongs here. Everything here belongs here.", "That stays where it is. It's perfect where it is.",
          "My pockets are full of wonder already.", NULL } };
    static const char *const USES[2][3] = { { "I don't know how to use that.", "That doesn't do anything.", NULL },
        { "I don't know how to use that. Yet!", "That doesn't do anything. I love that it doesn't.", NULL } };
    static const char *const OPENS[2][2] = { { "It doesn't open.", NULL }, { "It doesn't open. I respect its privacy.", NULL } };
    static const char *const CLOSES[2][2] = { { "It doesn't close.", NULL }, { "It doesn't close. Good. Never close.", NULL } };
    static const char *const BUDGE[2][3] = { { "It won't budge.", "I'd rather not.", NULL },
        { "It won't budge. Solid craftsmanship!", "I'd rather not. What if I break the magic?", NULL } };
    static const char *const TALK[2][2] = { { "It doesn't have much to say.", NULL },
        { "It doesn't have much to say. I do, though. I love it here.", NULL } };
    static const char *const COMBINE[2][3] = { { "Those don't go together.", "That doesn't work.", NULL },
        { "Those don't go together. Somebody should make a game where they do.", "That doesn't work. Nice try, me.", NULL } };
    int late = hooked();

    if (item && verb != GIVE) {
        say_in_turn(COURIER, COMBINE[late]);
    } else if (item) {
        bool character = things[target].actor != NULL;
        if (character)
            say(COURIER, late ? "I don't think he wants that. I would." : "I don't think he wants that.");
        else
            say(COURIER, late ? "I don't think it wants that. I would." : "I don't think it wants that.");
    } else {
        switch (verb) {
        case LOOK_AT: say_in_turn(COURIER, LOOK[late]); break;
        case PICK_UP: say_in_turn(COURIER, PICK[late]); break;
        case USE: say_in_turn(COURIER, USES[late]); break;
        case OPEN: say_in_turn(COURIER, OPENS[late]); break;
        case CLOSE: say_in_turn(COURIER, CLOSES[late]); break;
        case PUSH: case PULL: say_in_turn(COURIER, BUDGE[late]); break;
        case TALK_TO: say_in_turn(COURIER, TALK[late]); break;
        case GIVE: say(COURIER, "Give what? I should pick something from my pockets first."); break;
        default: break;
        }
    }
}
