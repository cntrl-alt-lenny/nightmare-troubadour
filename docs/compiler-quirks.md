# Compiler quirks

What the compilers do that a first attempt at matching a function will not expect. Each entry says
what you see, why, what to do and which compilers it concerns.

**All of it was learned on another game**, GX Spirit Caller, with the same family of compilers. The
functions named as examples are in that game, not in this one. There the default was 2.0; this game
was built with 1.2, so entries marked 2.0 matter only if a part of this game turns out to use it.
Add what this game teaches, with a function that shows it, and correct what proves wrong here.

Which file name picks which compiler is in [`tools/compilers.py`](../tools/compilers.py).

What this game's own compiler wants, each with a tested example, is in [`compiler-map.md`](compiler-map.md#quirks).
This file is wider: it covers later compilers too, which this game has not needed so far.

## Picking the tier

### Two-step epilogue: `pop {regs, lr}; bx lr`

- **See:** the body matches but the return is `pop {..., pc}` where the target
  has `pop {..., lr}` then `bx lr`.
- **Cause:** only mwcc 1.2 up to sp2p3 emits the two-step return. No flag
  or pragma makes 2.0 do it (`-O0` does, but also spills arguments).
- **Do:** use such a compiler. In this game it is the default.
- **Tier:** 1.2/base, the default.

### `push` without r3 plus `sub sp, #4`, returning `pop {..., pc}`

- **See:** 2.0 pushes an extra `r3` to keep the stack 8-aligned, while the
  target pushes the real registers and does `sub sp, sp, #4`.
- **Cause:** that prologue with a one-step return is 1.2/sp3 and 1.2/sp4 only.
- **Do:** rename to `.legacy_sp3.c`. Classify by the epilogue first:
  `sub sp, #4` appears in both 1.2 tiers and is sometimes absent from
  either, so only the pop shape tells 1.2/base from the later two.
- **Tier:** 1.2/sp4.

### Thumb switch: `add r0, pc; bx r0`

- **See:** a Thumb function with a jump table is right except at the jump. The target has
  `add r0, pc` and `bx r0`; yours has `add pc, r0`, and the offsets around it move by two bytes.
- **Cause:** the patch level. Only 1.2/base, 1.2/sp2 and 1.2/b56 give the `bx` form.
- **Do:** try these three, 1.2/base first.
- **Tier:** 1.2, Thumb.

### Leaf function with a completely different shape

- **See:** no prologue at all, yet the 2.0 compile diverges from the first few
  instructions, with a different instruction count.
- **Cause:** 2.0 has peepholes the 1.2 tiers lack. It turns a 16-bit mask
  `and` into an `lsl`/`lsr` pair, folds several MMIO base addresses into one,
  rewrites `ands; bne` as `tst; bne` and uses `mvn` where flat thunks had
  `sub`.
- **Do:** try the same body on 1.2 before reshaping the C.
- **Tier:** 2.0 (the fix is 1.2/base).

### One word too long on 2.0/sp1p5

- **See:** a one-step (`pop {..., pc}`) function that is right except for one to eight extra words.
  Where the target stores several registers with one `stm`, ours stores the last on its own.
- **Cause:** the patch level.
- **Do:** compile the same C as `.sp1p2.c` before reshaping it.
- **Tier:** 2.0/sp1p2.

## Reading objdiff

### objdiff under 100% on a unit that links byte-identical

- **See:** `ninja sha1` passes but a `.sp1p2.c`, `.legacy.c`, `.legacy_sp3.c`
  or `.s` unit is not counted as matched.
- **Cause:** objdiff compares unlinked objects, and our objects carry more or
  different relocation records than `dsd delink`'s. `objdiff_resolve_relocs.py`
  applies relocations to a fixed base before the comparison, which fixed most
  of these. A hand-written `.s` with raw `.word` literals can still differ.
- **Do:** trust the three-ROM SHA-1. Look at the resolved diff only for a real
  byte difference.
- **Tier:** all.

