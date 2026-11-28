# minimonos

## How the code is laid out

A scene is a plain function. `say()` returns when the line is over, because `say()` keeps drawing frames until then,
so a handler reads like the writer's script:

```c
say(COURIER, "I put the frozen mug against the laptop. It hisses.");
if (game.door_open)
    say(KARTONES, "Cooler. Much cooler.");
```

```
src/
  minimonos.h       everything the files share: the things, the state of a game, the functions
  art.c  art.h      the frames and animations of each picture, the places in the room, the colours, the font
  engine/
    main.c          the window, a frame, the input
    draw.c          pixels, pictures, text
    sound.c         sounds, music, voices
    actor.c         walking and drawing a character
    play.c          the panel, the lines, the dialogue menus, the actions, the saves
    screens.c       the title, the menu, the lists, the close-ups, the credits, the crash screen
  game/             one file per section of the writer's script
    room.c          the things, their places, the drawing order
    opening.c       the opening
    signatures.c    meeting, feeding and asking the monkeys
    samu.c          Samu's desk: Samu, the duck, the mug, the pen
    dago.c          the window: Dago, the tin, the fireflies, the crab, the lighthouse, the moon
    kartones.c      Kartones's corner: Kartones, his laptop, the map, the gopher
    lobo.c          Lobo's corner: Lobo, the consoles, the sketches, the cartridges
    walls.c         the posters, the shelf, the cork board, the lanterns, the sign
    games.c         the giant Game Boy, the television, the close-ups
    trapdoor.c      the rug, the trapdoor, the keypad, the ending
    door.c          the door
    items.c         the bananas, the slip, the card, the guide book, the trophy
    mood.c          the mood and its scenes
    fallback.c      the actions with no special answer
    trophy.c        the trophy scene
    lists.c         the four counters of the top bar, their lists, the secrets
```

The writer's script is [`comomonos/game/writers-script.md`](../comomonos/game/writers-script.md).

`assets/` holds the pictures (PNG, the frames of a picture side by side), the sounds and the music (WAV), and the
voices (WAV in IMA ADPCM, which SDL decodes).

## Where the assets come from

The pictures, sounds, music and voices are those of the other versions of the game, converted once from the Phaser
version's exports. The Go gopher was designed by Renee French and is used under CC BY 4.0.
