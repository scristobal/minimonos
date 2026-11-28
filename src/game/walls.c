/* The walls: the stuck pixel, the lanterns, the hanging bananas, the carving, the sign, the cork board, the monitor,
   the posters and the shelf of games, where the guide book hides. */
#include "minimonos.h"

bool act_pixel(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "A stuck pixel. On a wooden wall.");
        find_secret(&game.secret_pixel, "Secret: pixel hunter");
        say(COURIER, "Either I have very good eyes, or too much free time.");
        return true;
    case PUSH:
        say(COURIER, "I pressed it. It's still stuck. So am I, a little.");
        return true;
    case PICK_UP:
        say(COURIER, "It's one pixel. It would get lost in my pocket.");
        return true;
    default:
        return false;
    }
}

/* The lantern by the shelf. */
bool act_lantern1(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "Warm, flickery, and definitely not up to code.");
        return true;
    case PICK_UP:
        say(COURIER, "It's keeping the dark out. I'll leave it to it.");
        return true;
    default:
        return false;
    }
}

/* The lantern by Lobo. */
bool act_lantern2(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "Another lantern. Somebody here really trusts a wooden treehouse.");
        return true;
    case PICK_UP:
        say(COURIER, "Hot. Hot hot hot.");
        return true;
    default:
        return false;
    }
}

bool act_hanging_bananas(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "The emergency reserve.");
        return true;
    case PICK_UP:
        say(COURIER, "Too high. And I've carried enough bananas for one day.");
        return true;
    default:
        return false;
    }
}

/* The carving above the door: a monkey with three heads. */
bool act_carving(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked())
            say(COURIER, "The three-headed monkey! I get it now. I didn't get it this morning.");
        else
            say(COURIER, "A carving of a monkey with three heads. Somebody here has a favourite joke.");
        return true;
    case TALK_TO:
        say(COURIER, "Look behind you! A three-headed monkey!");
        say(SAMU, "That one never gets old.");
        return true;
    case PICK_UP:
        say(COURIER, "It's nailed up. And it's looking at me. All of it.");
        return true;
    default:
        return false;
    }
}

bool act_sign(Verb verb, ThingId with)
{
    if (with || verb != LOOK_AT)
        return false;
    if (hooked()) {
        say(COURIER, "Comomonos. Como monos. Like monkeys.");
        say(COURIER, "Four friends making small games for old machines. Best idea anybody ever had.");
    } else {
        say(COURIER, "Comomonos. 'Como monos': like monkeys.");
        say(COURIER, "Four friends making small games for old machines.");
    }
    return true;
}

/* Each look at the cork board reads the next note; a superfan finds one more. */
bool act_board(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT: {
        const char *notes[] = { "'Fix the bug.' Which one? It doesn't say.", "'More crabs.' Underlined twice.",
            "'Fewer crabs.' In different handwriting.", "'256 kB ought to be enough for anybody.'",
            "'Sleep?' With a question mark.", NULL, NULL };
        if (game.mood >= 3)
            notes[5] = "'Shirts.' Underlined three times. That one is mine.";
        say_in_turn(COURIER, notes);
        return true;
    }
    case PICK_UP:
        say(COURIER, "Every note is somebody's promise. I'm not touching those.");
        return true;
    default:
        return false;
    }
}

/* Samu's monitor, with GrimStudio on it. */
bool act_monitor(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked()) {
            say(COURIER, "GrimStudio. They built their own editor. For a Game Boy!");
            say(COURIER, "I can't even build a shelf.");
        } else {
            say(COURIER, "GrimStudio: the editor they built for their Game Boy Color games.");
            say(COURIER, "Sprites, tilesets, songs, levels... a whole factory on one screen.");
        }
        return true;
    case USE:
        say(COURIER, "Last time I touched somebody's build machine, I owed them a keyboard.");
        return true;
    case PUSH:
        say(COURIER, "It weighs more than I do.");
        return true;
    default:
        return false;
    }
}

/* The three posters show made-up adventure games. */
static bool leave_posters(Verb verb)
{
    if (verb != PICK_UP && verb != PULL)
        return false;
    say(COURIER, "They're older than the nails holding them up. I'll leave them be.");
    return true;
}

bool act_poster1(Verb verb, ThingId with)
{
    if (with)
        return false;
    if (verb != LOOK_AT)
        return leave_posters(verb);
    if (hooked())
        say(COURIER, "'The Secret of Banana Island'! I'd play that right now. Does it need a floppy? I'll find a floppy.");
    else
        say(COURIER, "An old poster. 'The Secret of Banana Island'. Pirates, a ghost ship, a rubber chicken. Somebody's childhood.");
    return true;
}

bool act_poster2(Verb verb, ThingId with)
{
    if (with)
        return false;
    if (verb != LOOK_AT)
        return leave_posters(verb);
    if (hooked())
        say(COURIER, "Kentucky Jones! Look at that hat. I'm getting a hat.");
    else
        say(COURIER, "'Kentucky Jones and the Sunken City'. A hat, a whip, a lot of orange. They don't make boxes like that any more.");
    return true;
}

bool act_poster3(Verb verb, ThingId with)
{
    if (with)
        return false;
    if (verb != LOOK_AT)
        return leave_posters(verb);
    if (hooked())
        say(COURIER, "'The Hole'. Space, mystery, purple light. These monkeys have taste.");
    else
        say(COURIER, "'The Hole'. Three astronauts and one very big rock. It looks lonely. And expensive.");
    return true;
}

static void find_guide(void)
{
    play_sound(SOUND_PICK);
    say(COURIER, "A book, behind the boxes. 'The Comomonos.com guide. Full walkthrough.' There is a guide to this place?");
    play_sound(SOUND_PICK);
    game.guide = GUIDE_UNREAD;
    take(GUIDE);
    say(COURIER, "The full walkthrough. I am having that.");
    find_secret(&game.secret_guide, "Secret: the official guide");
}

/* The shelf of big game boxes; the guide book hides at the back. */
bool act_shelf(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked())
            say(COURIER, "Big boxes! Manuals! Code wheels! This shelf is a museum, and I am its best customer.");
        else
            say(COURIER, "A shelf of old game boxes, as big as cereal packets. All adventures. All well loved.");
        if (game.guide == GUIDE_HIDDEN)
            say(COURIER, "There is something in the back.");
        return true;
    case PICK_UP:
    case OPEN:
    case USE:
        if (game.guide == GUIDE_HIDDEN)
            find_guide();
        else
            say(SAMU, "Read the spines. The boxes stay shut.");
        return true;
    case PUSH:
    case PULL:
        if (game.guide == GUIDE_HIDDEN)
            find_guide();
        else
            say(COURIER, "If one falls, they all fall. I've seen what dominoes do.");
        return true;
    default:
        return false;
    }
}