### `ninja report` fails for units you did not touch

- **See:** objdiff-cli panics in its ARM code, or reports a missing target
  object.
- **Cause:** an upstream objdiff bug on `.text` with no function symbol, and
  routed units whose object was never built.
- **Do:** nothing. `objdiff_filter_panic_units.py` drops those units before the
  report. Do not "fix" them in source.
- **Tier:** none (tooling).

## Layout and linking

### Two-byte shifts after a Thumb unit

- **See:** everything after a small Thumb unit is shifted by 2 bytes.
- **Cause:** mwcc emits Thumb `.text` 4-aligned, dsd's linker script has
  `ALIGNALL(4)` and mwasmarm pads `.text` to a multiple of 4.
  `patch_section_align.py` and `patch_lcf_arm9_align.py` undo all three in the
  build.
- **Do:** check that those build steps ran (a full `ninja`).
- **Tier:** all.

### `Undefined: "func_<addr>"` from a `bl`

- **See:** the link fails on a call into an address that several overlays
  share.
- **Cause:** dsd cannot tell which overlay the call targets.
- **Do:** find out which one is meant, and correct the open line in `relocs.txt` with that evidence.
- **Tier:** none (analysis).

## What a symptom means

The last column names a Spirit Caller function that shows it.

| You see | It means | Example |
|---|---|---|
| A global word stays in a register through a loop (2.0) | It is a variable of its own, not a member of a struct | `func_02008024` |
| Several variables share one address word | The original file defines them; 2.0 then stores all but the last in reverse order, and the last one after them | `func_02008024` |
| `rsb` reads a register that nothing sets | 2.0/sp1p2 loses a term of `(x << 12) * 255`. Write that expression and use `.sp1p2.c` | `func_ov000_021afb10` |
| An address is held over a call, outside a loop | It is a string literal written in place. The address of anything else, the same text as an `extern` array included, is formed again | `func_ov002_0229f7e8` |
| An address is loaded again inside a loop | It is a local pointer to the table that got no register | `func_0201eaa0` |
| Constants stay inside a loop (1.2) | More than one block enters the loop, or it is not entered directly | `func_0205cbb8` |
| Constants have left a loop that should keep them | A call in the loop passes an address as `int`. Declare the parameter as a pointer | `func_0205cbb8` |
| Two loads keep their source order against the scheduler | Both are `volatile` | `DwcMatch_QueryServers` |
| An address is split into two parts | The parts show the real structure inside the structure | `Wifi_OnFriendRemoved` |
| The right side of a sum comes first (1.2) | That is the compiler's order of evaluation | `GetCharIndex1D` |
| Load, store, load, store before a call | The arguments are separate | `func_0205cbb8`, call of `func_0205fd94` |
| Load, load, store, store before a call | A structure is copied or passed by value | `func_0205cbb8`, `callback` |
| A test whose result is not used | An `if` whose body was compiled out | `Story_HandleChapter45`, `Ov002_UpdateTurnPlayerStub` |
| One instruction that C cannot express, such as `clz` | A one-line inline helper in the original, not a function in assembly. Whether we write such helpers is not decided | `NNS_G2dCharCanvasInitForOBJ1D` |

## Source shape

### Pool words: one too many, or one too few

- **See:** the target loads the same address from one pool word where you get
  two, or from two words where you get one.
- **Cause:** mwcc deduplicates pool literals by symbol.
- **Do:** to get one word, use one global, not two views of it, and try
  `.legacy_sp3.c`. To get two, declare two distinct externs and alias the
  second in `symbols.txt`.
- **Tier:** one word is `.legacy_sp3.c`; two words is 2.0.

### Predicated instead of branched, or the reverse

- **See:** `moveq`/`addne` runs where the target branches, or the reverse.
- **Cause:** mwcc if-converts short bodies. The spelling of the test matters:
  `if (!p)` and `if (p == 0)` compile differently. Conditional moves follow
  the source's true-branch order.
