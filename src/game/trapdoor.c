/* The rug and the trapdoor: the rug, the trapdoor under it, its keypad, and the way down to room two. */
#include "minimonos.h"

bool act_rug(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (game.rug_moved)
            say(COURIER, "It was hiding a trapdoor. Rugs always know more than they say.");
        else
            say(COURIER, "A rug. It really ties the treehouse together. One corner is curled up.");
        return true;
    case PULL:
        if (game.rug_moved) {
            say(COURIER, "It's fine where it is.");
            return true;
        }
        play_sound(SOUND_RUG);
        game.rug_moved = true;
        wait(0.27f);
        find_secret(&game.secret_trapdoor, "Secret: the way to room 2");
        say(COURIER, "A trapdoor. There is more treehouse under the treehouse.");
        return true;
    case PICK_UP:
        say(COURIER, "It's the size of a small country. But I could pull it.");
        return true;
    case PUSH:
        say(COURIER, "It bunches up. Pulling might work better.");
        return true;
    default:
        return false;
    }
}

/* Going down: the code from the troop card, the ladder, the voices from below, and the credits. */
static void enter(void)
{
    if (game.ended) {
        say(COURIER, "I already did that. It was the best day of my life.");
        return;
    }
    for (int digit = 0; digit < 4; digit++) {
        play_sound(SOUND_CLICK);
        wait(0.3f);
    }
    say(COURIER, "Zero. Two. Five. Six.");
    play_sound(SOUND_DOOR);
    game.trap_open = true;
    trap_opened_at = now;
    wait(1.6f);
    play_sound(SOUND_DISCOVER);
    say(COURIER, "It's open. It's actually open!");
    say(COURIER, "I'm going in. Tell my dispatcher I quit.");

    Actor *courier = things[COURIER].actor;
    walk_to(COURIER, AT_LADDER_TOP);
    courier->visible = false;
    wait(0.3f);
    play_sound(SOUND_DOOR);
    game.trap_open = false;
    trap_opened_at = -1;
    wait(1.3f);

    say(COURIER_BELOW, "There's a whole room down here!");
    say(VOICE_BELOW, "Hey! It isn't finished!");
    say(COURIER_BELOW, "It's beautiful! There are levels on the walls! There's a boss the size of a fridge!");
    say(COURIER_BELOW, "Who cares if it isn't finished? I'm moving in!");
    say(COURIER_BELOW, "Best. Day. Of my life...");
    wait(0.9f);
    game.ended = true;
    play_sound(SOUND_FANFARE);
    credits();

    courier->x = (float)AT_TRAPDOOR_STAND.x;
    courier->y = (float)AT_TRAPDOOR_STAND.y;
    courier->facing = RIGHT;
    courier->visible = true;
    note("Thanks for playing");
}

void try_keypad(void)
{
    if (has(CARD) || game.ended) {
        enter();
    } else {
        say(COURIER, "It wants four digits.");
        say(COURIER, "I try one, two, three, four. It beeps at me. Sadly.");
    }
}

bool act_trapdoor(Verb verb, ThingId with)
{
    if (with == CARD) {
        try_keypad();
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (game.ended)
            say(COURIER, "Room two. I've been down there. I'm not allowed to say what I saw.");
        else
            say(COURIER, "A trapdoor with a keypad. Somebody painted 'ROOM 2' on it.");
        return true;
    case OPEN:
    case USE:
        try_keypad();
        return true;
    case PULL:
        if (has(CARD) || game.ended)
            enter();
        else
            say(COURIER, "Locked. Whatever's in room 2, it isn't finished.");
        return true;
    case TALK_TO:
        say(COURIER, "Hello? Anybody down there?");
        if (game.ended)
            say(VOICE_BELOW, "It still isn't finished!");
        else
            say(VOICE_BELOW, "Come back later!");
        return true;
    default:
        return false;
    }
}

/* The keypad on the trapdoor shows while the trapdoor is shut. */
bool act_keypad(Verb verb, ThingId with)
{
    if (with == CARD) {
        try_keypad();
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "A keypad on a trapdoor. Four digits. Somebody takes room two seriously.");
        return true;
    case USE:
    case PUSH:
    case OPEN:
        try_keypad();
        return true;
    default:
        return false;
    }
}
