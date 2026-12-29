---
name: criar-personagem
description: Cria um personagem novo (players 2 a 8) do Mr. Boom - perguntas, prompt da grade de imagens, conferência e entrada no jogo. Use quando pedirem um personagem, boneco, grade ou sprites.
---

# Criar um personagem

## 1. Perguntar

- Qual player? A cor do cartão está no `TASK.md` e deve ser a cor principal.
- Nome, de preferência com até 6 letras.
- Do que gosta e uma roupa ou objeto marcante.
- Como é o final dele quando perde. A ostra é da Kaho: cada um tem o seu.

O personagem é original, com formato e estilo próprios. Se for inspirado numa pessoa real,
confirme que ela aceita aparecer num repositório público. A foto original e os
desenhos de referência nunca entram no repositório: só a grade pronta.

## 2. Preparar o prompt

Para gerar com o Codex, use este prompt com a skill `gerar-imagem-codex`.

Preencha os dois trechos entre colchetes:

- `[4 FRAMES OF THIS CHARACTER'S OWN ENDING]`: na Kaho foi "sinking into an open oyster
  shell; closed shell; smaller closed shell; single pearl".
- `[BACKGROUND COLOR]`: `lime green (#00FF00)`. Se o personagem tiver verde, como o player 7,
  use `magenta (#FF00FF)`.

No gerador de imagens, anexe nesta ordem: 1) `Assets/characters/template-sheet.png`;
2) o desenho do personagem. Depois cole:

```text
Create a 2D game sprite sheet using the two attached images.

IMAGE 1 = LAYOUT TEMPLATE. Use it only for the grid, pose, facing direction, scale and position of every sprite.
IMAGE 2 = CHARACTER DESIGN. Use it for the face, hair, outfit, colors and art style.

Redraw every sprite from IMAGE 1 as the character from IMAGE 2. Keep the same number of sprites, in the same places.

CANVAS: landscape, 8:5 ratio, 2048x1280 if possible. Invisible grid of 8 equal columns x 5 equal rows of square cells.

ROWS:
1. Front view: columns 1-3 = standing, step A, step B. Columns 4-8 empty.
2. Side view facing RIGHT: standing, step A, step B. Columns 4-8 empty.
3. Side view facing LEFT: standing, step A, step B. Columns 4-8 empty.
4. Back view, no face visible: standing, step A, step B. Columns 4-8 empty.
5. Defeat, 8 frames: surprised with arms up; dizzy with stars; dizzier; [4 FRAMES OF THIS CHARACTER'S OWN ENDING]; small sparkles.

CONSISTENCY:
- Exactly the same character in every frame: same face, hair, outfit, colors and proportions.
- Same head size and body height in rows 1-4.
- Feet on the same baseline in every cell, about 6% above the cell's bottom edge.
- Each sprite horizontally centered and fully inside its cell, with clear space around it. Nothing cropped, touching or overlapping.
- In step A and step B only the legs and arms move; the head stays in place.

STYLE: cute chibi proportions, large head, thick dark outline, clean flat colors, simple shading, readable at 150 pixels tall. Original character: no logos, and no resemblance to existing game or cartoon characters.

BACKGROUND: one solid flat [BACKGROUND COLOR] everywhere, including the empty cells. Do not use this color on the character. No gradient, shadows, floor, grid lines, borders, text, numbers or watermark.
```

Se vier com erro, peça na mesma conversa:

- Rosto mudando: `Keep the layout. Make every frame match the face and outfit of row 1, column 1.`
- Desalinhado: `Keep the character. Match the position and scale of each sprite to IMAGE 1 exactly.`
- Lado errado: `Row 2 must face right and row 3 must face left. Change nothing else.`

## 3. Conferir a grade

Salve como `Assets/characters/playerN-nome.png`. Confira:

- 2048x1280, 20 quadros de 256x256: 3 em cada uma das linhas 1 a 4 e 8 na linha 5;
- mesmo rosto e roupa em todos, pés na mesma altura, nada cortado;
- células vazias só com a cor de fundo.

