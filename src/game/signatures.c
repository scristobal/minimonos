/* Signatures: meeting, feeding and asking each monkey. */
#include "minimonos.h"
#include <stdio.h>

bool hungry(ThingId monkey)
{
    return game.monkey[monkey] == HUNGRY;
}

bool has_signed(ThingId monkey)
{
    return game.monkey[monkey] == SIGNED;
}

int signatures(void)
{
    return has_signed(SAMU) + has_signed(DAGO) + has_signed(KARTONES) + has_signed(LOBO);
}

int bananas_left(void)
{
    int eaten = !hungry(SAMU) + !hungry(DAGO) + !hungry(KARTONES) + !hungry(LOBO);
    return 4 - eaten - (game.peeled == PEELED);
}

/* The courier meets a monkey at the first talk or the first banana, whichever comes first. */
void meet(ThingId monkey)
{
    if (game.met[monkey])
        return;
    game.met[monkey] = true;
    char text[64];
    snprintf(text, sizeof text, "You met %s", things[monkey].name);
    play_sound(SOUND_DISCOVER);
    note(text);
}

/* Samu, Dago and Kartones eat a banana from the bunch; Lobo wants his peeled (see lobo.c). */
void feed(ThingId monkey)
{
    if (!hungry(monkey)) {
        say(monkey, "One was plenty. Thanks.");
        return;
    }
    game.monkey[monkey] = FED;
    play_sound(SOUND_PICK);
    if (monkey == SAMU) {
        say(SAMU, "Thanks. I'll trade you: one banana for one free game.");
        say(SAMU, "They're all free anyway, but it's the thought that counts.");
    } else if (monkey == DAGO) {
        say(DAGO, "Bait! ...No, wait. Dinner. Thank you.");
    } else {
        say(KARTONES, "Provisions!");
        say(KARTONES, "The expedition thanks you.");
    }
    play_sound(SOUND_MUNCH);
    const Anim *eating = monkey == SAMU ? &ANIM_SAMU_IDLE_EAT : monkey == DAGO ? &ANIM_DAGO_IDLE_EAT : &ANIM_KARTONES_IDLE_EAT;
    act(monkey, eating, 1.6f);
    meet(monkey);
    if (bananas_left() == 0)
        drop(BANANAS);
}

static void delivered(void)
{
    wait(0.5f);
    play_sound(SOUND_FANFARE);
    face(COURIER, FRONT);
    say(COURIER, "Four bananas, four signatures. Delivery complete.");
    say(SAMU, "Nice work. That makes you one of the troop.");
    drop(SLIP);
    play_sound(SOUND_PICK);
    take(CARD);
    note("You got: a troop card");
    say(COURIER, "A membership card. With a little monkey on it.");
    say(LOBO, "I drew that. Don't bend it.");
    say(SAMU, "The code on the back is for room two. Members only.");
    if (!game.rug_moved) {
        say(COURIER, "Room two? I only see the one room.");
        say(LOBO, "Look under the rug.");
    }
    say(COURIER, "I really want to see what is in room two.");
}

static void sign(ThingId monkey)
{
    if (hungry(monkey)) {
        if (monkey == SAMU)
            say(SAMU, "Banana first. Paperwork after.");
        else if (monkey == DAGO)
            say(DAGO, "Shhh. Banana first.");
        else if (monkey == KARTONES)
            say(KARTONES, "Provisions first. Paperwork after.");
        else
            say(LOBO, "Food first. Then whatever that is.");
        return;
    }
    if (monkey == SAMU && !game.bug_fixed) {
        say(SAMU, "Not now. I've been chasing this bug since lunch.");
        say(SAMU, "Ask me when it is dead.");
        return;
    }
    if (monkey == DAGO && !game.caught) {
        say(DAGO, "I'm not letting go of this rod until something bites.");
        say(DAGO, "Nothing bites.");
        return;
    }
    if (monkey == KARTONES && !game.built) {
        say(KARTONES, "Not while the build is red.");
        if (game.mug == MUG_ON_LAPTOP)
            say(KARTONES, "It runs cool now. But bugs keep flying in at the door.");
        else if (!game.door_open)
            say(KARTONES, "No more bugs. But the machine runs hot. It wants something frozen against it.");
        else
            say(KARTONES, "Bugs keep flying in at the door. And the machine runs hot.");
        return;
    }
    if (!has(PEN)) {
        if (game.asked_pen) {
            say(COURIER, "Still nothing to write with.");
        } else {
            game.asked_pen = true;
            say(COURIER, "I need something to write with. Does anybody here have a pen?");
            say(SAMU, "A pen? We type.");
        }
        return;
    }
    if (game.pen != PEN_INKED) {
        say(COURIER, "It's dry. It has been pinning notes up since the nineties.");
        say(COURIER, "It needs ink. Or anything dark and runny.");
        return;
    }
    game.monkey[monkey] = SIGNED;
    play_sound(SOUND_PICK);
    if (monkey == SAMU) {
        say(SAMU, "There. First thing I've written by hand this year.");
    } else if (monkey == DAGO) {
        say(DAGO, "There. Sorry about the scales.");
    } else if (monkey == KARTONES) {
        say(KARTONES, "Signed. K, for 'classified'.");
    } else {
        say(LOBO, "Hold it still.");
        say(LOBO, "...There. Signed with my foot. It counts.");
    }
    char text[32];
    snprintf(text, sizeof text, "Signatures: %d of 4", signatures());
    note(text);
    if (signatures() == 4)
        delivered();
}

/* Giving the slip or the pen to a monkey, or "Sign here, please." in a conversation. */
void ask_to_sign(ThingId monkey)
{
    if (has_signed(monkey)) {
        say(COURIER, "He already signed. In a monkey's handwriting, which is closer to drawing.");
        return;
    }
    say(COURIER, "Sign here, please.");
    sign(monkey);
}
