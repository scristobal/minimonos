/* The window: Dago, the bait tin, the fireflies, the crab, the lighthouse lamp, the lighthouse, the moon, the bucket,
   Dago's laptop and the window. */
#include "minimonos.h"

/* Seconds of play after the opening before the crab's first round, and between two rounds. */
#define FIRST_ROUND 14
#define BETWEEN_ROUNDS 30
/* The crab runs off this many times as fast as the crab walks. */
#define FLEE_PACE 3

/* The courier gives Dago the tin with the firefly. The fish are by the rocks, so nothing bites in the dark. */
static void bait(void)
{
    if (!game.lighthouse_lit) {
        say(DAGO, "Now that is bait.");
        say(DAGO, "But the fish are out by the rocks, in the dark. No lamp, no fish.");
        return;
    }
    drop(TIN_WITH_FIREFLY);
    say(DAGO, "Now that is bait.");
    say(DAGO, "Shhh. ...Shhh.");
    wait(0.8f);
    play_sound(SOUND_SPLASH);
    wait(1.6f);                 /* Dago's rod jerks, and Dago pulls */
    game.caught = true;
    play_sound(SOUND_DISCOVER);
    say(DAGO, "Got it!");
    say(DAGO, "It's the one that got away. It did not get away.");
    say(COURIER, "Is it going to fight you now?");
    say(DAGO, "Later. First, paperwork.");
}

bool act_dago(Verb verb, ThingId with)
{
    enum { SIGN, CATCHING, WHY_DARK, WORKING_AGAIN, FISHING_ROD, FISH_AND_CODE, BYE };
    if (with == BANANAS) {
        feed(DAGO);
        return true;
    }
    if (with == SLIP || with == PEN) {
        ask_to_sign(DAGO);
        return true;
    }
    if (with == TIN) {
        say(DAGO, "Empty. Like the sea tonight.");
        return true;
    }
    if (with == TIN_WITH_FIREFLY) {
        bait();
        return true;
    }
    if (with == LAMP) {
        say(DAGO, "That's the lighthouse lamp!");
        say(DAGO, "Don't give it to me. Put it back where it goes. Gently.");
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (hooked())
            say(COURIER, "That's Dago. He fishes while his code compiles. The man has figured out life.");
        else
            say(COURIER, "A monkey in a big red cap, fishing out of a window. He looks a lot like the fisherman on the television.");
        return true;
    case PUSH:
        say(COURIER, "It's a long way down, and he hasn't finished the game yet.");
        return true;
    case PICK_UP:
        say(COURIER, "I deliver bananas. I don't collect monkeys.");
        return true;
    case TALK_TO:
        break;
    default:
        return false;
    }

    if (game.greeted[DAGO]) {
        say(DAGO, "Shhh. Hello again.");
    } else {
        game.greeted[DAGO] = true;
        say(DAGO, "Shhh. ...Oh. Hello. I'm Dago.");
        say(DAGO, "I'd shake your hand, but something's nibbling.");
        meet(DAGO);
    }
    for (;;) {
        Menu menu = { 0 };
        if (!has_signed(DAGO))
            unsaid(&menu, SIGN, "Sign here, please.");
        question(&menu, CATCHING, "Catching anything?");
        if (!game.lighthouse_lit)
            question(&menu, WHY_DARK, "Why is the lighthouse dark?");
        else
            question(&menu, WORKING_AGAIN, "The lighthouse is working again.");
        question(&menu, FISHING_ROD, "Is that a real fishing rod?");
        question(&menu, FISH_AND_CODE, "You fish and code at the same time?");
        option(&menu, BYE, "Good luck.");
        switch (choose(&menu)) {
        case SIGN:
            ask_to_sign(DAGO);
            break;
        case CATCHING:
            say(DAGO, "Everything out there is friendly. Until you catch it.");
            say(DAGO, "That's Grimfish. You fish a creature out, you win the fight on the line...");
            say(DAGO, "...and then it lands on the shore and fights YOU.");
            say(DAGO, "Three islands, a living sea, six songs. It's on the TV. Have a go.");
            break;
        case WHY_DARK:
            say(DAGO, "The King Crab stole the lamp.");
            say(DAGO, "It's the plot of the game. It's also what happened.");
            say(DAGO, "Keep an eye on the floor. He likes to gloat.");
            break;
        case WORKING_AGAIN:
            say(DAGO, "I noticed. Now every fish in the sea can see my hook.");
            say(DAGO, "Thanks a lot.");
            break;
        case FISHING_ROD:
            say(DAGO, "It's a broomstick and a shoelace. Don't tell the fish.");
            break;
        case FISH_AND_CODE:
            say(DAGO, "Long builds are the best fishing. I start one, I cast, and I wait for both.");
            say(DAGO, "Some nights I catch a fish. Some nights a bug. Some nights just a cold.");
            break;
        case BYE:
            say(DAGO, "Shhh.");
            return true;
        }
    }
}

