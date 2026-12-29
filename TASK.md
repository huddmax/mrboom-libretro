# Task: Prevent unwanted keyboard players in controller-only matches

Status: Main problem fixed; the lobby improvements are still proposals

Fixed: keyboard players join only with the bomb key (Command or Ctrl), with or
without controllers. Return starts the match without joining.
Confirmed cause: Return was also an action button of the last keyboard player.
Still to do: check it in a real match with the controllers.

## Problem

When several people play the standalone macOS SDL2 version with physical gamepads, an additional player can appear without a controller assigned to them. The player may remain idle because nobody knows which keyboard controls are assigned to it.

## Findings from code review

- `sdl2/sdl2.cpp`: `updateKeyboard()` maps WASD and left-side action keys to input slot 7 (zero-based index 6), and arrow keys and right-side action keys to input slot 8 (index 7).
- The Return key sends global start input and also sends `button_a` to the last keyboard slot. This is a likely cause of accidental keyboard enrollment when starting a match, but needs reproduction on macOS.
- `mrboom.c`: `menu_intelligence` enrolls a previously unregistered input when an action button is pressed. A bot can also be added automatically when there is only one human player.
- `common.cpp`: `button_select` adds an AI player, not a keyboard player.
- `sdl2/sdl2.cpp`: controller connection, removal and Joy-Con deduplication are separate concerns; preserve existing support and verify that duplicate devices are not another cause.

## Proposed improvements

- [ ] Separate the global Start action from keyboard gameplay actions, so Return cannot accidentally enroll a keyboard player when starting a match. Provide an alternate binding for the affected remote-detonation action.
- [ ] Add a **Controllers only** lobby option: ignore keyboard gameplay/join input, while keeping essential global shortcuts available. Do not automatically enroll unused keyboard slots.
- [ ] Add a **Keyboard enabled** option for players who intentionally want to use a keyboard alongside controllers. Prevent keyboard/gamepad slot collisions, including when six or more controllers are connected, and document the maximum supported combinations.
- [ ] Display each lobby participant's input type and controller/keyboard assignment; distinguish human players from AI bots and unoccupied slots.
- [ ] Allow users to remove an unwanted participant before starting, with explicit leave/remove behavior and clean input state.
- [ ] Make **Add bot** an explicit lobby action. Preserve and document the single-player minimum-opponent behavior, or clearly expose a change to it as a separate decision.
- [ ] Show relevant keyboard and gamepad controls in the lobby/help screen, including movement, bomb placement, remote detonation, jump, join/leave, and start.
- [ ] Preserve controller-only navigation, hot-plugging and the existing Joy-Con duplicate-device handling.

## Acceptance criteria

- [ ] With at least two gamepads, only players who explicitly joined participate; pressing Return or a controller's Start button does not register another human.
- [ ] In Controllers only mode, arrow keys, WASD and keyboard action keys do not enroll or move a human fighter.
- [ ] In Keyboard enabled mode, keyboard players can intentionally join, move, place and remotely detonate bombs, and jump using documented bindings.
- [ ] Removing a player in the lobby prevents that player from spawning, without affecting other participants.
- [ ] Adding an AI bot clearly creates a CPU-controlled participant rather than an idle keyboard player.
- [ ] A disconnected/reconnected controller does not create a duplicate or leave a stuck input; verify paired and individual Joy-Cons on macOS.
- [ ] Test mixed keyboard/controller setups, 2–8 controller setups where available, the eight-player limit, and both Start/Return and restart flows.
- [ ] Existing gameplay and single-player behavior remain functional.

## Testing and scope

Primary target: standalone SDL2 macOS application. Reproduce the reported behavior on the actual Mac before changing the lobby/core enrollment logic, and verify with physical controllers. Avoid changing RetroArch/SDL1 behavior unless required and independently tested.

Relevant files:
- [SDL2 input mapping](sdl2/sdl2.cpp)
- [Shared input processing](common.cpp)
- [Lobby/enrollment logic](mrboom.c)

The remaining items above are proposals; only the fix described in the status was implemented.

---

# Task: Replace the remaining original characters

Status: In progress

Done:

- [x] Kaho replaces the white character during matches: walking in four directions and the defeat animation.
- [x] Zoey, Yuri, Kai and Karin (players 2 to 5): walking, defeat, card portrait, name and message.
- [x] Mounts of players 1 to 5: kangaroo, dolphin, football, dragon and ramen bowl, with crouch, jump and defeat.
- [x] Sick players and mounts blink in green instead of showing the original sprites.

## Player positions

Positions follow the order in which people join, whatever controller they use.
Cards are numbered left to right, top row first.

| Player | Card (row, column) | Card colour | Character | Match sprites | Card portrait |
|---|---|---|---|---|---|
| **1** | top, 1st | White | **Kaho** | **READY** | **READY** |
| 2 | top, 2nd | Pink | Zoey | READY | READY |
| 3 | top, 3rd | Red | Yuri | READY | READY |
| 4 | top, 4th | Black | Kai | READY | READY |
| 5 | bottom, 1st | Blue | Karin (spelling to confirm) | READY | READY |
| 6 | bottom, 2nd | Light blue | to create | to do | to do |
| 7 | bottom, 3rd | Green | to create | to do | to do |
| 8 | bottom, 4th | Yellow | to create | to do | to do |

