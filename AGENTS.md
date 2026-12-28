# Mr. Boom: a nossa versão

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

O script cria o `Mr Boom.app` ao lado da pasta do repositório. Rode de novo depois de
cada mudança no código ou nas artes. O app usa as bibliotecas do Homebrew, então
copiar só ele para outro Mac não basta. Só foi testado em Apple Silicon.

Opções: `--window` (janela) e `--time 1` a `4` (duração das fases, o padrão é 2).

## Onde fica cada coisa

| Arquivo | Conteúdo |
|---|---|
| `sdl2/sdl2.cpp` | Controles, teclado, poderes (`changeBonuses`, `repeatedBonus`), tempo, nome e mensagens da Kaho |
| `sdl2/hdscreens.hpp` | Telas em alta resolução, textos dos cartões e o desenho da Kaho na partida |
| `mrboom.c` | Jogo original convertido de assembly; só acrescentamos `playerSpriteHook` e `bonusHook` |
| `tools/asm/src/mrboom.asm` | Assembly original, o melhor lugar para entender as regras |
| `Assets/hd/screens.zip` | `title.bmp` e `players.bmp` (1920x1200) e `player1.bmp` (grade 2048x1280 com transparência) |
| `Assets/characters/` | Grades e moldes dos personagens |
| `.claude/skills/` | Skills, listadas no `SKILLS.md` |
| `Assets/mac/` | Ícone e script do app |

## Memórias

O que já foi decidido e aprendido:

- **Controles por posição:** embaixo solta a bomba, direita detona, em cima pula. O SDL já
  gira o Joy-Con deitado: não aplique rotação.
- **Entrada:** o teclado só entra com a tecla de bomba (Command ou Ctrl).
- **Player 1 é a Kaho**, que autorizou o uso do nome e do desenho. É quem entra primeiro,
  com o nome já preenchido.
- **Cartões:** cada mensagem tem 3 linhas de 6 letras, sem `&` nem `+`.
- **Poderes:** bomba, fogo, empurrar, detonador, colete e ovo (cerca de 7 por partida).
  Empurrar ou detonador repetido dá uma bomba e um fogo. Fora: caveira, patins, coração,
  relógio, bomba tripla e banana.
- **Demonstrações do menu:** mantêm as regras originais, senão saem de sincronia.
  Confira com `./mrboom --checkDemoMode`: abre o jogo, leva alguns minutos e deve
  terminar em `SUCCESS check demos`.
- **App completo:** o macOS impede apps abertos pelo Finder de ler a pasta Downloads. Por
  isso o jogo e as artes ficam dentro do `Mr Boom.app`.
- **Texto colorido:** o cartão de quem já entrou troca de cor. O rodapé com os créditos fica.
- **Montaria:** no código é "lapin" (coelho), mas parece um canguru. Boneco e montaria são
  uma imagem só, então a Kaho montada ainda aparece como o boneco branco original.
- **Fase 4:** não tem blocos, então nenhum poder aparece nela.
- **Falta testar:** uma partida completa com os controles de verdade.