- **Do:** try `!p`; flip the ternary or the guard polarity; use `goto` to a
  shared tail where the target branches to it. Each guard in a function can
  need a different form.
- **Tier:** 2.0 mainly.

### A load the target repeats is missing

- **See:** the target reads a field twice, or again right after storing it;
  you get one load.
- **Cause:** common-subexpression elimination, even with no aliasing. It does
  not merge two reads if only one of them goes through a pointer to `const`.
- **Do:** for one field read twice in a row, read it once through a `const`
  pointer, as a small inline accessor does: `getIndex` in `Sound_UpdatePlayback`.
  Without the `const` there, one load is gone. If the original repeats the load
  in several functions, make that one struct member `volatile`, not the whole
  struct or pointer (`type` of the match record in `Dwc_HandlePeerDisconnect`). Re-reading through an output
  pointer, not a local, does the same for out-parameters.
- **Tier:** all.

### Same instructions, different registers

- **See:** a register-letter swap and nothing else.
- **Cause:** the allocator follows fixed rules. Values are numbered: first the
  parameters, then the optimiser's temporaries, the named locals (2.0: the
  first declared gets the highest number; 1.2: the last declared) and the
  unnamed temporaries. Higher numbers choose first and take the lowest free
  register.
- **Do:** reorder the declarations to the target's order, swap commutative
  operands, keep the incoming arguments live the way the target does, cast
  pointer arithmetic to integers to control the base register. If the swap
  survives a few tries, more variants do not help, but it is no dead end
  either: the cause is then mostly outside the function's own text. Check the
  declarations of the callees, whether a variable belongs to this file, and
  the other compiler tiers.
- **Tier:** all.

### Shifts and masks come out wrong

- **See:** one `and` where the target has `lsl`/`lsr`, or the reverse; a
  modulo that is a `mul` where the target has `smull`.
- **Cause:** mwcc rewrites masks and shift pairs in its own preferred form.
- **Do:** use a real C bitfield to get the shift pair, `unsigned char` rather
  than `& 0xff` to keep the byte mask, and write `%` directly rather than
  expanding it by hand.
- **Tier:** 2.0.

### A `switch` from a jump table is off by one everywhere

- **See:** very low match on a function whose dispatch is
  `addls pc, pc, idx, lsl #2`.
- **Cause:** ARM reads `pc` as the instruction's address plus 8, so case 0 is
  the table's second row.
- **Do:** read the table from one row after the dispatch instruction.
- **Tier:** all.

### An offset above 0xfff is stored to the wrong address

- **See:** the target does `add` then `str [rN, #off]`; your compile folds
  both into one `str` whose offset has lost its high bits.
- **Cause:** a 2.0 constant-folding bug; no C spelling tried avoids it.
- **Do:** nothing found yet.
- **Tier:** 2.0.

### Maths: write the operator, not the call

- **See:** a call to a helper such as `_u32_div_f`, `_s32_div_f`, `_dls` or `_deq`.
- **Cause:** the compiler calls these itself for `/`, `%`, `<` and `==`.
- **Do:** give the helper its real name in `symbols.txt` and write the operator. One call gives both
  the quotient and the remainder. A `<` on doubles answers in the flags (`bl _dls; bcs`), so no
  explicit call can match it. Inside the maths library itself keep explicit calls.
- **Tier:** all.

### One bit of a 16-bit hardware register

- **See:** the arguments of the next call are prepared before the register is written, not after.
- **Cause:** `REG &= x` lets the compiler move them.
- **Do:** read the register into a `u16` local, change the local, write it back.
- **Tier:** 2.0; try it on 1.2.

### Right bytes, but a reference to another name

- **See:** `fastmatch.py` or `check_references.py` objects to a reference with the right address.
- **Cause:** the original names a label inside or just after an object, and yours is written as
  `object + offset`.
- **Do:** try declaring that label itself. Some labels fall inside a real array or structure and are
  no variables; then this is wrong.
- **Tier:** all.
