<!-- markdownlint-disable MD033 -->
<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/logo-dark.png">
    <img src="assets/logo-light.png" alt="Yu-Gi-Oh! Nightmare Troubadour logo" width="560">
  </picture>
</p>

<h1 align="center">Nightmare Troubadour Decomp</h1>

<p align="center">
  <strong>A Nintendo DS game, turned back into C code that rebuilds it byte for byte.</strong>
</p>

<p align="center">
  <a href="#progress"><img src="https://img.shields.io/badge/ROMs_matched-3_of_3-7a4fd0?style=for-the-badge&labelColor=1f2429" alt="3 of 3 ROMs matched"></a>
  <a href="#progress"><img src="https://img.shields.io/badge/code_in_C_(Europe)-91%25-c43a8c?style=for-the-badge&labelColor=1f2429" alt="91% of the European code is in C"></a>
  <a href="#progress"><img src="https://img.shields.io/badge/functions_named_(Europe)-47%25-d9a520?style=for-the-badge&labelColor=1f2429" alt="47% of the European functions have a name"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/licence-MIT-5b6675?style=for-the-badge&labelColor=1f2429" alt="MIT licence"></a>
</p>

<p align="center">
  <a href="#progress">Progress</a> ·
  <a href="#look-inside">Look inside</a> ·
  <a href="#build-it">Build it</a> ·
  <a href="#contribute">Contribute</a> ·
  <a href="docs/overlays.md">Map of the game</a>
</p>

*Yu-Gi-Oh! Nightmare Troubadour* shipped as machine code only. This project rewrites it in readable C,
one function at a time. A function counts as matched when it compiles to exactly the same bytes as the original.
AI models do most of the work, and a different model reviews it.

It is the older sister of the *GX Spirit Caller* decompilation: that game grew out of this one,
so what was learned there is checked here and put to use again.

## Progress

<p align="center">
  <img src="https://github.com/cntrl-alt-lenny/nightmare-troubadour/raw/progress-visuals/progress-combined.svg" alt="Decompilation progress for the European, USA and Japanese versions" width="760">
</p>

<div align="center">

| | Europe | USA | Japan |
|---|:---:|:---:|:---:|
| **ROM rebuilds byte for byte** | ✅ | ✅ | ✅ |
| **Code in C** | 91% | 78% | 78% |
| **Functions named** | 47% | 46% | 46% |

</div>

<sub>30 December 2026. The European version comes first; the USA and Japanese C is made from it, wherever it gives exactly their bytes.
Until a function is in C, the build takes it from your own copy of the game, which is why all three ROMs already match in full.
The chart above updates itself.</sub>

<p align="center">
  <img src="assets/game-map.svg" alt="What the game code is made of: the duel 51%, engine and libraries 25%, decks and cards 9%, story and map 9%, menus and the rest 4%, wireless 2%" width="760">
</p>

<details>
<summary><strong>Heatmaps</strong>: every source file as one cell, sized by bytes</summary>
<br>
<p align="center"><strong>Europe</strong><br><img src="https://github.com/cntrl-alt-lenny/nightmare-troubadour/raw/progress-visuals/progress-heatmap-eur.svg" alt="Heatmap of the European version" width="100%"></p>
<p align="center"><strong>USA</strong><br><img src="https://github.com/cntrl-alt-lenny/nightmare-troubadour/raw/progress-visuals/progress-heatmap-usa.svg" alt="Heatmap of the USA version" width="100%"></p>
<p align="center"><strong>Japan</strong><br><img src="https://github.com/cntrl-alt-lenny/nightmare-troubadour/raw/progress-visuals/progress-heatmap-jpn.svg" alt="Heatmap of the Japanese version" width="100%"></p>
</details>

## Look inside

Can you play Monster Reborn? This is how the game stores the check:

```asm
ldr   r0, [pc, #48]     @ 0x12fb
mov   r4, r1
bl    0x021c4588
cmp   r0, #0
addgt sp, sp, #4
movgt r0, #0
popgt {r4, r5, lr}
bxgt  lr
```

And this is [the same check in our C](src/overlay020/Ov020_CanActivateMonsterReborn.c):

```c
if (Ov020_CountActiveCards(0x12FB) > 0) {
    return 0;
}
```

The odd part is card `0x12FB`. While it is active nobody may use Monster Reborn, yet the game's own card list has no such card.

More to explore:

<div align="center">

| Read this | To find out |
|---|---|
| 🗺️ [What each part does](docs/overlays.md) | Where the duel, the kiosk and everything else live |
| 🔧 [How the compiler thinks](docs/compiler-quirks.md) | Why the same C can give different machine code |
| 📐 [How our C is written](docs/source-style.md) | What makes a matched function readable as well |
| 📌 [Decisions](docs/state.md) | What was decided, and why |

</div>

## Build it

You need your own dump of the game: this repository contains no ROMs.
Put it in `orig/` as [BUILD.md](BUILD.md) explains, then:

```bash
python tools/configure.py eur   # or usa, jpn
ninja sha1                      # builds the ROM and compares it with yours
```

## Contribute

One matched function, or one name you can explain, is a good pull request.
Start with [BUILD.md](BUILD.md), the [source style](docs/source-style.md) and the [review rules](AGENTS.md).

## Credits

Built with [ds-decomp](https://github.com/AetiasHax/ds-decomp), [objdiff](https://github.com/encounter/objdiff)
and [wibo](https://github.com/decompals/wibo), from the [dqix](https://github.com/StanHash/dqix) template.

Konami made the game. This is an unofficial fan project for education and research, not affiliated with Konami.
Our work is under the [MIT licence](LICENSE); some files contain text under [other terms](THIRD-PARTY.md).
The logo belongs to the owners of the game, and our licence does not cover it.
