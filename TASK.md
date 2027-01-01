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

# Task: Minimum time for the title and victory screens, and icon size

Status: Requested by the owner after the first match with the family (2026-12-29).
Done and tested with simulated players on 2026-12-29.

Problem: the children press the buttons all the time, so the title is skipped at once
and, twice, the winner could not see the victory animation.

- [x] Title: stays at least 2 seconds, whatever is pressed. Longer when nobody presses.
- [x] Victory: stays at least 7 seconds, whatever is pressed. Then a button skips it.
- [x] What was pressed during these times is ignored: it must not join a player,
      confirm a character or skip the next screen.
- [x] App icon: in the Dock it looks smaller, like an icon inside a small square.
      Probable cause, to check: the transparent margin around the art in `mrboom.icns`,
      which makes macOS put it on a grey square. Restarting should not change it.

Acceptance: keep pressing every button on several controllers during both screens;
compare the size of the icon with the others in the Dock; `--checkDemoMode` still passes.

# Task: Keep the powers, bonus for a second egg, and the ghost skull

Status: Ideas of the owner (2026-12-29). Done and tested with simulated players on 2026-12-29.

## Keep the powers

- [x] Losing the vest, the mount or a life does not take away the remote control or the push.
      To check first: where the game removes them today.

## Egg while already riding

- [x] Decided by the owner: a spare mount. When the first one is lost, the player blinks and
      is at once on a new one, the same, with the same animation.
      Suggestion: one spare at most.

## The skull comes back as a hot potato

Asked by the owner:

- [x] Who takes the skull becomes a ghost: walks through all the breakable blocks, with
      the movement controls changed.
- [x] Touching another player passes it on.
- [x] Whoever has it after 13 seconds dies.

Decided by the owner (2026-12-29):

- [x] The 13 seconds do not restart when the skull is passed, but each pass adds 2 seconds.
- [x] 1 second of protection before it can be given back.
- [x] Whoever stops being a ghost inside a block: the block breaks.
- [x] The ghost cannot drop bombs, and flames do not kill it.
- [x] Nothing saves the one who has it at the end: no vest, mount or extra life. Somebody
      always dies.
- [x] Limit for the added time: the countdown never goes above 13 seconds and the skull
      lasts 30 seconds at most.
- [ ] 5 to 7 skulls on each map; try both and keep the best. Now 5: `NB_SKULLS`.
- [x] Before anybody takes it, the skull is attracted by the players: when one is near, it
      moves slowly towards them.
- [x] A bomb in its way stops it.
- [x] Two explosions destroy it (the other bonuses are destroyed by one).
- [x] When somebody takes a skull, the other ones which are visible disappear.
- [x] One ghost at a time. When it is over, each skull which had disappeared goes into a random
      block which is still closed. With no closed block left, it does not come back.
- [x] After the first explosion the skull looks cracked. One explosion counts once, even if
      its flames last several frames.

Defaults used, the owner may change them:

- "Controls changed": reversed.
- Shown with a transparent character, a skull and the countdown above the head.
- Bots must run away from the ghost, and chase when they are the ghost.
- Start with 5 skulls, hidden in the blocks like the bonuses, so they do not all come at once.
- Attraction: 3 cells around, about a third of the speed of a player, always escapable.
- The loose skull does not go through the blocks (only the ghost does).
- The level without blocks: the skulls and the sushi appear on the ground, one after the
  other, away from the players.

Acceptance: the recorded demos keep the original rules (`--checkDemoMode`); 2 and 8 players;
passing it, the end of the time inside a block, the end of the round with an active skull.

## Sushi: invincible for a while

Asked by the owner (2026-12-29). Works like the star of a well-known platform game, with our own look.

- [x] New bonus with a sushi icon. It lasts 15 seconds.
- [x] Invincible, faster, and walks through the breakable blocks.
- [x] Can still drop bombs.
- [x] Kills any monster at the first touch, also the ones with several lives.
- [x] Does nothing to the other players.
- [x] The only thing which saves from the skull: exception to "nothing saves". The ghost who
      takes a sushi is free at once and the skull is destroyed. A player with a sushi who
      touches a loose skull destroys it too.
- [x] A ghost who touches a player with a sushi: nothing happens, the skull is not passed.
- [x] Only one sushi on each map, never more.
- [x] The character shines.
- [x] At the end of the 15 seconds inside a block: the block breaks, as for the ghost.

Defaults used, the owner may change them:

