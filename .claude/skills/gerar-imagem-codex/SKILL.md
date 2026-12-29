---
name: gerar-imagem-codex
description: Delega ao Codex só a geração das imagens de um personagem ou da montaria do Mr. Boom, no padrão da Kaho. Use quando for hora de gerar ou refazer uma arte já decidida com o dono.
---

# Gerar imagem com o Codex

O Codex **só gera a imagem**. Perguntas, prompt, recorte, alinhamento, conferência, código,
testes e Git ficam com o Jarvis.

## 1. Antes de chamar

- Personagem, roupa, cor e final decididos com o dono (skill `criar-personagem`).
- O dono pediu para gerar. Conversa sobre ideias não é pedido.
- Nunca anexe fotos de pessoas: só desenhos e grades prontas.

## 2. O padrão da Kaho

| Passo | Arquivo |
|---|---|
| Molde das poses | `Assets/characters/template-sheet.png` |
| Referência de estilo e grade final | `Assets/characters/player1-kaho.png` |
| Prompts prontos | skill `criar-personagem`, partes 2 e 4 |

Para um personagem novo, anexe o molde e o desenho dele, nesta ordem. Se ainda não houver
desenho, gere primeiro só ele, de frente, com a grade da Kaho como referência **de estilo**
(não copiar rosto nem roupa), e espere o dono aprovar.

## 3. Chamar

Trabalhe numa pasta nova fora do repositório. Salve em `prompt.txt` o prompt preenchido, com
este começo:

```text
Use your built-in image generation tool exactly once to create the image described below.
Do not crop, resize, compose or post-process it. Do not write scripts. Do not edit any file.
Do not open any image other than the attached ones. If image generation is unavailable, stop and report the exact error.
```

```bash
codex exec -s workspace-write --skip-git-repo-check --effort high -C "$PASTA" \
  -i "$IMAGEM_1" -i "$IMAGEM_2" -o "$PASTA/resposta.md" - \
  < "$PASTA/prompt.txt" > "$PASTA/codex.log" 2>&1
```

Rode em segundo plano. A imagem sai em `~/.codex/generated_images/<session id>/`; o
`session id` está no começo do `codex.log`. Copie de lá para a pasta de trabalho.

## 4. Depois, com o Jarvis

1. Abra a imagem e compare com a referência: rosto, roupa, lados, nada cortado.
2. O gerador não respeita o tamanho exato: recorte cada desenho, tire o fundo e monte as
   células de 256x256, com os pés na linha 240. Use a mesma escala em toda a grade.
3. Se o rosto ou a roupa mudou, gere de novo, no máximo 3 vezes. Não emende partes de
   imagens diferentes: a emenda aparece no cabelo e nas mangas.
4. Mostre ao dono. Só depois da aprovação, siga a parte "Pôr no jogo" da `criar-personagem`.
