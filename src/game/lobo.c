/* Lobo's corner: Lobo, his level sketches, the old consoles and the cartridges. */
#include "minimonos.h"

/* Lobo wants his banana peeled, because both thumbs are busy. Fed, he beats the boss. */
static void eat(void)
{
    drop(PEELED_BANANA);
    say(COURIER, "Open wide.");
    play_sound(SOUND_MUNCH);
    wait(1.2f);
    game.monkey[LOBO] = FED;
    game.peeled = EATEN;
    say(LOBO, "Mmf. Thanks.");
    say(LOBO, "Wait. Wait wait wait.");
    say(LOBO, "...Got him. Boss is down.");
    meet(LOBO);
    if (bananas_left() == 0)
        drop(BANANAS);
}

bool act_lobo(Verb verb, ThingId with)
{
    enum { SIGN, PLAYING, HARDWARE, WHAT_YOU_DO, ADVICE, BYE };
    if (with == BANANAS) {
        if (!hungry(LOBO)) {
            say(LOBO, "One was plenty. Thanks.");
        } else if (game.peeled == PEELED) {
            say(LOBO, "Not the bunch. The peeled one.");
        } else {
            game.lobo_asked = true;
            say(LOBO, "Thanks. Peel it for me? Both thumbs are busy.");
        }
        return true;
    }
    if (with == PEELED_BANANA) {
        eat();
        return true;
    }
    if (with == SLIP || with == PEN) {
        ask_to_sign(LOBO);
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked())
            say(COURIER, "That's Lobo. He draws the levels. He hasn't blinked since I came in, and now neither have I.");
        else
            say(COURIER, "A monkey on a floor cushion, wired into a console older than I am. He hasn't blinked since I came in.");
        return true;
    case PUSH:
        say(COURIER, "He's in the middle of a level. I would be starting a war.");
        return true;
    case PICK_UP:
        say(COURIER, "He's plugged in. I'd have to carry the console too.");
        return true;
    case TALK_TO:
        break;
    default:
        return false;
    }

    if (game.greeted[LOBO]) {
        say(LOBO, "One second. ...Okay. You again.");
    } else {
        game.greeted[LOBO] = true;
        if (!hungry(LOBO))
            say(LOBO, "One second. Victory screen.");   /* the boss is already beaten */
        else
            say(LOBO, "One second. Boss.");
        say(LOBO, "...Okay. Lobo. Like in the comics, not like in the forest.");
        meet(LOBO);
    }
    for (;;) {
        Menu menu = { 0 };
        if (!has_signed(LOBO))
            unsaid(&menu, SIGN, "Sign here, please.");
        question(&menu, PLAYING, "What are you playing?");
        question(&menu, HARDWARE, "That's a lot of old hardware.");
        question(&menu, WHAT_YOU_DO, "What do you do here?");
        question(&menu, ADVICE, "Any advice for a visitor?");
        option(&menu, BYE, "I'll let you play.");
        switch (choose(&menu)) {
        case SIGN:
            ask_to_sign(LOBO);
            break;
        case PLAYING:
            say(LOBO, "Everything. In release order.");
            say(LOBO, "I'm up to 1989. Don't spoil the nineties for me.");
            break;
        case HARDWARE:
            say(LOBO, "Japanese. Eighties and nineties. Nobody makes plastic like this any more.");
            say(LOBO, "This one needs a cartridge, a converter, another converter and a prayer.");
            say(LOBO, "I have three. One to play, one for parts, and one in case.");
            break;
        case WHAT_YOU_DO:
            say(LOBO, "Art and levels.");
            say(LOBO, "Corridors, lava, a door that needs a key you already walked past. I grew up strafing around Quake.");
            say(LOBO, "Everything else I know about level design, I learned from a cartridge.");
            break;
        case ADVICE:
            say(LOBO, "Every good level has secrets. Click on everything. Pull things. Look at things twice.");
            if (game.lamp_taken)
                say(LOBO, "And that crab's lamp was never his. But you know that.");
            else
                say(LOBO, "And if a crab walks by with something shiny, it isn't his.");
            break;
        case BYE:
            say(LOBO, "Don't touch the save file.");
            return true;
        }
    }
}

bool act_sketches(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked()) {
            say(COURIER, "Lobo's levels, on graph paper. Every corridor has a reason. Every door has teeth.");
            say(COURIER, "I want to get lost in all of them.");
        } else {
            say(COURIER, "Lobo's levels, on graph paper. Corridors, a lava pit, a door marked SECRET.");
            say(COURIER, "He has drawn teeth on everything. Even the doors.");
        }
        return true;
    case PICK_UP:
        say(COURIER, "They're pinned up for a reason. Probably so nobody walks into the lava.");
        return true;
    default:
        return false;
    }
}

/* Switches to the next look: 1 green Game Boy, 2 red Virtual Boy, 3 office computer, 4 amber, then back to 0, the
   game's colours. Returns true when the switch completes a full round for the first time. */
static bool next_screen(void)
{
    game.look = game.look == 4 ? 0 : game.look + 1;
    play_sound(SOUND_CONSOLE);
    if (game.look)
        game.seen_look[game.look] = true;
    if (game.look == 0 && game.seen_look[1] && game.seen_look[2] && game.seen_look[3] && game.seen_look[4])
        return find_secret(&game.secret_screens, "Secret: region free");
    return false;
}

/* Each console switches the screen to the look of an old machine. */
bool act_consoles(Verb verb, ThingId with)
{
    /* only the first look mentions the switch */
    static const char *const LOOKS[] = {
        "Everything here is older than I am, and all of it still works. I could switch one on.",
        "A handheld that eats six batteries in three hours. Lobo owns four of them.",
        "A console from 1983, with a cartridge standing in it. The label is in Japanese.",
        NULL,
    };
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say_in_turn(COURIER, LOOKS);
        return true;
    case USE: {
        bool full_round = next_screen();
        wait(0.4f);
        switch (game.look) {
        case 1:
            say(COURIER, "I flick the switch on the grey brick. Four shades of green.");
            break;
        case 2:
            say(COURIER, "The red one on legs. Everything is red now. My eyes have filed a complaint.");
            break;
        case 3:
            say(COURIER, "A beige box from an office. Four colours, and two of them are pink and turquoise.");
            break;
        case 4:
            say(COURIER, "A monitor the colour of marmalade. I could do my taxes on this.");
            break;
        default:
            say(COURIER, "And back to all the colours at once.");
        }
        if (full_round)
            say(LOBO, "You tried every one of them. Now you understand me.");
        return true;
    }
    case OPEN:
        say(LOBO, "It's region-locked. So am I.");
        return true;
    case PICK_UP:
    case PUSH:
        say(LOBO, "Look with your eyes.");
        return true;
    default:
        return false;
    }
}

bool act_cartridges(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "A tower of cartridges. He has blown into every single one of them.");
        return true;
    case PICK_UP:
        say(LOBO, "Those are in release order.");
        return true;
    case PUSH:
        say(COURIER, "If that tower falls, I am leaving the country.");
        return true;
    default:
        return false;
    }
}
