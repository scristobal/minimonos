/* Samu's desk: Samu, the rubber duck, the mug and the pen. */
#include "minimonos.h"

bool act_samu(Verb verb, ThingId with)
{
    enum { TURN_IT_OFF, SIGN, WORKING_ON, MONITOR_TOPIC, WHY_COMOMONOS, WHY_ARMOUR, BYE };
    if (with == BANANAS) {
        feed(SAMU);
        return true;
    }
    if (with == SLIP || with == PEN) {
        ask_to_sign(SAMU);
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked())
            say(COURIER, "That's Samu. He builds the tools AND the game. In armour! I have never been that productive in my life.");
        else
            say(COURIER, "A monkey in a marine's helmet and armour, typing very fast. He looks a lot like the soldier on the big Game Boy.");
        return true;
    case PUSH:
        say(COURIER, "He's in the zone. You don't push someone who's in the zone.");
        return true;
    case PICK_UP:
        say(COURIER, "He's welded to that keyboard. Possibly literally.");
        return true;
    case TALK_TO:
        break;
    default:
        return false;
    }

    if (game.greeted[SAMU]) {
        say(SAMU, "Back again?");
    } else {
        game.greeted[SAMU] = true;
        say(SAMU, "Hi. Samu. One second, I'm chasing a bug.");
        say(SAMU, "...There. Gone. It was a feature all along.");
        meet(SAMU);
    }
    for (;;) {
        Menu menu = { 0 };
        if (game.duck_talks >= 3 && !game.bug_fixed)
            question(&menu, TURN_IT_OFF, "Have you tried turning it off and on again?");
        if (!has_signed(SAMU))
            unsaid(&menu, SIGN, "Sign here, please.");
        question(&menu, WORKING_ON, "What are you working on?");
        question(&menu, MONITOR_TOPIC, "What's on the monitor?");
        question(&menu, WHY_COMOMONOS, "Why 'Comomonos'?");
        question(&menu, WHY_ARMOUR, "Why the armour?");
        option(&menu, BYE, "I'll let you work.");
        switch (choose(&menu)) {
        case TURN_IT_OFF:
            game.bug_fixed = true;
            say(SAMU, "That's the duck's answer.");
            say(SAMU, "...It worked.");
            say(SAMU, "I hate it when he's right. Take the coffee, it's frozen anyway. I'm switching to bananas.");
            break;
        case SIGN:
            ask_to_sign(SAMU);
            break;
        case WORKING_ON:
            say(SAMU, "Grimgate DX. A classic 1996 shooter, reimagined for the Game Boy Color.");
            say(SAMU, "Top-down, loud, and the whole thing fits in 256 kB.");
            say(SAMU, "It's running on the big Game Boy over there. Go and try it.");
            break;
        case MONITOR_TOPIC:
            say(SAMU, "GrimStudio. Our own editor for Game Boy Color games.");
            say(SAMU, "Sprites, tilesets, songs, levels, a debugger...");
            say(SAMU, "We built tools to build the game. Then the tools wanted tools.");
            break;
        case WHY_COMOMONOS:
            say(SAMU, "Como monos. It's Spanish for 'like monkeys'.");
            say(SAMU, "It describes how we work. And, well... look around.");
            break;
        case WHY_ARMOUR:
            say(SAMU, "It's the Warden's. The hero of Grimgate DX.");
            say(SAMU, "I put it on for the hard bugs. It doesn't help, but I feel braver.");
            break;
        case BYE:
            say(SAMU, "Mind the cables.");
            return true;
        }
    }
}

bool act_duck(Verb verb, ThingId with)
{
    enum { GO_ON, GIVE_UP };
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "A rubber duck. Every programmer's most patient coworker. You're supposed to talk to them.");
        return true;
    case PICK_UP:
        say(SAMU, "The duck stays. He's senior staff.");
        return true;
    case PUSH:
        play_sound(SOUND_QUACK);
        say(COURIER, "Squeak.");
        return true;
    case TALK_TO:
        break;
    default:
        return false;
    }

    if (game.duck_talks >= 3) {
        say(COURIER, "Fine. I have a problem and I need your help.");
    } else {
        say(COURIER, "Hello, duck.");
        mutter(DUCK, "...");
        Menu first = { 0 };
        option(&first, GO_ON, "So. I hear you're good with bugs.");
        option(&first, GIVE_UP, "I give up. It's a rubber duck.");
        if (choose(&first) == GIVE_UP)
            return true;
        mutter(DUCK, "...");
        Menu second = { 0 };
        option(&second, GO_ON, "Fine. I have a problem and I need your help.");
        option(&second, GIVE_UP, "I give up. It's a rubber duck.");
        if (choose(&second) == GIVE_UP)
            return true;
    }
    game.duck_talks = 3;
    play_sound(SOUND_QUACK);
    say(DUCK, "Have you tried turning it off and on again?");
    if (find_secret(&game.secret_duck, "Secret: the senior engineer"))
        say(SAMU, "He does that. Best programmer we have.");
    return true;
}

