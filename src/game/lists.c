/* The four counters of the top bar and their lists, and the secrets. The lists give hints only after the
   courier has read the guide book. */
#include "minimonos.h"

int monkeys_met(void)
{
    return game.met[SAMU] + game.met[DAGO] + game.met[KARTONES] + game.met[LOBO];
}

int games_played(void)
{
    return game.played_grimgate + game.played_grimfish;
}

int secrets_found(void)
{
    return game.secret_duck + game.secret_pixel + game.secret_moon + game.secret_lamp + game.secret_supongo +
           game.secret_trapdoor + game.secret_guide + game.secret_screens;
}

bool find_secret(bool *found, const char *text)
{
    if (*found)
        return false;
    *found = true;
    play_sound(SOUND_DISCOVER);
    note(text);
    return true;
}

Counter counter(int index)
{
    bool room_two = game.rug_moved || game.ended;
    switch (index) {
    case 0: return (Counter){ "Signatures", "SIGNATURES", &IMG_MONKEY, signatures(), 4 };
    case 1: return (Counter){ "Games", "GAMES", &IMG_CART, games_played(), 2 };
    case 2: return (Counter){ "Secrets", "SECRETS", &IMG_STAR, secrets_found(), 8 };
    default:
        return (Counter){ room_two ? "Room 2" : "Something else", room_two ? "ROOM 2" : "SOMETHING ELSE",
                          game.ended ? &IMG_TROPHY : &IMG_QUESTION, 0, 0 };
    }
}

static const char *samu_row(bool read)
{
    if (has_signed(SAMU)) return "Samu: signed.";
    if (!read) return "Samu: not yet.";
    if (hungry(SAMU)) return "Samu: he wants his banana first.";
    if (!game.bug_fixed) return "Samu: a bug has him. The fix is in this room.";
    if (!has(PEN)) return "Samu: he would sign. With what, though?";
    if (game.pen != PEN_INKED) return "Samu: he would sign. The pen is dry.";
    return "Samu: he will sign now. Hand him the slip.";
}

static const char *dago_row(bool read)
{
    if (has_signed(DAGO)) return "Dago: signed.";
    if (!read) return "Dago: not yet.";
    if (hungry(DAGO)) return "Dago: he wants his banana first.";
    if (!game.caught && game.lighthouse_lit) return "Dago: nothing bites. He needs bait that glows.";
    if (!game.caught) return "Dago: too dark to fish. Mind the crab.";
    if (!has(PEN)) return "Dago: he would sign. With what, though?";
    if (game.pen != PEN_INKED) return "Dago: he would sign. The pen is dry.";
    return "Dago: he will sign now. Hand him the slip.";
}

static const char *kartones_row(bool read)
{
    if (has_signed(KARTONES)) return "Kartones: signed.";
    if (!read) return "Kartones: not yet.";
    if (hungry(KARTONES)) return "Kartones: he wants his banana first.";
    if (!game.built && game.mug != MUG_ON_LAPTOP) return "Kartones: his laptop runs hot. It wants ice.";
    if (!game.built) return "Kartones: bugs keep flying in at the door.";
    if (!has(PEN)) return "Kartones: he would sign. With what, though?";
    if (game.pen != PEN_INKED) return "Kartones: he would sign. The pen is dry.";
    return "Kartones: he will sign now. Hand him the slip.";
}

static const char *lobo_row(bool read)
{
    if (has_signed(LOBO)) return "Lobo: signed.";
    if (!read) return "Lobo: not yet.";
    if (hungry(LOBO) && game.lobo_asked) return "Lobo: he cannot peel his banana himself.";
    if (hungry(LOBO)) return "Lobo: he wants his banana first.";
    if (!has(PEN)) return "Lobo: he would sign. With what, though?";
    if (game.pen != PEN_INKED) return "Lobo: he would sign. The pen is dry.";
    return "Lobo: he will sign now. Hand him the slip.";
}

/* A row of a secret: what was found, or the hint once the guide book is read, or ??? */
static Row secret_row(bool found, const char *text, const char *hint, bool read)
{
    return (Row){ found, found ? text : read ? hint : "???" };
}

int list_rows(int index, Row rows[])
{
    bool read = game.guide == GUIDE_READ;
    switch (index) {
    case 0:
        rows[0] = (Row){ has_signed(SAMU), samu_row(read) };
        rows[1] = (Row){ has_signed(DAGO), dago_row(read) };
        rows[2] = (Row){ has_signed(KARTONES), kartones_row(read) };
        rows[3] = (Row){ has_signed(LOBO), lobo_row(read) };
        return 4;
    case 1:
        rows[0] = (Row){ game.played_grimgate, game.played_grimgate ? "Grimgate DX: played. A shooter in 256 kB."
                         : read ? "Grimgate DX: on the giant Game Boy." : "Grimgate DX: not played yet." };
        rows[1] = (Row){ game.played_grimfish, game.played_grimfish ? "Grimfish: played. Catch it, then fight it."
                         : read ? "Grimfish: it is on the television." : "Grimfish: not played yet." };
        return 2;
    case 2:
        rows[0] = secret_row(game.secret_duck, "The senior engineer: the duck answered.",
                             "Somebody by the monitor says nothing. Or does it?", read);
        rows[1] = secret_row(game.secret_pixel, "Pixel hunter: one stuck pixel, on wood.",
                             "Walls are not supposed to have stuck pixels.", read);
        rows[2] = secret_row(game.secret_moon, "The one that got away: over the moon.",
                             "I saw something splash under the moon... twice!", read);
        rows[3] = secret_row(game.secret_lamp, "Lighthouse keeper: the lamp is back.", "That crab's lamp is not his.", read);
        rows[4] = secret_row(game.secret_supongo, "Supongo: Doctor Livingstone, he presumes.",
                             "X always marks the spot. Or ask someone who knows.", read);
        rows[5] = secret_row(game.secret_trapdoor, "The way to room 2: it was under the rug.",
                             "Rugs always know more than they say.", read);
        rows[6] = secret_row(game.secret_guide, "The official guide: 500 pages, unread.",
                             "The shelf of games has something at the back.", read);
        rows[7] = secret_row(game.secret_screens, "Region free: four old screens, all tried.",
                             "Lobo's old consoles all still switch on.", read);
        return 8;
    default: {
        bool code = has(CARD) || game.ended;
        rows[0] = (Row){ game.rug_moved, game.rug_moved ? "A trapdoor, under the rug. It says ROOM 2."
                         : read ? "There is more treehouse than this." : "???" };
        rows[1] = (Row){ code, code ? "The code: on the back of the troop card." : !read ? "???"
                         : game.rug_moved ? "The keypad wants four digits. Members know." : "Four signatures make a member." };
        rows[2] = (Row){ game.ended, game.ended ? "He went down. He may not say what he saw."
                         : read ? "What is down there? Nobody will say." : "???" };
        return 3;
    }
    }
}