- The character blinks during the last 3 seconds as a warning.
- Our own sound and colours: nothing copied from other games.
- The end of the time of the match (falling blocks): they still kill, sushi or not.
- The recorded demos keep the original rules, without sushi.

## Implementation

`sdl2/powers.hpp`: called before and after each step of the game, never in the demos. Hooks
in `mrboom.c`: `walkThroughHook` (blocks) and `keepRemoteHook` (remote controlled bombs).
Minimum times: `holdScreens` in `sdl2/hdscreens.hpp`. Not tested yet with real controllers.

# Task: Menu with the settings and the buttons

Status: Asked by the owner on 2026-12-29. Done and tested with virtual controllers and
simulated keys. Not tested yet with real controllers.

- [x] Opens in the players screen, holding the same button for 5 seconds. A bar shows it.
- [x] Everybody can change the buttons of the own controller: bomb, remote control, jump, start
      and add a bot. Both sides of the keyboard too, with the directions.
- [x] Level (in sequence, random or a fixed one), duration, teams, music and volume of the effects.
- [x] Powers: only the number of skulls (0, 3, 5 or 7) and the sushi. The rest does not change.
- [x] Saved for the next time, in `settings.txt` in the folder of preferences of the user.

`sdl2/menu.hpp`. The menu itself always uses the same buttons, so nobody can be locked out. A
button which already had an action swaps it with the new one. Two equal controllers without a
serial number are told apart by the order of connection. Without a file, nothing changes.

---

# Task: Replace the ghost skull with the cursed broccoli

Status: Implemented (2026-12-31), drawing chosen by the owner. Waiting for a real match with the controllers.
This supersedes the older hot-potato pass timing above; retain the other rules.

- [x] Replace the skull with an original broccoli power-up (Cursed Broccoli / brócolis amaldiçoado). Update the normal and damaged ground sprites in `items.bmp` and the overhead icon in `badges.bmp` inside `Assets/hd/screens.zip`; retain the same grid, scale, transparency, animation and countdown. Keep the damaged state visually distinct after the first explosion. Preserve sushi and egg cells.
- [x] Update the visible label in `sdl2/menu.hpp` (currently “Caveiras por mapa”) to “Brócolis por mapa”, keeping existing saved settings compatible.
- [x] In `sdl2/powers.hpp`, increase `SKULL_PROTECTION` from 1 to 7 seconds (7 * GAME_FPS). The player who passes the curse to another player cannot receive it again for seven seconds from that transfer. Protection is only against receiving the curse, not against ordinary gameplay damage. Eligible unprotected players can still receive it immediately.
- [x] Reduce `SKULL_PASS_BONUS` from 2 to 1 second (1 * GAME_FPS). Each successful pass adds one second to the remaining countdown, without restarting it. Preserve the initial 13-second maximum and 30-second absolute lifetime, plus all other existing rules (including sushi, attraction, two explosions, ghosts and bots).
- [ ] Confirm timing with two players (no immediate return or bounce-back within seven seconds), then with eight players; verify successful passes add one second only, timeout still kills the current holder, and protection resets appropriately across rounds. Check the normal and damaged broccoli and the overhead icon visually, and rerun `--checkDemoMode` to preserve original demo behavior. Rebuild and test the native macOS app with real controllers.
- [ ] Update AGENTS.md after implementation and report tests/results before committing or pushing game changes.

Tested with an automatic match, 2 and 8 players: 60 frames more for each pass, never above 13 s,
back to the first player after exactly 420 frames, the time over kills the holder, nothing left of
the protection in the next round. `--checkDemoMode`: SUCCESS. Not tested: real controllers.

---

# Task: Japanese checkout sound on player death

Status: Requested by the owner (2026-12-31). The owner's recording has been edited and the WAV asset is stored in the repository at the owner's request; in the game (`sdl2/deathsound.hpp`) since 2026-12-31. Waiting for a real match, to hear the volume.

