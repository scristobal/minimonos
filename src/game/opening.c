/* The opening: the door opens, and the courier comes in with four bananas. */
#include "minimonos.h"

void opening(void)
{
    game.door_open = false;
    wait(0.6f);
    play_sound(SOUND_DOOR);
    game.door_open = true;
    wait(0.5f);
    Actor *courier = things[COURIER].actor;
    courier->visible = true;
    courier->facing = FRONT;
    play_sound(SOUND_PICK);
    take(BANANAS);
    walk_to(COURIER, AT_COURIER_DELIVERY);
    face(COURIER, FRONT);
    say(COURIER, "Hello? Banana delivery.");
    say(COURIER, "Four bananas for... 'Comomonos'?");
    say(SAMU, "That's us. One each, please. We're in the middle of a build.");
    say(COURIER, "Four monkeys making video games in a treehouse.");
    say(COURIER, "Sure. Why not.");
    say(COURIER, "And I need a signature. Four, as it happens. One per banana.");
    play_sound(SOUND_PICK);
    take(SLIP);
    note("Four bananas. Four signatures.");
    game.crab_due = true;
}
