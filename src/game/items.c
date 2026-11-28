/* The items: the bananas, the peeled banana, the delivery slip, the troop card, the guide book and the trophy. */
#include "minimonos.h"
#include <stdio.h>

/* The bunch: one banana per monkey. The name shows how many are left (see room.c). */
bool act_bananas(Verb verb, ThingId with)
{
    if (with == GIANT_GAME_BOY) {
        say(COURIER, "It takes batteries. Enormous ones. Not bananas.");
        return true;
    }
    if (with == DUCK) {
        say(COURIER, "He's more of a bread person.");
        return true;
    }
    if (with == CRAB) {
        say(COURIER, "He already has something shinier.");
        return true;
    }
    if (with == MOON) {
        say(COURIER, "Too far. And I'd need a much bigger banana.");
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT: {
        char text[80];
        snprintf(text, sizeof text, "A delivery for 'Comomonos'. %d to go. One per monkey.", SDL_max(bananas_left(), 1));
        say(COURIER, text);
        return true;
    }
    case OPEN:
        if (!game.lobo_asked || game.peeled != NOT_PEELED || !hungry(LOBO)) {
            say(COURIER, "They come pre-wrapped. Nature thought of everything.");
            return true;
        }
        /* the bunch loses one banana at once; the peeled banana enters the inventory after the line */
        game.peeled = PEELED;
        say(COURIER, "One banana, unwrapped.");
        play_sound(SOUND_PICK);
        take(PEELED_BANANA);
        if (bananas_left() == 0)
            drop(BANANAS);
        return true;
    case PICK_UP:
        say(COURIER, "Already carrying them. My back keeps reminding me.");
        return true;
    default:
        return false;
    }
}

/* The banana that the courier peeled for Lobo, whose thumbs are busy. */
bool act_peeled_banana(Verb verb, ThingId with)
{
    if (with == SAMU || with == DAGO || with == KARTONES) {
        say(COURIER, "That one is Lobo's. He can't peel his own.");
        return true;
    }
    if (with)
        return false;
    if (verb == LOOK_AT) {
        say(COURIER, "A peeled banana. It won't keep. Neither will I.");
        return true;
    }
    return false;
}

/* The delivery slip: four boxes, one signature per monkey. */
bool act_slip(Verb verb, ThingId with)
{
    static const char *const LOOKS[5] = {
        "The delivery slip. Four boxes, four monkeys, no signatures.",
        "The delivery slip. One signature. Three to go.",
        "The delivery slip. Two signatures. Halfway.",
        "The delivery slip. Three signatures. One monkey to go.",
        "The delivery slip. Four signatures. I have never been prouder of a piece of paper.",
    };
    if (with == PEN) {
        if (game.pen == PEN_INKED) {
            say(COURIER, "I'm not the one who signs. They are.");
        } else {
            say(COURIER, "It's dry. It has been pinning notes up since the nineties.");
            say(COURIER, "It needs ink. Or anything dark and runny.");
        }
        return true;
    }
    if (with || verb != LOOK_AT)
        return false;
    say(COURIER, LOOKS[signatures()]);
    return true;
}

/* The troop card: the courier is member number five. The code for room two is on the back. */
bool act_card(Verb verb, ThingId with)
{
    if (with == SAMU || with == DAGO || with == KARTONES || with == LOBO) {
        say(COURIER, "They know. They gave it to me.");
        return true;
    }
    if (with || verb != LOOK_AT)
        return false;
    if (hooked())
        say(COURIER, "My troop card. Member number five! The code on the back says 0256. I'm going to laminate it.");
    else
        say(COURIER, "Comomonos troop card. Member number five. On the back, in pencil: 0256.");
    return true;
}

/* The official guide book, 500 pages. Reading the guide after finding everything crashes the game. */
bool act_guide(Verb verb, ThingId with)
{
    /* the courier's answers to the first requests to read the guide, in order; the next request reads the summary */
    static const char *const REFUSALS[4] = {
        "It's 500 pages, I don't have time to read that.",
        "Still 500 pages. I counted. No.",
        "Are you sure you want to spoil the fun?",
        "Really, really sure? You can't un-read a walkthrough.",
    };
    if (with == SAMU || with == DAGO || with == KARTONES || with == LOBO) {
        say(COURIER, "They wrote it. They know how it ends.");
        return true;
    }
    if (with || (verb != LOOK_AT && verb != OPEN))
        return false;
    if (game.trophy == GOLDEN_TROPHY) {
        say(COURIER, "I have done everything. One peek cannot hurt now.");
        wait(0.5f);
        play_sound(SOUND_NOPE);
        crash();
    }
    if (game.guide == GUIDE_READ) {
        say(COURIER, "I read the summary. The hints are in the lists at the top.");
        return true;
    }
    game.guide_tries++;
    if (game.guide_tries <= 4) {
        say(COURIER, REFUSALS[game.guide_tries - 1]);
        return true;
    }
    game.guide = GUIDE_READ;
    say(COURIER, "Fine. Just the summary at the back.");
    say(COURIER, "...Oh. That explains a lot.");
    play_sound(SOUND_DISCOVER);
    note("Hints: in the lists at the top");
    return true;
}

/* The trophy of a finished game: golden without hints, plastic with the guide. */
bool act_trophy(Verb verb, ThingId with)
{
    if (with || verb != LOOK_AT)
        return false;
    if (game.trophy == GOLDEN_TROPHY)
        say(COURIER, "A golden cup. 'Found everything. No hints.' I am never putting it down.");
    else
        say(COURIER, "A plastic cup. It says 'Participant'. I know what I did.");
    return true;
}
