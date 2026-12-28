# Task: Prevent unwanted keyboard players in controller-only matches

Status: Proposed / not implemented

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

This is a proposal and preliminary code-review diagnosis; no fixes have been implemented or tested yet.