- [ ] Import `Assets/sfx/arigato-checkout.wav` (mono PCM, 44.1 kHz, 2.375 seconds). The source is a Japanese restaurant checkout robot recorded during the owner's Japan trip, not a human employee. Preserve the short triple checkout beep followed by exactly one “arigatou gozaimasu” (ありがとうございます); do not add a second repetition or replace the original funny delivery. The edited file has had ambient noise reduced and the voice level adjusted. Confirm redistribution rights before including the recorded sound in a distributed release.
- [x] Play the effect when a player character actually dies (human or bot; any cause, including the cursed broccoli timeout), once per death event. Do not play it for losing a mount, taking nonlethal damage, passing the curse, or merely changing levels. Avoid re-triggering it every frame or producing a loud stack if several players die at once.
- [ ] Use the existing sound-effects volume/mute settings, keep the gameplay responsive and preserve original demo behavior. Check the native Mac build and packaging; test normal deaths, simultaneous deaths, bot deaths, mount loss, curse timeout, and the next round. Run `--checkDemoMode` and test with real controllers.
- [x] Document implementation and test results; follow repository Git rules.

Tested in the same match: one sound for one death, one for two deaths together, again for a later
one; silent when the mount is lost, when the curse is passed and in the next round. Rights of the
recording: still to be confirmed.

- [x] After playing (2026-12-31), the owner asked for it much louder, and also in the victory
      screen instead of the original sound. It waits for the one of the last death to finish.

## 2027-01-01 — Analógico por controle (SDL2)

- [x] Na tela de jogadores segure o botão de bomba ou Ctrl por 5 segundos.
  Em “Analógico por controle” use cima/baixo para escolher a linha e
  esquerda/direita para trocar o controle ou ajustar. Bomba ou Enter confirma.
  O número é o da entrada SDL no jogo. Entrar com o próprio controle já o seleciona.
  A edição salva na hora. A navegação mantém a sensibilidade anterior até fechar
  o menu para que o ajuste não interrompa o movimento que o acionou.
- [x] Zona morta de 10 a 60% em passos de 1%. Restaurar remove só a preferência
  analógica desse controle. Volta a valer --deadzone (8000 por padrão, exibido
  como 24%), com diagonais. O modo opcional usa o maior eixo dos dois sticks,
  exige vantagem de 2621 unidades para trocar de eixo e solta a 80% do limite.
- [x] settings.txt no diretório de preferências SDL mantém linhas
  `analog GUID/serial percentual quatro`. Zero segue a linha de comando.
  Sem registro válido, usa o padrão. Mesma chave dos botões, independente da
  ordem com seriais distintos. Se o sistema não diferencia dois aparelhos,
  o segundo recebe #2, o terceiro #3 etc. Inverter a ordem pode trocar os ajustes.
- [x] O evento de hat de uma instância ignorada caía no jogador 1. Agora é
  descartado. Mantida a filtragem do par L/R, sem girar os Joy-Con. Eixos e
  botões crus de controles mapeados já eram ignorados. O hat continua ativo
  em aparelhos conhecidos, pois os botões do D-pad não têm movimento atribuído
  por padrão. Não há prova de que o WaveBird duplique eixo e hat.
- [ ] No Mac com Joy-Con 2 horizontal, testar um toque por direção, curvas,
  reconexão e partida com controle antigo e teclado. Para diagnosticar, na raiz
  do projeto rode `KABOOM_TRACE_PADS=1 ./mrboom --window`. Compare instante,
  id, eixo, hat e botão no Terminal. Eventos crus e mapeados aparecem antes
  do filtro. Dois registros sozinhos não provam dois movimentos. Sem a variável
  o diagnóstico fica desligado.
- [x] Teste independente em tools/tests/analog.cpp com UBSan. Em uma cópia
  temporária, dois controles virtuais SDL, teclado, seleção, salvar/reler,
  restaurar, eixo dominante, soltura, hat desconhecido, remoção e reconexão.
  Conferidas as imagens renderizadas do menu principal e da página de ajuste.
  16/16 demos OK no executável local e no do pacote sem vídeo.
- [x] Catch antigo falhou no ARM com "unrecognized instruction mnemonic"
  (int $3). Apenas na cópia de testes, trocado o breakpoint por __builtin_trap.
  40 asserções passaram. STATETESTS gerou 26 estados iguais aos da compilação
  limpa de HEAD neste Mac. Já no HEAD, 25 diferem dos arquivos .mem versionados.
  Esses testes do núcleo não exercitam a interface SDL.
- [ ] Backup conferido ao lado do app antes da build. Assets/mac/make_app.sh
  concluiu, assinatura e recursos conferidos. Falta abrir pelo Finder em sessão
  gráfica. Aqui open retornou -10827 kLSNoExecutableErr e a execução direta
  com vídeo abortou em _RegisterApplication. O binário arm64 está presente
  e terminou com SUCCESS check demos no modo sem vídeo.
