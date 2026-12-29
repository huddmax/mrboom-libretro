---
name: montar-e-testar
description: Compila o Mr. Boom, monta o Kaboom Family.app e testa. Use depois de mudar código ou artes, ou para instalar num Mac novo.
---

# Montar e testar

1. Num Mac novo: `xcode-select --install`, Homebrew e `brew install sdl2 sdl2_mixer minizip`.
2. Feche o jogo, se estiver aberto: a janela aberta continua na versão antiga.
3. Rode `Assets/mac/make_app.sh`. O `Kaboom Family.app` aparece ao lado da pasta do repositório.
4. Abra o app pelo Finder, não só pelo terminal, e olhe a tela que mudou.
5. Se mexeu nas regras da partida, rode `./mrboom --checkDemoMode`. Leva alguns minutos e deve
   terminar em `SUCCESS check demos`.
6. Diga o que foi testado e o que não foi, principalmente com os controles de verdade.