The game fills in and confirms the names of players 1 to 5; the others still enter 3 letters.
Names have 4 letters in the game: Karin is KARI outside her card.
Her card alternates "KAHO IS READY" and "OYSTER N WINE LOVER" (3 lines of 6 characters,
letters only: the font has no "&" or "+"). The text of a ready player changes colour.

- [ ] When the other characters are finished: a name and messages of their own on each
      card, instead of the original jokes ("LAMER!") for players who keep the name AAA.


Each new character needs its own name, shape and outfit, with the card colour as
its main colour. Name the sheets `player2-<name>.png` to `player8-<name>.png`.

Sheet: 2048x1280, 8 columns x 5 rows of 256x256 cells, flat green background,
feet at line 240 of each cell. Rows: front, right, left, back (3 frames each),
defeat (8 frames).

Still to replace:

- [x] Mounts of players 1 to 5. Players 6 to 8 keep the original one.
- [x] Victory screens: the original white character is still shown.
- [x] White card in the players screen: Kaho's portrait.
- [x] Title screen: use our own cast.
- [x] App icon: use our own cast.
- [x] Players 6 to 8: one original character each, in the same 8x5 sheet of 256x256 cells, plus their cards.

Before publishing:

- [ ] Play a full match in `Kaboom Family.app` with the controllers.
- [ ] Permission of Zoey, Yuri, Kai and Karin (or of their parents) to appear, names included.
- [ ] Replace what belongs to others: the Usagi rabbit (Karin), the club shirt and the cup (Yuri).
- [x] Kaho agreed to appear in the public repository, including the name.

---

# Task: More powers and mount eggs

Status: Implemented, waiting for a real match

- [x] 50% more powers per level, rounded up (`changeBonuses` in `sdl2/sdl2.cpp`).
- [x] Skull, roller skates, heart, clock, triple bomb and banana removed, also from the killed monsters.
- [x] Then 30% fewer bombs and flames. Their places stay empty, so the total is
      now less than 50% above the original.
- [x] Half of the remaining bombs and flames became pushes and remote controls.
- [x] A repeated push or remote control gives one bomb and one flame (maximum 16).
- [x] Pushing a bomb and detonating it while it moves: works (simulated player).
- [x] About 7 eggs per match when every block is destroyed.
- [x] Recorded demos keep the original bonuses.
- [x] Compared before and after with bots on all eight levels.
- [ ] Play a real match and adjust the numbers if needed.

---

# Task: Choose the character in the players screen

Status: Implemented (2026-12-29) in `sdl2/characters.hpp`, waiting for a real match
with the controllers.

Problem: the character depends on the order in which people join, so with few
players some people can never play as their own character.

Proposed flow:

- [x] The bomb button joins and shows a square, with the player number (P1 to P8),
      on the first free card.
- [x] The directions move the square between the cards, skipping the taken ones.
- [x] Bomb confirms: the card shows "<NAME> IS READY" and nobody else can take it.
- [x] Jump cancels the choice and the square moves again.
- [x] The match starts only when everybody who joined has confirmed.
- [x] No name entry any more: the name is the one of the character.
- [x] Bots take characters that are still free.
- [x] The last choice of each controller is proposed again in the next match.

Notes for the implementation:

- The game keeps its own order (starting corner, scores): only a table
  "position -> character" is added, used by the sprites, mounts, cards and names.
- The card texts are written by the game in join order: move them to the chosen card.
- The game stores 4 letters: draw full names ourselves where possible (HUDSON, IPPEI).
- Recorded demos must stay in sync (`--checkDemoMode`).

Acceptance: 1, 2, 5 and 8 players; two people wanting the same card; cancel and
choose again; bots; a second match; real controllers.

Also approved for the same round:

- [x] Victory screens with the winner's character.
- [ ] Original replacements for the rabbit (P5, whose name is Kairin) and for the shirt and cup (Yuri).

# Task: Family identity (title, icon and name)

Status: Implemented (2026-12-29). Name and art approved by the owner.

- [x] New name, chosen by the owner: **Kaboom Family**.
- [x] Title screen: new logo and the eight characters of the family, original art.
- [x] App icon: Zoey on her dolphin, holding a bomb.
- [x] Players screen: the new logo too; no old character left on any card.
- [x] App name, window title and scrolling text. Keep the credits and the license
      of the original game.

Tested with simulated players: 1, 2, 3, 4, 5, 6 and 8 people, bots, all eight levels, draw,
medals, victory, teams of two and a second match; the 16 recorded demos still pass.

Still open:

- [ ] Real match in `Kaboom Family.app` with the controllers.
- [ ] Football level: the public around the pitch still shows the old characters.
- [ ] The new sheets of Kairin and Yuri (approved previews exist).