/* The bait tin is on Dago's window sill, or empty in the inventory. */
bool act_tin(Verb verb, ThingId with)
{
    if (with)
        return false;
    if (verb == LOOK_AT) {
        if (game.tin == TIN_ON_SILL)
            say(COURIER, "A bait tin. It says WORMS. It contains optimism.");
        else
            say(COURIER, "An empty tin. For bait, if there were bait.");
        return true;
    }
    if (verb == PICK_UP && game.tin == TIN_ON_SILL) {
        say(DAGO, "Take it. The worms resigned.");
        game.tin = TIN_TAKEN;
        take(TIN);
        play_sound(SOUND_PICK);
        return true;
    }
    return false;
}

/* The fireflies in the doorway, while the door is open. The bait tin catches one. */
bool act_fireflies(Verb verb, ThingId with)
{
    if (with == TIN) {
        drop(TIN);
        play_sound(SOUND_PICK);
        say(COURIER, "Got one. It lights the tin up like a very small lighthouse.");
        play_sound(SOUND_PICK);
        take(TIN_WITH_FIREFLY);
        return true;
    }
    if (with == TIN_WITH_FIREFLY) {
        say(COURIER, "One is plenty. It is a small tin.");
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "Fireflies in the doorway. Small, bright, and going nowhere.");
        return true;
    case PICK_UP:
        say(COURIER, "With my hands? They're faster than I am. And they'd be sad.");
        return true;
    default:
        return false;
    }
}

bool act_tin_with_firefly(Verb verb, ThingId with)
{
    if (with || verb != LOOK_AT)
        return false;
    say(COURIER, "A tin with a firefly in it. It glows. It seems fine with the arrangement.");
    return true;
}

/* The pace of the crab's rounds: the speed that room.c gives the crab, before any run. */
static float walk_pace(void)
{
    static float pace;
    if (pace == 0)
        pace = things[CRAB].actor->speed;
    return pace;
}

/* The crab runs to the nearer end of the floor and hides there, when the action is over (see update_crab). */
static void run_off(void)
{
    Actor *crab = things[CRAB].actor;
    Point left = AT_CRAB_LEFT, right = AT_CRAB_RIGHT;
    Point end = crab->x - left.x < right.x - crab->x ? left : right;
    crab->to_x = (float)end.x;
    crab->to_y = (float)end.y;
    crab->speed = FLEE_PACE * walk_pace();
}

bool act_crab(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (game.lamp_taken)
            say(COURIER, "A crab. Just a crab now. An honest, unemployed crab.");
        else
            say(COURIER, "A crab, carrying a lamp far too big for a crab. That can't be his.");
        return true;
    case TALK_TO:
        say(COURIER, "Excuse me. Is that yours?");
        play_sound(SOUND_CRAB);
        mutter(CRAB, "*click click*");
        return true;
    case PICK_UP:
    case USE:
    case PULL:
        if (game.lamp_taken) {
            say(COURIER, "He has nothing left to take. Let him go.");
        } else {
            say(COURIER, "Got you.");
            game.lamp_taken = true;
            play_sound(SOUND_PICK);
            take(LAMP);
            play_sound(SOUND_CRAB);
            mutter(CRAB, "*click click!*");
            say(COURIER, "A lighthouse lamp. I wonder which lighthouse is missing one.");
        }
        run_off();
        return true;
    default:
        return false;
    }
}

/* The crab crosses the floor from one end to the other, then hides between two rounds. The seconds between the
   rounds count only while the player has control. Never blocks: it runs in every frame. */
void update_crab(float seconds)
{
    static float due_in = FIRST_ROUND;  /* seconds of play until the next round */
    static bool from_right;
    Actor *crab = things[CRAB].actor;
    float pace = walk_pace();
    if (!game.crab_due) {
        due_in = FIRST_ROUND;
        return;
    }
    if (crab->visible) {
        if (current_target == CRAB) {
            crab->walking = false;
        } else if (crab->x != crab->to_x || crab->y != crab->to_y) {
            crab->walking = true;
        } else {
            crab->visible = crab->walking = false;
            due_in = BETWEEN_ROUNDS;
        }
        return;
    }
    if (in_control())
        due_in -= seconds;
    if (due_in > 0)
        return;
    Point start = from_right ? AT_CRAB_RIGHT : AT_CRAB_LEFT, end = from_right ? AT_CRAB_LEFT : AT_CRAB_RIGHT;
    from_right = !from_right;
    crab->x = (float)start.x;
    crab->y = (float)start.y;
    crab->to_x = (float)end.x;
    crab->to_y = (float)end.y;
    crab->facing = end.x < start.x ? LEFT : RIGHT;
    crab->speed = pace;
    crab->visible = crab->walking = true;
    due_in = BETWEEN_ROUNDS;
}

