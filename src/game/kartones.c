/* Kartones's corner: Kartones, his laptop and its build, the Game Boy, the map, the rope, the crate and the gopher. */
#include "minimonos.h"

bool act_kartones(Verb verb, ThingId with)
{
    enum { SIGN, SECRET_PROJECT, WHY_HELMET, LIVINGSTONE, BYE };
    if (with == BANANAS) {
        feed(KARTONES);
        return true;
    }
    if (with == SLIP || with == PEN) {
        ask_to_sign(KARTONES);
        return true;
    }
    if (with == MUG) {
        cool_laptop();
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked())
            say(COURIER, "That's Kartones. He is porting something secret, and I would give a week of tips to know what.");
        else
            say(COURIER, "A monkey in a pith helmet, sitting on a crate and typing as if the jungle depended on it. There is a boomerang on his back.");
        return true;
    case PUSH:
        say(COURIER, "He has a boomerang. Whatever I start, it comes back.");
        return true;
    case PICK_UP:
        say(COURIER, "The expedition is full. He said so before I asked.");
        return true;
    case TALK_TO:
        break;
    default:
        return false;
    }

    if (game.greeted[KARTONES]) {
        say(KARTONES, "Shh. You again.");
    } else {
        game.greeted[KARTONES] = true;
        say(KARTONES, "Shh. Kartones.");
        say(KARTONES, "I am on an expedition. A secret one.");
        meet(KARTONES);
    }
    for (;;) {
        Menu menu = { 0 };
        if (!has_signed(KARTONES))
            unsaid(&menu, SIGN, "Sign here, please.");
        question(&menu, SECRET_PROJECT, "What's the secret project?");
        question(&menu, WHY_HELMET, "Why the helmet?");
        if (game.saw_map)
            question(&menu, LIVINGSTONE, "Doctor Livingstone, I presume?");
        option(&menu, BYE, "Good luck out there.");
        switch (choose(&menu)) {
        case SIGN:
            ask_to_sign(KARTONES);
            break;
        case SECRET_PROJECT:
            say(KARTONES, "I cannot say.");
            say(KARTONES, "I can tell you about Bazel. I could tell you about Bazel until the sun comes up.");
            say(KARTONES, "Or about the gazillion open issues on GitHub. I have opinions on most of them.");
            say(KARTONES, "The rest, you will have to presume.");
            break;
        case WHY_HELMET:
            say(KARTONES, "Research.");
            say(KARTONES, "An explorer got lost in a Spanish jungle in 1986.");
            say(KARTONES, "Somebody has to go back in and find him.");
            break;
        case LIVINGSTONE:
            say(KARTONES, "...");
            say(KARTONES, "Supongo.");
            find_secret(&game.secret_supongo, "Secret: supongo");
            break;
        case BYE:
            say(KARTONES, "Onward.");
            return true;
        }
    }
}

/* The laptop runs a build that almost finishes and starts again, until the build passes. */
bool act_laptop(Verb verb, ThingId with)
{
    static const char *const TABS[] = {
        "Another tab: GitHub. 'Issues: a gazillion open.' He is reading them in order.",
        "A build is running. 'Analyzing: 4,096 targets.' It has been analyzing since I walked in.",
        NULL,
    };
    if (with == MUG) {
        cool_laptop();
        return true;
    }
    if (with == PEN) {
        if (game.mug == MUG_ON_LAPTOP)
            dip_pen();
        else
            say(KARTONES, "Do not touch it. The cache is finally warm.");
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (game.built)
            say(COURIER, "'Passed: 4,096 targets.' Kartones keeps looking at it, in case it changes its mind.");
        else if (game.mug == MUG_ON_LAPTOP)
            say(COURIER, "'Build failed. Cause: bug. Came in by: the door.' It says that thirty-seven times.");
        else if (!game.door_open)
            say(COURIER, "'Build failed. Cause: heat.' The laptop is hot enough to fry a banana. Or to melt an iceberg.");
        else
            say_in_turn(COURIER, TABS);
        return true;
    case USE:
    case PUSH:
        say(KARTONES, "Do not touch it. The cache is finally warm.");
        return true;
    case CLOSE:
        say(KARTONES, "If you close the lid, the build starts again. From the beginning.");
        return true;
    case PICK_UP:
        say(COURIER, "An expedition without its laptop is just a walk.");
        return true;
    default:
        return false;
    }
}

/* The frozen mug against the hot laptop: the laptop cools and the coffee melts. */
void cool_laptop(void)
{
    drop(MUG);
    game.mug = MUG_ON_LAPTOP;
    say(COURIER, "I put the frozen mug against the laptop. It hisses.");
    say(COURIER, "The laptop cools down. The coffee melts. Everybody wins.");
    if (game.door_open) {
        say(KARTONES, "Cooler. Much cooler.");
        say(KARTONES, "It still fails. Bugs keep flying in. Somebody left the door open.");
    } else {
        try_build();
    }
}

/* The build passes when the mug stands on the laptop and the door is shut, at the moment the second comes true. */
void try_build(void)
{
    if (game.built || game.mug != MUG_ON_LAPTOP || game.door_open)
        return;
    game.built = true;
    wait(0.8f);
    play_sound(SOUND_DISCOVER);
    say(KARTONES, "It passed.");
    say(KARTONES, "It has never passed. I do not know what to do with my hands.");
}

/* The Game Boy with a question mark on the screen: Kartones's secret project. */
bool act_game_boy(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked())
            say(COURIER, "The secret project. I'm not asking. I'm not asking. ...What is it, though?");
        else
            say(COURIER, "A Game Boy with a question mark on its screen. Kartones types with one eye on it.");
        return true;
    case USE:
        say(KARTONES, "Not yet.");
        say(KARTONES, "It isn't ready. And it is a secret. Mostly it isn't ready.");
        return true;
    case PICK_UP:
    case PUSH:
        say(KARTONES, "Hands off the expedition.");
        return true;
    default:
        return false;
    }
}

bool act_map(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        game.saw_map = true;
        say(COURIER, "A map of a jungle. A river, a dotted line, a big red X.");
        say(COURIER, "Somebody wrote in the corner: 'Dr. L, supongo?'");
        return true;
    case PICK_UP:
        say(COURIER, "It's pinned down. And I would only get lost in a different place.");
        return true;
    default:
        return false;
    }
}

bool act_rope(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "A coil of rope. For rivers, cliffs, and tying up loose ends.");
        return true;
    case PICK_UP:
        say(KARTONES, "That is expedition rope.");
        return true;
    default:
        return false;
    }
}

bool act_crate(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "An expedition crate. Rope, tins, a mosquito net. Somebody is going somewhere.");
        return true;
    case OPEN:
        say(KARTONES, "Those are the provisions. They are counted.");
        return true;
    case PICK_UP:
        say(COURIER, "I carry bananas, not expeditions.");
        return true;
    default:
        return false;
    }
}

/* The Go gopher on the floor, reaching for the Game Boy. */
bool act_gopher(Verb verb, ThingId with)
{
    if (with == BANANAS) {
        say(COURIER, "It is stuffed already.");
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked())
            say(COURIER, "The Go gopher! It wants that Game Boy as much as I do. Keep stretching, little one.");
        else
            say(COURIER, "A blue gopher. It keeps reaching for that Game Boy. It keeps not reaching it.");
        return true;
    case PICK_UP:
    case USE:
    case PUSH:
    case PULL:
        say(KARTONES, "Careful. That is the most dangerous animal on this expedition.");
        return true;
    case TALK_TO:
        say(COURIER, "It only speaks Go. I only speak deliveries.");
        return true;
    default:
        return false;
    }
}
