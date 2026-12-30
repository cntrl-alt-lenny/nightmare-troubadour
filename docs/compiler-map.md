# Which compiler built what

Europe, measured with `tools/compiler_probe.py`. The table per module and address is
[`compiler-map.tsv`](compiler-map.tsv); the small test sources are in
[`compiler-probes/`](compiler-probes/).

## Answer

The likely original compiler is **mwccarm 1.2**. The samples do not distinguish base, sp2 and
sp2p3. The release dates favour base. A tier means a compiler version.

**Current build.** [The compiler table](../tools/compilers.py) defaults to `1.2/base`.
Two files in `src/main/`, `func_02037754.sp1p2.c` and `func_0203777c.sp1p2.c`, use `2.0/sp1p2`.
The small probes use a different structure layout from those files.

The table below summarises the original comparison. Its counts predate the correction that
keeps branch conditions and instruction kinds when masking addresses. They have not been
remeasured. A return sequence alone narrows the choice without identifying a compiler.
Where the published TSV lists `1.2/base` with `return shape only`, the tool now reports
`unknown`.

| Part | Fits | Ruled out | How sure |
| --- | --- | --- | --- |
| Konami code in main | base, sp2, sp2p3 | b56, sp3 and later | high |
| NitroSystem (NNS), NitroSDK, runtime library | base, sp2, sp2p3 | b56, sp3 and later | high |
| itcm from 0x01ff81d4 (NitroSDK) | base, sp2, sp2p3 | b56, sp3 and later | high; the interrupt handler, two functions, is assembly |
| ov020 (the duel) | base, sp2, sp2p3 | b56, sp3 and later | high |
| ov000, 003 to 010, 013, 019, 021, 022 | b56, base, sp2, sp2p3 | sp3 and later | good; b56 only by analogy with main |
| ov001, 002, 011, 012, 014 to 018 | b56, base, sp2, sp2p3 | sp3 and later | by the shape of the returns only, and one matching draft in ov001 (`store_order.c`) |
| start-up code in main, itcm before 0x01ff81d4 | b56, base, sp2, sp2p3 | sp3 and later | by the shape of the returns only |
| Thumb code | - | - | system call thunks and a few SDK routines, all assembly |

The bounds between the libraries in main come from the nearest functions with a known name. They are
right to a few functions, not to the byte.

## Evidence

**Returns.** Every module returns with `pop {.., lr}; bx lr`. Only 1.2/sp2p3 and earlier do that. The
one-step `pop {.., pc}` of sp3 and later occurs in two functions, both in the interrupt handler.

**Known source.** All 14,111 C files of the sister project were compiled with eight compilers and looked
up in the original. Files that some compiler refuses are left out. Functions of 32 bytes or more:

| | b56 | base | sp2 | sp2p3 | sp3, sp4 | 2.0/sp1p5 |
| --- | --- | --- | --- | --- | --- | --- |
| Functions of the original found | 1,147 | 1,223 | 1,223 | 1,223 | 203 | 108 |

76 fitted base, sp2 and sp2p3 but not b56. Examples include `Script_ApplyEffect` (main
`020262e4`), `Os_FormatTextToBuffer` (main `020478dc`), `NNSi_G3dFuncSbc_PRJMAP` (main
`02037d94`), `__num2dec` (main `0205c9b0`) and `Ov020_UpdateHandView` (ov020 `0225976c`).

Five drafts initially fitted only 2.0. The probes below show how different C gives the same
instruction shapes with 1.2/base at `02005a5c`, `02036278`, `02037754`, `0203777c` and
ov000 `021b7f04`. This comparison ignores target addresses.

**base, sp2 or sp2p3.** Of 10,663 functions that all three compile, 21 differ. 17 are Thumb, which this
game has no C for. In the other four base equals sp2 and only sp2p3 differs. The cause is that sp2p3
knows a `u8` or `u16` is never negative (`version_u8_as_short.c`, `version_u16_to_64.c`,
`version_u8_shifted_out.c`). A search of the European code for those shapes found no place that decides.