/* The mug is on Samu's desk, in the inventory, or on Kartones's laptop. */
bool act_mug(Verb verb, ThingId with)
{
    if (with == PEN) {
        if (game.mug == MUG_ON_DESK && !game.bug_fixed)
            say(SAMU, "Not in my coffee.");
        else
            dip_pen();
        return true;
    }
    if (with == SAMU) {
        say(SAMU, "Keep it. I am on bananas now.");
        return true;
    }
    if (with == LANTERN1 || with == LANTERN2) {
        say(COURIER, "A flame would crack the mug. It needs to stand against something hot.");
        return true;
    }
    if (with == MONITOR || with == TELEVISION || with == GIANT_GAME_BOY || with == DAGO_LAPTOP) {
        say(COURIER, "Warm. Not hot enough. It would take a machine that is really suffering.");
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (game.mug != MUG_ON_LAPTOP)
            say(COURIER, "Coffee. Frozen solid. Possibly structural.");
        else if (game.pen == PEN_INKED)
            say(COURIER, "It is doing more good there than it ever did as coffee.");
        else
            say(COURIER, "The coffee has melted. Dark, runny and very nearly ink.");
        return true;
    case PICK_UP:
        if (game.mug == MUG_ON_LAPTOP) {
            say(KARTONES, "Leave it. The build needs it.");
        } else if (game.mug == MUG_IN_POCKET) {
            return false;
        } else if (!game.bug_fixed) {
            say(COURIER, "Samu won't let go of that coffee until his bug is gone. Programmers always know where their coffee is.");
        } else {
            say(SAMU, "Go on. It froze in March. That window has no glass.");
            play_sound(SOUND_PICK);
            game.mug = MUG_IN_POCKET;
            take(MUG);
        }
        return true;
    default:
        return false;
    }
}

/* The pen is pinned to the cork board, or in the inventory, dry or inked. */
bool act_pen(Verb verb, ThingId with)
{
    if (with == MUG) {
        if (game.mug == MUG_ON_DESK && !game.bug_fixed)
            say(SAMU, "Not in my coffee.");
        else
            dip_pen();
        return true;
    }
    if (with)
        return false;
    if (verb == LOOK_AT) {
        if (game.pen == PEN_ON_BOARD)
            say(COURIER, "A pen, stuck through a note like a pin. The note says: 'Buy pens.'");
        else if (game.pen == PEN_DRY)
            say(COURIER, "A pen. Dry as a build log.");
        else
            say(COURIER, "A pen full of thawed coffee. It writes brown, but it writes.");
        return true;
    }
    if (verb == PICK_UP && game.pen == PEN_ON_BOARD) {
        game.pen = PEN_DRY;
        say(COURIER, "It has been holding that note up for years. It can retire.");
        play_sound(SOUND_PICK);
        take(PEN);
        return true;
    }
    return false;
}

void dip_pen(void)
{
    if (game.pen == PEN_INKED) {
        say(COURIER, "It's full. Any more and it's a spoon.");
        return;
    }
    if (game.mug != MUG_ON_LAPTOP) {
        play_sound(SOUND_CLICK);
        if (game.tried_ice) {
            say(COURIER, "Still solid. It needs to stand against something hot.");
        } else {
            say(COURIER, "The pen bounces off. The coffee is frozen solid.");
            say(COURIER, "It would make fine ink, if it were a liquid.");
        }
        game.tried_ice = true;
        return;
    }
    game.pen = PEN_INKED;
    play_sound(SOUND_SPLASH);
    say(COURIER, "I dip the pen in the melted coffee.");
    say(COURIER, "It writes! In brown. A signature is a signature.");
}
