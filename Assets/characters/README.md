# Personagens

| Arquivo | O que é |
|---|---|
| `player1-kaho.png` | Grade pronta da Kaho, com fundo verde |
| `player1-kaho-reference.png` | Desenho maior da Kaho, usado no cartão |
| `template-sheet.png` | Molde da grade: poses, tamanho e posição |
| `template-level-snow.png` | Molde da fase da neve: azul é obstáculo fixo, cinza é borda |

Fotos de pessoas não entram no repositório.

## Criar um personagem

1. Desenhe um personagem original, com nome, formato e roupa próprios, e a cor do cartão como cor principal.
2. Num gerador de imagens, anexe `template-sheet.png` e depois o desenho, e cole o prompt abaixo.
3. Troque a linha 5 (derrota): a ostra é da Kaho, cada um tem o seu final.
4. Para o player 7 (verde), troque o fundo por magenta (`#FF00FF`).
5. Salve como `playerN-nome.png` nesta pasta.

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
5. Defeat, 8 frames: surprised with arms up; dizzy with stars; dizzier; sinking into an open oyster shell; closed shell; smaller closed shell; single pearl; small sparkles.

CONSISTENCY:
- Exactly the same character in every frame: same face, hair, outfit, colors and proportions.
- Same head size and body height in rows 1-4.
- Feet on the same baseline in every cell, about 6% above the cell's bottom edge.
- Each sprite horizontally centered and fully inside its cell, with clear space around it. Nothing cropped, touching or overlapping.
- In step A and step B only the legs and arms move; the head stays in place.

STYLE: cute chibi proportions, large head, thick dark outline, clean flat colors, simple shading, readable at 150 pixels tall. Original character: no logos, and no resemblance to existing game or cartoon characters.

BACKGROUND: one solid flat lime green (#00FF00) everywhere, including the empty cells. No green on the character. No gradient, shadows, floor, grid lines, borders, text, numbers or watermark.
```