base is the choice because of the dates. The compilers say when they were built: base 13 May 2005, sp2
11 August 2005, sp2p3 11 October 2005. The Japanese game was in the shops on 21 July 2005
([Inside Games](https://www.inside-games.jp/article/2005/04/22/16167.html),
[Nintendo World Report](https://nintendoworldreport.com/game/1277/yu-gi-oh-nightmare-troubadour-nintendo-ds)),
before sp2 existed, and the three games share nine tenths of their functions byte for byte. A build between
base and sp2 that is not installed here remains possible.

**Flags.** 1,266 matching drafts, compiled again with 1.2/base and one flag changed:

| Change | Still match | | Change | Still match |
| --- | --- | --- | --- | --- |
| none | 1266 | | `-char unsigned` | 1258 |
| `-O3,p` | 1242 | | `-enum min` | 1260 |
| `-O2,p` | 1119 | | `-nointerworking` | 9 |
| `-O4,s` | 712 | | `-proc arm7tdmi` | 342 |
| `-inline auto` | 1224 | | `-proc v5te` | 351 |
| `-inline off` | 1236 | | `-lang=c++` | 1124 of 1137 |

So `-O4,p -inline noauto -char signed -enum int -interworking -proc arm946e` stands. The drafts come from a
project with those flags, which favours them a little, but no change won a function. `-str`, `-gccext`,
`-inline deferred` and `-sym` change nothing in these samples and stay open.

**C++.** ov003 to ov010 and ov020 have static constructors, 26 in all, so each has at least one C++ file. Their
shape is that of a global object with a constructor and a destructor (`static_object.cpp`). The `.ctor`
list of every other overlay is empty. That does not prove they are pure C.

**Linker and assembler.** Nothing unusual was seen. This was not tested on its own.

## Quirks

The probes identify functions by module and address. With `1.2/base` the default form fits.
Where there is a second form, `-d OTHER` changes the code or triggers the expected assembler
error for `nofralloc`. Any other compile failure leaves the comparison unproved.

| Shape | Function | Test |
| --- | --- | --- |
| Index an array in place instead of walking a pointer of your own. 1.2 makes the pointer itself, in the right register. | `Ov020_FindInHand` (ov020 `021bdc34`), `Ov020_ShuffleDeck` (ov020 `021bfaa0`) | `natural_loop.c`, `natural_loop2.c` |
| The order of `==` matters. 1.2 keeps it in the `cmp`; 2.0 gives the same code for both. | `Ov020_ResolvePikerusSecondSight` (ov020 `02215640`) | `compare_order.c` |
| A bit field compared with a word goes on the left, or its shift moves into the `cmp`. | `func_0200fef0` | `compare_order2.c` |
| Two stores near each other can come out in the opposite order. Try both. | `func_ov001_0225e2c0` | `store_order.c` |
| Same code, other registers: try the locals in the opposite order. | `func_0204033c`, `func_02041cac` | `declaration_order.c`, `declaration_order2.c` |
| `return` in every case of a `void` switch, not `break`. | `func_ov000_021b7f04` | `switch_return.c` |
| The long branch first, the short one in the `else`, where the original leaves early with `bxlt`. | `Text_SetSpaceWidth` (main `02005a5c`) | `branch_order.c` |
| Two neighbouring objects written together may be members of one struct. | `func_02037754`, `func_0203777c` | `one_struct.c`, `one_struct2.c` |
| An array inside a struct instead of `p[i + 2]`. | `func_02036278` | `array_member.c` |
| `nofralloc` is unknown. Leave it out; an `asm` function has no frame anyway. | `func_0205df44` | `asm_function.c` |

**Do not reverse the locals everywhere.** Done blindly on 2,435 sister files it won one function and lost 72.
Of the files written for 2.0, 30 needed the order they had. It is something to try on a draft whose
only difference is registers.

Also useful:

- base and sp2 refuse the sister's `intrinsics.h`: `__memcpy` must take `void *` as its source, without `const`.
- sp2 and sp2p3 refuse a struct with an unsized array inside another unsized array. base accepts it.
- A player in the duel state has 0x7cc bytes, against 0x868 in the sister project.

## Repeat it

    python tools/compiler_probe.py corpus --sister ../gx-spirit-caller/brain
    python tools/compiler_probe.py probes    # seconds
    python tools/compiler_probe.py flags --cc 1.2/base --sister ../gx-spirit-caller/brain
    python tools/compiler_probe.py map > build/compiler-map.tsv
