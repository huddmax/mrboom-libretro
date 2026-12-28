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

## Player positions

Positions follow the order in which people join, whatever controller they use.
Cards are numbered left to right, top row first.

| Player | Card (row, column) | Card colour | Character | Match sprites | Card portrait |
|---|---|---|---|---|---|
| **1** | top, 1st | White | **Kaho** | **READY** | to do |
| 2 | top, 2nd | Black | to create | to do | to do |
| 3 | top, 3rd | Red | to create | to do | to do |
| 4 | top, 4th | Pink | to create | to do | to do |
| 5 | bottom, 1st | Blue | to create | to do | to do |
| 6 | bottom, 2nd | Light blue | to create | to do | to do |
| 7 | bottom, 3rd | Green | to create | to do | to do |
| 8 | bottom, 4th | Yellow | to create | to do | to do |

Each new character needs its own name, shape and outfit, with the card colour as
its main colour. Name the sheets `player2-<name>.png` to `player8-<name>.png`.

Sheet: 2048x1280, 8 columns x 5 rows of 256x256 cells, flat green background,
feet at line 240 of each cell. Rows: front, right, left, back (3 frames each),
defeat (8 frames).

Still to replace:

- [ ] Mount (looks like a kangaroo; called "lapin" in the code): when Kaho rides
      it, she is replaced by the original white character. Rider and mount are a
      single picture, so a second sheet is needed, with our own mount design:
      front, right, left and back, each with standing, step 1, step 2, crouching
      and jumping, plus the rider alone in the four directions.
      To decide: which mount (giant crab, seahorse or our own kangaroo).
- [ ] Victory screens: the original white character is still shown.
- [ ] White card in the players screen: use Kaho's portrait.
- [ ] Title screen: use our own cast.
- [ ] App icon: use our own cast.
- [ ] The other seven players: one original character each, in the same 8x5 sheet of 256x256 cells, plus their cards.

Before publishing:

- [ ] Play a full match in `Mr Boom.app` with the controllers.
- [ ] Confirm that Kaho agrees to appear in a public repository, including the name.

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

# Task: Change how the skull works

Status: On hold. The skull was removed from real matches; this applies if it returns.

Originally the skull gave one of these diseases, picked from the `hazard_maladie`
table, for `duree_conta` frames, and it is contagious between players:

1. Too fast
2. Too slow
3. Drops bombs without control
4. Inverted controls
5. Cannot drop bombs
6. Small explosions

- [ ] Decide the new behaviour: which effects stay, new effects, duration,
      contagion, and whether the skull should appear more or less often.
- [ ] Update the bots, which avoid the skull and react to some diseases.
- [ ] Keep the recorded demos in sync.
- [ ] Test every effect, contagion and the end of the effect.