Fundo, tamanho e alinhamento dá para corrigir. Rosto ou roupa mudando, não: gere de novo.

## 4. Personagem na montaria

Proposta em teste: o canguru é um só para todos, com sela e bandana cinza que o jogo pinta
na cor do cartão. Canguru e personagem são imagens separadas. Assim, cada personagem novo
só precisa de 4 desenhos sentado; o canguru não é gerado de novo.

### Personagem sentado (um por personagem)

Anexe: 1) a grade pronta do personagem (`playerN-nome.png`); 2) a grade do canguru, quando
estiver aprovada. Use a mesma `[BACKGROUND COLOR]` da grade do personagem. Depois cole:

```text
Create a 2D game sprite sheet of a character in a riding pose.

IMAGE 1 = CHARACTER. Copy its face, hair, outfit, accessories, colors, proportions and art style exactly.
IMAGE 2 = MOUNT. Use it only to understand the saddle position and size. DO NOT draw the mount.

CANVAS: square. Invisible grid of 2 columns x 2 rows of equal square cells.

CELLS:
1. Top left: front view.
2. Top right: side view facing RIGHT.
3. Bottom left: side view facing LEFT.
4. Bottom right: back view, no face visible.

POSE: sitting astride an invisible saddle, legs apart and bent, hands forward as if holding reins. Draw only the character: no animal, saddle, reins or seat.

CONSISTENCY: same character and same head size in all 4 cells, as in IMAGE 1. Seat at the same height in every cell. Each sprite horizontally centered and fully inside its cell. Nothing cropped, touching or overlapping.

STYLE: same as IMAGE 1: chibi, thick dark outline, clean flat colors, simple shading, readable at 150 pixels tall.

BACKGROUND: one solid flat [BACKGROUND COLOR]. Do not use this color on the character. No gradient, shadows, floor, grid lines, borders, text, numbers or watermark.
```

Recorte e monte numa faixa de 1024x256 (frente, direita, esquerda, costas) e salve como
`Assets/characters/playerN-nome-montado.png`.

### Canguru (uma vez só)

Grade de 2304x1536, 6 colunas x 4 linhas, células de 384x384, fundo `#00FF00`, sem ninguém
montado. A célula é maior que a dos personagens porque o canguru não cabe em 256, mas a
**escala é a mesma**: 256 pixels da grade são 26 do jogo.

- linhas 1 a 4: frente, direita, esquerda, costas;
- colunas 1 a 6: parado, passo A, passo B, agachado, pulando, derrotado;
- canguru parado de frente com cerca de 280 pixels de altura, com as orelhas;
- pés na linha 360 da célula, menos no pulo; pelo marrom-claro; sela e bandana cinza.

São as poses que o jogo original usa (`lapin_mania1` a `lapin_mania5` em `mrboom.asm`).

### Conferir

- Componha o personagem sobre o canguru nas 4 direções antes de aprovar.
- Tamanho máximo do conjunto: 315 de largura x 364 de altura (32x37 no jogo original). Na
  prévia da Kaho: até 297 x 335.
- A cabeça do personagem sentado tem o mesmo tamanho da grade dele em pé.
- De frente, a cabeça do canguru cobre parte do personagem; de lado e de costas, o
  personagem fica por cima.
- O código ainda não junta as duas imagens nem pinta a sela: falta fazer isso em
  `sdl2/hdscreens.hpp`.

## 5. Pôr no jogo

1. Tire o fundo e salve como `playerN.bmp`, de 32 bits com transparência, em `Assets/hd/screens.zip`.
   A montaria com o personagem vai em `mountN.bmp` (2304x1536).
2. Em `sdl2/characters.hpp`, edite a tabela `characters` (são 8, um por cartão; cada pessoa escolhe o seu na tela de jogadores).
3. Troque o retrato do cartão em `players.bmp`, dentro do mesmo zip.
4. Na mesma tabela, ponha o nome e a mensagem: 3 linhas de até 6 letras, sem símbolos.
5. Siga a skill `montar-e-testar`, mostre o resultado e marque como pronto no `TASK.md`.
