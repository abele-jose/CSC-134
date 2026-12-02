# Project Proposal: The Last Night at the Holloway Hotel

## Project overview

This project will expand the existing text-based hotel adventure into a larger
exploration game. The player investigates an abandoned hotel, finds evidence
about its missing owner, and decides what to do with the truth. The project
keeps the prototype's rooms, directional movement, journal, rusty key, and
basement mystery, while adding more places to explore, locked areas, connected
clues, and meaningful endings.

## Existing theme and prototype

The current program is a quiet, eerie mystery set in a hotel that appears to
have been abandoned. The player can explore the lobby, front desk, guest room,
restaurant, and basement. A clerk's warning, a journal entry about footsteps,
and a key found behind the desk point toward the basement. Finding the
newspaper there reveals that the hotel closed after its owner disappeared.

The expanded game will preserve this setting and tone: unsettling details,
uncertainty about whether the hotel is haunted, and a mystery the player
uncovers by exploring rather than through a long opening explanation.

## Proposed story

The player arrives at the Holloway Hotel after receiving a message in an old
journal that belonged to a former guest. The hotel's entrance is open, but
there is no sign of current staff. A clerk seems to appear behind the front
desk and warns that guests should leave before midnight. The player searches
the hotel for the journal's author and for an explanation of the owner's
disappearance.

Clues in the guest room and restaurant lead to a service area beneath the
hotel. A second locked door separates the basement from the hotel's old
records and manager's office. The player can collect the necessary keys,
compare notes and records, and discover that the owner vanished while trying
to conceal an incident at the hotel. The evidence supports more than one
interpretation: the disappearance may have a human explanation, but strange
sounds and the clerk's presence remain unexplained.

At the end, the player chooses whether to report the evidence, leave the hotel,
or investigate the final unexplained sound. Those choices lead to different
endings.

## Proposed rooms and connections

The original five rooms remain the starting layout. New rooms extend the map
without requiring every area to be open immediately.

| Room | Purpose and discoveries |
| --- | --- |
| Hotel Lobby | Starting point; establishes the hotel's atmosphere and main exits. |
| Front Desk | The clerk can be questioned; the rusty basement key is hidden here. |
| Guest Room | The old journal introduces the footsteps and hints at a service route. |
| Restaurant | Menus and a staff note point toward the kitchen and basement. |
| Kitchen (new) | A service area with a utility key or clue needed to explore farther. |
| Basement | The existing newspaper discovery is expanded with a passage to the archives. |
| Records Room (new, locked) | Hotel records provide evidence about the owner and the hotel's closure. |
| Manager's Office (new, locked) | The final documents and decision that determine the ending. |

### Map sketch

```text
                  Front Desk
                      |
Guest Room -- Hotel Lobby -- Restaurant -- Kitchen
                      |                       |
                  (return)              Basement
                                             |
                                      Records Room
                                             |
                                     Manager's Office
```

The map is a planning sketch rather than a requirement for exact directions.
The implementation should keep connections consistent in both directions
unless a one-way passage is clearly described.

## Player experience and commands

The player moves using `north`, `east`, `south`, or `west`, with the existing
single-letter shortcuts. The game continues to print the current room's name,
description, and available exits. Players can use `talk`, `take`, and `read`
to interact with characters and clues. Add an `inspect` command if needed to
make room details and locked doors discoverable. `quit` remains available
throughout the game.

The game should explain how to play at startup and give a useful message when
a command cannot be used in the current room or when a required item has not
been collected.

## Project requirements

### Functional requirements

1. The game contains at least eight distinct explorable rooms, including the
   five rooms from the current prototype.
2. Each room has a name, a description, and valid directional connections.
   The displayed exits match the connections the player can actually use.
3. The player can move between connected rooms using full direction names and
   the existing one-letter shortcuts.
4. At least two doors or areas are locked. The game prevents entry until the
   player has collected the corresponding key or completed the required clue
   interaction, and explains what is missing.
5. The rusty basement key remains available at the front desk, and collecting
   it enables access to the basement as in the prototype.
6. The journal remains collectible in the guest room and can be read after it
   is collected. Its information helps the player identify a new area or clue.
7. Players can collect and use at least two unique items or clues relevant to
   progressing through the hotel.
8. The story includes at least three clues distributed across different rooms.
   Finding them reveals information about the missing owner and the hotel's
   closure.
9. The game provides at least two distinct endings based on player progress or
   a final choice. The player can reach an ending without the game continuing
   to print normal exploration prompts.
10. Invalid commands and unavailable interactions produce clear feedback and
    do not accidentally change the player's room, inventory, or story state.
11. The player can quit at any point, and the game exits cleanly if input ends.

### Quality requirements

- Keep the story and descriptions suitable for a text-based console game.
- Organize room names, descriptions, connections, and item/story state so they
  can be updated without duplicating movement logic for every room.
- Use clear, consistent command wording and provide enough feedback that
  players can understand why a door is locked and what they can try next.
- Keep the game completable in a short play session and avoid requiring the
  player to guess an undiscoverable command or item location.

## Scope and implementation plan

1. **Expand the map:** Add the new rooms and verify every exit and return path.
2. **Add exploration:** Add the kitchen, records, and manager's office
   descriptions, plus the clues that connect their story.
3. **Implement progression:** Track collected items and unlock the basement
   and records/office areas only after their requirements are met.
4. **Complete the story:** Add the final choice and at least two endings that
   reflect what the player discovered.
5. **Test a full playthrough:** Verify room navigation, locked-door behavior,
   item collection, clue availability, endings, invalid commands, and quitting.

## Acceptance criteria

The project is ready when a player can start in the lobby, explore the original
rooms, collect and read the journal, find the basement key, discover the added
rooms and clues, unlock the required areas, and reach one of at least two
endings. A second playthrough with a different final choice should produce a
different ending. No required progression step should depend on an undisclosed
command or an unreachable room.