bool act_lamp(Verb verb, ThingId with)
{
    if (with == MOON) {
        say(COURIER, "It has its own.");
        return true;
    }
    if (with == GIANT_GAME_BOY) {
        say(COURIER, "It has a backlight. Probably.");
        return true;
    }
    if (with == CRAB) {
        say(COURIER, "He stole it once. I am not giving him a second go.");
        return true;
    }
    if (with || verb != LOOK_AT)
        return false;
    say(COURIER, "The lamp of a lighthouse. Still warm. A little pinched.");
    return true;
}

/* The courier throws the lamp from the window to the top of the lighthouse. */
void relight_lighthouse(void)
{
    say(COURIER, "One lighthouse lamp, returning to sender.");
    drop(LAMP);
    play_sound(SOUND_THROW);
    lamp_thrown_at = now;
    wait(0.75f);
    lamp_thrown_at = -1;
    game.lighthouse_lit = true;
    find_secret(&game.secret_lamp, "Secret: lighthouse keeper");
    wait(0.6f);
    say(DAGO, "The lamp is back!");
    say(DAGO, "Great. Now the fish can see me coming.");
}

/* The lighthouse out at sea, dark until the courier throws the lamp back. */
bool act_lighthouse(Verb verb, ThingId with)
{
    if (with == LAMP) {
        relight_lighthouse();
        return true;
    }
    if (with == TIN_WITH_FIREFLY) {
        say(COURIER, "One firefly is not a lighthouse. It tried, though.");
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (!game.lighthouse_lit && has(LAMP))
            say(COURIER, "A lighthouse with no light. I happen to be holding it.");
        else if (game.lighthouse_lit)
            say(COURIER, "Shining again. You're welcome, sailors.");
        else
            say(COURIER, "A lighthouse with no light. Somebody made off with the lamp.");
        return true;
    case USE:
        say(COURIER, "It's out at sea. My arms are regular length.");
        return true;
    case PICK_UP:
        say(COURIER, "It's a lighthouse.");
        return true;
    default:
        return false;
    }
}

/* The full moon. Poke the moon twice and the one that got away jumps across it. */
bool act_moon(Verb verb, ThingId with)
{
    if (with || verb == WALK_TO || verb == OPEN || verb == CLOSE || verb == GIVE)
        return false;
    if (game.moon_pokes == 0) {
        game.moon_pokes = 1;
        say(COURIER, "A full moon. Big, bright, and awfully close to the window. Something just splashed under it.");
        return true;
    }
    game.moon_pokes = 2;
    play_sound(SOUND_SPLASH);
    fish_jumped_at = now;
    wait(1.5f);
    fish_jumped_at = -1;
    play_sound(SOUND_SPLASH);
    if (find_secret(&game.secret_moon, "Secret: the one that got away")) {
        say(DAGO, "THAT one!");
        say(DAGO, "That's the one that got away. It does this to me every night.");
    } else {
        say(DAGO, "Stop encouraging it.");
    }
    return true;
}

/* Dago's bucket. The caught fish's tail sticks out of the bucket. */
bool act_bucket(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (game.caught)
            say(COURIER, "A bucket with one very large, very annoyed fish in it.");
        else
            say(COURIER, "A bucket of nothing. Dago is having a slow night.");
        return true;
    case PICK_UP:
        if (game.caught)
            say(COURIER, "It has a fish in it now. The fish says no.");
        else
            say(COURIER, "He needs it. Optimism is a kind of bait.");
        return true;
    default:
        return false;
    }
}

bool act_dago_laptop(Verb verb, ThingId with)
{
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        say(COURIER, "A laptop on the window sill. Half the screen is code. The other half is a list of fish he has not caught yet.");
        return true;
    case USE:
        say(DAGO, "Don't. One hand for the rod, one for the keyboard. It's a system.");
        return true;
    case CLOSE:
        say(DAGO, "Leave it open. The fish like the light.");
        return true;
    case PICK_UP:
        say(COURIER, "If it goes out of the window, I am not the one going after it.");
        return true;
    default:
        return false;
    }
}

/* The window without glass: the sea, the moon and the lighthouse. */
bool act_window(Verb verb, ThingId with)
{
    if (with == LAMP) {
        relight_lighthouse();
        return true;
    }
    if (with == TIN_WITH_FIREFLY) {
        say(COURIER, "One firefly is not a lighthouse. It tried, though.");
        return true;
    }
    if (with)
        return false;
    switch (verb) {
    case LOOK_AT:
        if (game.lighthouse_lit)
            say(COURIER, "The sea, a full moon, and a lighthouse doing its job.");
        else
            say(COURIER, "The sea, a full moon, and a lighthouse that has gone dark.");
        return true;
    case CLOSE:
        say(COURIER, "There's no glass. It's more of a hole with ambitions.");
        return true;
    case OPEN:
        say(COURIER, "It doesn't get more open than this.");
        return true;
    default:
        return false;
    }
}
