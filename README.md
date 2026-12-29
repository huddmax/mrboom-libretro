# Kaboom Family 💥

![Kaboom Family](Assets/screenshots/title.jpg)

Fiz este jogo como uma **surpresa para a minha família**: cada um virou um personagem, com
desenho, montaria e frase próprios. Eles amaram!

Foi feito com a ajuda de duas IAs: o **Codex** gerou os desenhos e o **Claude** (Claude Code)
escreveu o código, montou as telas e testou. As ideias, as escolhas e as aprovações foram minhas.

*I made this game as a surprise for my family: each of them became a character. The art was
generated with Codex, and the code was written with Claude. They loved it!*

| Escolha do personagem | Partida | Vitória |
|---|---|---|
| ![](Assets/screenshots/choose.jpg) | ![](Assets/screenshots/match.jpg) | ![](Assets/screenshots/victory.jpg) |

**O que mudou em relação ao jogo original:** 8 personagens com montarias, tela para escolher o
seu, telas de início, medalhas, empate e vitória em alta resolução, e partidas mais longas.

**Para jogar no Mac** (testado em Apple Silicon), com o Homebrew instalado:

```sh
brew install sdl2 sdl2_mixer minizip
git clone https://github.com/huddmax/mrboom-libretro.git
cd mrboom-libretro
Assets/mac/make_app.sh
```

O `Kaboom Family.app` aparece ao lado da pasta. A bomba entra no jogo e confirma, o direcional
escolhe e pular cancela.

**Créditos:** Kaboom Family é baseado no [Mr.Boom](https://github.com/Javanaise/mrboom-libretro),
da Remdy Software, com licença MIT. Obrigado a todos que criaram o original! O texto dele
continua abaixo.

---

## Mr.Boom port for RetroArch/Libretro and SDL.

Mr.Boom is a Bomberman clone for the [RetroArch platform](http://www.retroarch.com) and was converted from DOS assembly using [asm2c](https://github.com/frranck/asm2c).

It runs on all RetroArch platforms: Android, Linux, Mac OS X, Nintendo Gamecube (NGC), Nintendo Switch, Nintendo Wii, Raspberry Pi, Sony Playstation 3 (PS3), Sony Playstation Portable (PSP), Sony Playstation 2, Windows, Xbox, Xbox360...

It can also be compiled as a stand-alone version using SDL1.2 (for the Atari Falcon version) or SDL2.

![alt tag](tools/tests/screenshots/mrboom-5.gif)

Mr.Boom supports up to 8 players and features like netplay, AI bots [(new C++ feature)](ai/), pushing bombs, remote controls and kangaroo riding...

Check the [Downloading and Playing Mr. Boom Core](https://youtu.be/_0rw36mA9mM) video.

You can find netplay games by joining the [retroarch discord channel](https://discord.com/invite/C4amCeV).

### Options available:

- Color, Sex or Skynet team modes.

### Packages available:

[![Packaging status](https://repology.org/badge/vertical-allrepos/mrboom.svg)](https://repology.org/metapackage/mrboom)

### Compiling the Libretro version:

```sh
git submodule update --init
make clean
make
```

to test locally on OSX:
```sh
xattr -w com.apple.provenance true  mrboom_libretro.dylib
```


### Compiling the SDL2 version:
- OSX: 
```sh
brew install sdl2 minizip SDL2_mixer
git submodule update --init
make clean
make mrboom LIBSDL2=1
make install
```
- Linux Debian/Ubuntu family:
```sh
apt-get install build-essential libsdl2-dev libopenmpt-modplug-dev libsdl2-mixer-dev libminizip-dev
git submodule update --init
make clean
make mrboom LIBSDL2=1
make install
```
- Linux RedHat family:
```sh
yum install SDL2-devel SDL2_mixer-devel minizip-devel libopenmpt-modplug-devel
git submodule update --init
make clean
make mrboom LIBSDL2=1
make install
```
- Linux openSUSE family:
```sh
zypper install gcc gcc-c++ make SDL2-devel libmodplug-devel SDL2_mixer-devel minizip-devel
git submodule update --init
make clean
make mrboom LIBSDL2=1
make install
```

- Windows (Use the Mingw-w64 64 bits shell from [msys2](http://www.msys2.org/)):
```sh
pacman -S mingw-w64-x86_64-toolchain
pacman -S mingw-w64-x86_64-SDL2_mixer
pacman -S mingw-w64-x86_64-SDL2
pacman -S mingw-w64-x86_64-libmodplug
pacman -S make
git submodule update --init
make clean
make mrboom LIBSDL2=1 MINGW=mingw64
```

### Compiling the 68060/SDL1.2 version: 
- Ubuntu/Atari Falcon 60 cross-compiling: 
```sh
sudo apt install cross-mint-essential
sudo apt install ldg-m68k-atari-mint
```
install FLAC mikmod gem ldg vorbisfile vorbis ogg mpg123 libs from https://tho-otto.de/crossmint.php

TODO: remove the unused ones here?

zlib needs a compiled with minizip library version from http://tho-otto.de/download/zlib1211.zip
cp zlib/usr/lib/m68020-60/libz.a  in /usr/m68k-atari-mint/sys-root/usr/lib/m68020-60/

copy the headers from http://www.zlib.net/zlib-1.2.11.tar.xz
cp -rf zlib-1.2.11/contrib/minizip /usr/m68k-atari-mint/sys-root/usr/include


TODO: recompile all the libs in -O3, some are in -O2
```
git submodule update --init
make clean
make mrboom LIBSDL=1 FALCON=1
```



