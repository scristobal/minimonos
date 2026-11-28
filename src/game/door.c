/* The door of the treehouse. While the door is open, the fireflies show in the doorway and bugs fly in. */
#include "minimonos.h"

/* A plain click on the door: the courier tries to leave, and the mood picks the line. */
static void leave(void)
{
    static const char *const NO_SIGNATURES[] = { "Not without my four signatures. My boss counts them.",
        "No signatures, no leaving. I don't make the rules. I just drive the van.", NULL };
    if (!game.door_open) {
        say(COURIER, "It's closed.");
    } else if (game.mood == 0) {
        say_in_turn(COURIER, NO_SIGNATURES);
    } else if (game.mood == 1) {
        say(COURIER, "I should be going. Any minute now. Just not this one.");
    } else if (game.mood == 2) {
        if (signatures() == 4 && !game.ended)
            say(COURIER, "And leave without seeing room two? Not a chance.");
        else
            say(COURIER, "Out there is the rest of my route. In here is this. It isn't a hard choice.");
    } else {
        say(COURIER, "Leave? I haven't even started the fan club.");
    }
}

bool act_door(Verb verb, ThingId with)
{
    if (with == CARD) {
        say(COURIER, "I don't need to show it to leave. I think.");
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "It's a door, it's the way I came in. Also serves as a way out.");
        return true;
    case WALK_TO:
    case USE:
        leave();
        return true;
    case OPEN:
        if (game.door_open) {
            say(COURIER, "It's already open.");
        } else {
            play_sound(SOUND_DOOR);
            game.door_open = true;
        }
        return true;
    case CLOSE:
        if (!game.door_open) {
            say(COURIER, "It's already closed.");
            return true;
        }
        play_sound(SOUND_DOOR);
        game.door_open = false;
        wait(0.5f);
        say(COURIER, "There. No more bugs getting in. The other kind is on its own.");
        if (game.mug == MUG_ON_LAPTOP) {
            try_build();
        } else if (!game.built && !game.told_hot) {
            game.told_hot = true;
            say(KARTONES, "Fewer bugs. Good.");
            say(KARTONES, "Now it only overheats. It wants something frozen against it.");
        }
        return true;
    default:
        return false;
    }
}
