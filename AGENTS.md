# Kaboom Family: a nossa versão do Mr. Boom

Guia para continuar o projeto em qualquer computador. Responda em português.
Leia também:

- `TASK.md`: pendências e tabela dos 8 jogadores.
- `SKILLS.md`: tarefas com passo a passo, como criar um personagem.

Quando algo importante for decidido, anote em "Memórias", no fim deste arquivo.

## Regras

- Trabalhe só neste fork (`huddmax/mrboom-libretro`). Nada de push, issue ou pull
  request para o projeto original. No `gh`, use sempre `--repo huddmax/mrboom-libretro`.
- Teste e mostre o resultado antes. Commit e push só quando o dono pedir.
- **Nunca envie fotos originais de pessoas**, nem recortadas ou editadas. De cada
  personagem, suba só as animações estritamente necessárias. Fotos e desenhos de
  referência ficam no computador do dono.
- O fork é público: sem e-mails, senhas ou caminhos pessoais.
  Nos commits, use o e-mail `noreply` do GitHub.
- Os personagens novos são originais. As artes feitas pelo dono têm preferência.
- Usamos a versão SDL2 nativa, não o RetroArch.

## Instalar num Mac novo

Precisa das ferramentas da Apple (`xcode-select --install`) e do Homebrew.

```bash
brew install sdl2 sdl2_mixer minizip
git clone https://github.com/huddmax/mrboom-libretro.git
cd mrboom-libretro
Assets/mac/make_app.sh
```

O script cria o `Kaboom Family.app` ao lado da pasta do repositório. Rode de novo depois de
cada mudança no código ou nas artes. O app usa as bibliotecas do Homebrew, então
copiar só ele para outro Mac não basta. Só foi testado em Apple Silicon.

Opções: `--window` (janela) e `--time 1` a `4` (duração das fases, o padrão é 2).

## Onde fica cada coisa

| Arquivo | Conteúdo |
|---|---|
| `sdl2/sdl2.cpp` | Controles, teclado, poderes (`changeBonuses`, `repeatedBonus`), tempo |
| `sdl2/characters.hpp` | Os 8 personagens (nome e mensagem) e a escolha com o quadradinho |
| `sdl2/hdscreens.hpp` | Telas em alta resolução, textos dos cartões, medalhas, vitória e os personagens na partida |
| `mrboom.c` | Jogo original convertido de assembly; só acrescentamos `playerSpriteHook`, `mountShadowHook` e `bonusHook` |
| `tools/asm/src/mrboom.asm` | Assembly original, o melhor lugar para entender as regras |
| `Assets/hd/screens.zip` | `title.bmp` e `players.bmp` (1920x1200), `victory.bmp`, `medals.bmp`, `player1.bmp` a `player8.bmp` (2048x1280), `mount1.bmp` a `mount8.bmp` (2304x1536, personagem já na montaria), nomes, etiquetas e medalhas |
| `sdl2/powers.hpp`, `sdl2/deathsound.hpp` | Poderes nossos (brócolis, sushi, montaria reserva) e o som da morte |
| `Assets/sfx/` | O som da morte |
| `Assets/characters/` | Grades e moldes dos personagens |
| `.claude/skills/` | Skills, listadas no `SKILLS.md` |
| `Assets/mac/` | Ícone e script do app |

## Memórias

O que já foi decidido e aprendido:

- **Controles por posição:** embaixo solta a bomba, direita detona, em cima pula. O SDL já
  gira o Joy-Con deitado: não aplique rotação.
- **Entrada:** o teclado só entra com a tecla de bomba (Command ou Ctrl).
- **Player 1 é a Kaho**, que autorizou o uso do nome e do desenho. Cada pessoa escolhe o seu
  personagem na tela de jogadores; a ordem de entrada só define a etiqueta (P1 a P8).
- **Cartões:** cada mensagem tem 3 linhas de 6 letras, sem `&` nem `+`.
- **Poderes:** bomba, fogo, empurrar, detonador, colete e ovo (cerca de 7 por partida).
  Empurrar ou detonador repetido dá uma bomba e um fogo. Fora: caveira, patins, coração,
  relógio, bomba tripla e banana.
- **Brócolis amaldiçoado:** substituiu a caveira (no código ainda é "skull"). Quem passa a
  maldição fica 7 segundos sem poder recebê-la de volta, e cada passada soma 1 segundo.
- **Som da morte:** `Assets/sfx/arigato-checkout.wav`, em `sdl2/deathsound.hpp`, num canal só
  dele: mortes juntas tocam uma vez. Toca também na vitória, no lugar do som original, e o dono
  o quer bem alto (`DEATH_SOUND_GAIN`): a música e os outros sons baixam enquanto ele toca
  (`DEATH_SOUND_OTHERS`). Confirme os direitos da gravação antes de distribuir o jogo.
- **Demonstrações do menu:** mantêm as regras originais, senão saem de sincronia.
  Confira com `./mrboom --checkDemoMode`: abre o jogo, leva alguns minutos e deve
  terminar em `SUCCESS check demos`.
- **App completo:** o macOS impede apps abertos pelo Finder de ler a pasta Downloads. Por
  isso o jogo e as artes ficam dentro do `Kaboom Family.app`.
- **Texto colorido:** o cartão de quem já entrou troca de cor. O rodapé com os créditos fica.
- **Montaria:** no código é "lapin" (coelho). Cada personagem tem a sua; boneco e
  montaria vão juntos em `mountN.bmp`.
- **Cores:** Zoey é rosa (player 2) e Kai é preto (player 4); os cartões foram trocados.
- **Divisão do trabalho:** o Codex só gera as imagens; todo o resto fica com o Jarvis (Claude Code).
- **Fase 4:** não tem blocos, então nenhum poder aparece nela.
- **Falta testar:** uma partida completa com os controles de verdade.
- **Analógico por controle:** mantenha o padrão de --deadzone e as diagonais
  nos controles sem ajuste. A chave do analógico em settings.txt é a mesma
  dos botões. Para diagnóstico opcional de entradas, veja TASK.md.
