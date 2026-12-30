"""Check record declarations against the original games, including functions that did not port.

Trace relocated addresses and typed pointer arguments in equal-sized pairs. A symbol inside an
object (also common in EUR) is not necessarily its end. Report those cases, complex
C declarations, indirect accesses and incomplete coverage rather than assuming agreement.
"""
from __future__ import annotations

import re
from bisect import bisect_right
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path
from typing import TYPE_CHECKING

import check_call_mismatches as calls

if TYPE_CHECKING:
    from region_sync import Key, Names, Region


@dataclass
class Record:
    path: str
    name: str
    start: int
    end: int
    body: str
    unsupported: str = ""
    fields: list[Member] | None = None
    size: int | None = None


@dataclass
class Member:
    name: str
    offset: int
    size: int
    alignment: int
    declaration: str


def records(path: str, text: str):
    """Locate definitions, keeping the original offsets for a possible regional replacement."""
    pattern = r"\b(?:typedef\s+)?(struct|union)\b\s*(\w+)?\s*(:[^;{}]+)?\{"
    for m in re.finditer(pattern, text):
        depth = 1
        for brace in re.finditer(r"[{}]", text[m.end():]):
            depth += 1 if brace[0] == "{" else -1
            if not depth:
                end = m.end() + brace.start()
                break
        else:
            continue
        alias = re.match(r"\s*\**\s*(\w+)", text[end + 1:])
        anonymous = not m[2] and not m[0].startswith("typedef")
        name = alias[1] if alias and (not m[2] or m[0].startswith("typedef")) else m[2]
        reason = "derived" if m[3] else "union" if m[1] == "union" else "anonymous" if anonymous else ""
        # A conditional C/C++ definition can close on either side of an #else.
        alternate = re.match(r"\s*;\s*typedef\s+\w+\s+(\w+)\s*;\s*#else", text[end + 1:])
        if alternate and not name:
            name = alternate[1]
        label = name or f"anonymous {m[1]} at line {text.count(chr(10), 0, m.start()) + 1}"
        yield Record(path, label, m.end(), end, text[m.end():end], reason or ("" if name else "anonymous"))


def dimensions(bounds: str) -> int | None:
    count = 1
    for value in re.findall(r"\[([^]]*)\]", bounds):
        if not re.fullmatch(r"0[xX][0-9A-Fa-f]+|[1-9]\d*", value.strip()):
            return None
        count *= int(value, 0)
    return count


def fixed_body(record: Record, text: str) -> str:
    """Resolve simple array products and full 32-bit bitfield groups, leaving other syntax unsupported."""
    body = record.body
    if re.search(r"\[[^]]*\*", body):
        constants = dict(re.findall(r"(?m)^#define\s+(\w+)\s+(\d+)\s*$", text))
        for enum in re.findall(r"\benum\s*\{([\w\s,]+)\}", text):
            constants.update({name.strip(): str(i) for i, name in enumerate(enum.split(","))})

        def product(m):
            a, b = (constants.get(x, x) for x in m.groups())
            return f"[{int(a) * int(b)}]" if a.isdecimal() and b.isdecimal() else m[0]

        body = re.sub(r"\[\s*(\w+)\s*\*\s*(\w+)\s*\]", product, body)
    if ":" in body:
        def word(m):
            widths = [int(n) for n in re.findall(r":\s*(\d+)", m[0])]
            first = re.match(r"u32\s+(\w+)", m[0])
            return f"u32 {first[1]};" if first and sum(widths) == 32 and min(widths) else m[0]
        body = re.sub(r"(?:\bu32\s+(?:\w*\s*:\s*\d+\s*[,;]\s*)+)+", word, body)
        body = re.sub(r"\bunion\s*\{\s*struct\s*\{\s*u32\s+\w+;\s*\};\s*(u32\s+\w+;)\s*\};", r"\1", body)
    return body


def measure(record: Record, types: dict[str, tuple[int, int]], body: str) -> tuple[int, int] | None:
    """The simple fixed-width subset of the DS ABI. Never infer offsets from comments."""
    if record.unsupported or re.search(r"[{}:#]", body):
        return None
    members = []
    offset, alignment = 0, 1
    for decl in body.split(";"):
        if not decl.strip():
            continue
        m = re.fullmatch(r"((?:(?:const|volatile|struct|signed|unsigned)\s+)*\w+)([\s*].*)", " ".join(decl.split()))
        if not m:
            return None
        base = m[1].split()[-1]
        for part in m[2].split(","):
            match = re.fullmatch(r"(\**)\s*(\w+)((?:\s*\[[^\]]*\])*)", part.strip())
            if not match:
                return None
            shape = (4, 4) if match[1] else types.get(base)
            count = dimensions(match[3])
            if not shape or count is None:
                return None
            size, align = shape
            offset = (offset + align - 1) // align * align
            alignment = max(alignment, align)
            members.append(Member(match[2], offset, size * count, align, m[1] + " " + part.strip() + ";"))
            offset += size * count
    if not members:
        return None
    record.fields = members
    record.size = (offset + alignment - 1) // alignment * alignment
    return record.size, alignment


def measure_all(items: list[Record], text: str, headers=None) -> None:
    types = {t: (n, n) for n, names in [(1, "char s8 u8"), (2, "short u16 s16"),
                                        (4, "int unsigned signed long float u32 s32 fx32 BOOL")]
             for t in names.split()}
    for name in re.findall(r"\btypedef\s+[^;{}()]+\(\s*\*\s*(\w+)\s*\)\s*\(", text):
        types[name] = (4, 4)
    bodies = {id(r): fixed_body(r, headers[r.path] if headers else text) for r in items}
    todo = items.copy()
    while todo:
        remaining = []
        for item in todo:
            shape = measure(item, types, bodies[id(item)])
            if shape:
                types[item.name] = shape
            else:
                remaining.append(item)
        if len(remaining) == len(todo):
            break
        todo = remaining


def accesses(region: Region, key: Key, size: int, wanted: set[Key], decoders: dict, args=None) -> dict:
    """Follow literal loads, register copies and constant displacements. Stop at clobbers."""
    mod, start = key
    literals = {a: ((m, addr), add) for a, kind, addr, add, m in region.relocs_in(mod, start, start + size)
                if kind == "load" and (m, addr) in wanted}
    if not literals and not args:
        return {}
    import capstone as cs
    from capstone import arm

    thumb = key in region.thumb
    if thumb not in decoders:
        decoder = cs.Cs(cs.CS_ARCH_ARM, cs.CS_MODE_THUMB if thumb else cs.CS_MODE_ARM)
        decoder.detail = True
        decoders[thumb] = decoder
    regs = {arm.ARM_REG_R0 + i: (name, 0) for i, name in (args or {}).items()}
    found = {}
    data = region.original(mod, start, start + size, mask=False)
    instructions = list(decoders[thumb].disasm(data, start))
    branches = defaultdict(list)
    live = True
    for i, ins in enumerate(instructions):
        # Merge only addresses known on every path into this instruction.
        if ins.address in branches:
            paths = branches[ins.address] + ([regs] if live else [])
            regs = {r: v for r, v in paths[0].items() if all(p.get(r) == v for p in paths)}
            live = True
        if not live:
            continue
        if ins.id == arm.ARM_INS_POP and ins.cc != arm.ARM_CC_AL:
            # A conditional epilogue only restores registers on the path that returns.
            if arm.ARM_REG_PC in ins.regs_access()[1]:
                continue
            if i + 1 < len(instructions):
                following = instructions[i + 1]
                if following.id == arm.ARM_INS_BX and following.cc == ins.cc and following.op_str == "lr":
                    continue
        if ins.address in literals:
            regs.clear()
            continue
        op = ins.operands
        new = None
        if len(op) >= 2 and op[1].type == arm.ARM_OP_MEM and not ins.writeback:
            mem = op[1].mem
            if mem.base == arm.ARM_REG_PC and ins.id == arm.ARM_INS_LDR and not mem.index:
                pc = (ins.address + (4 if thumb else 8)) & ~3
                new = literals.get(pc + mem.disp)
            elif mem.base in regs and not mem.index and ins.mnemonic.startswith(("ldr", "str")):
                base, at = regs[mem.base]
                found[ins.address-start] = (base, ins.mnemonic, mem.base, op[0].reg, at + mem.disp)
        elif (len(op) == 3 and ins.id in (arm.ARM_INS_ADD, arm.ARM_INS_SUB)
              and op[1].type == arm.ARM_OP_REG and op[1].reg in regs and op[2].type == arm.ARM_OP_IMM):
            base, at = regs[op[1].reg]
            new = base, at + (op[2].imm if ins.id == arm.ARM_INS_ADD else -op[2].imm)
            found[ins.address-start] = (base, ins.mnemonic, op[1].reg, op[0].reg, new[1])
        elif ins.id == arm.ARM_INS_MOV and len(op) == 2 and op[1].type == arm.ARM_OP_REG:
            new = regs.get(op[1].reg)
        for reg in ins.regs_access()[1]:
            regs.pop(reg, None)
        if ins.id in (arm.ARM_INS_BL, arm.ARM_INS_BLX):
            for reg in (arm.ARM_REG_R0, arm.ARM_REG_R1, arm.ARM_REG_R2, arm.ARM_REG_R3, arm.ARM_REG_R12):
                regs.pop(reg, None)
        elif ins.id in (arm.ARM_INS_B, arm.ARM_INS_BX, arm.ARM_INS_POP):
            if ins.id == arm.ARM_INS_B and op[0].imm > ins.address:
                branches[op[0].imm].append(regs.copy())
            if ins.cc == arm.ARM_CC_AL and arm.ARM_REG_PC in ins.regs_access()[1]:
                live = False
        if new and ins.cc == arm.ARM_CC_AL:
            regs[op[0].reg] = new
    return found


def load_use(region: Region, key: Key, at: int, size: int, reg: int, decoders: dict):
    """Identify a nearby comparison or direct call using the loaded argument."""
    from capstone import arm

    mod, start = key
    data = region.original(mod, start + at, start + min(size, at + 16), mask=False)
    instructions = decoders[key in region.thumb].disasm(data, start + at, count=4)
    next(instructions)
    for ins in instructions:
        if ins.cc != arm.ARM_CC_AL:
            break
        if ins.id == arm.ARM_INS_BL and arm.ARM_REG_R0 <= reg <= arm.ARM_REG_R3:
            for _, kind, addr, add, module in region.relocs_in(mod, ins.address, ins.address + ins.size):
                if kind.endswith("_call") and not add:
                    return "call", (module, addr)
            break
        reads, writes = ins.regs_access()
        if ins.id == arm.ARM_INS_CMP and reg in reads:
            return "cmp", ins.op_str
        if reg in reads or reg in writes or arm.ARM_REG_PC in writes:
            break
    return None


def coincident_loads(names: Names, key: Key, target: Key, size: int, before, after, at: int, decoders) -> bool:
    """Two unrelated loads can land at the same instruction offset after scheduling.

    Require both to have unchanged counterparts in the same ordered access prefix,
    one feeding the same mapped call and the other the same comparison. A moved
    field, a swap or an unknown use cannot explain away a contradiction.
    """
    base, op, _, reg, old = before[at]
    if op != "ldr" or old == after[at][-1]:
        return False
    uses = set()
    ours = ((i, row[1:]) for i, row in before.items() if row[0] == base)
    theirs = ((j, row[1:]) for j, row in after.items() if row[0] == after[at][0])
    for (i, left), (j, right) in zip(ours, theirs, strict=False):
        if left != right:
            return False
        if at not in (i, j):
            continue
        first = load_use(names.eur, key, i, size, reg, decoders)
        second = load_use(names.other, target, j, size, reg, decoders)
        if not first or not second:
            return False
        kind, value = first
        if second != (kind, names.map.get(value) if kind == "call" else value):
            return False
        uses.add(kind)
        if i >= at and j >= at:
            return uses == {"cmp", "call"}
    return False


def offsets(names: Names, bases: set[Key], arguments=None) -> dict:
    """Use independently decoded instructions in both images, including rejected ports."""
    sizes = [{(m, a): n for m, rows in r.functions.items() for a, n in rows} for r in (names.eur, names.other)]
    targets = {names.map[k] for k in bases}
    decoders = {}
    seen = defaultdict(lambda: defaultdict(set))
    for key, size in sizes[0].items():
        target = names.map.get(key)
        if not target or sizes[1].get(target) != size:
            continue
        args = (arguments or {}).get(key)
        before = accesses(names.eur, key, size, bases, decoders, args)
        if not before:
            continue
        after = accesses(names.other, target, size, targets, decoders, args)
        for at, (base, *op, old) in before.items():
            if at in after and after[at][:-1] == (names.map.get(base, base), *op):
                if coincident_loads(names, key, target, size, before, after, at, decoders):
                    seen[base][old].add(old)
                    seen[base][after[at][-1]].add(after[at][-1])
                else:
                    seen[base][old].add(after[at][-1])
    return seen


def spans(region: Region) -> dict:
    locations = defaultdict(list)
    for mod, addr in sorted(region.symbol_at):
        locations[mod].append(addr)
    result = {}
    for mod, addresses in locations.items():
        for addr in addresses:
            end = next((b for a, b in region.sections.get(mod, {}).values() if a <= addr < b), None)
            i = bisect_right(addresses, addr)
            if i < len(addresses) and (end is None or addresses[i] <= end):
                result[mod, addr] = addresses[i] - addr
    return result


def shorter(record: Record, length: int, evidence: dict, source: str) -> str | None:
    """Keep only observed members of a shorter record, with opaque gaps.

    Require the same shift at multiple fields including the very end. Never guess
    which unobserved field disappeared, or drop a field with conflicting evidence.
    """
    fields = {f.offset: f for f in record.fields}
    shift = length - record.size
    if shift >= 0 or not evidence or any(len(v) != 1 for v in evidence.values()):
        return None
    # A second element of an array must agree with its first element.
    for at in evidence.keys() - fields.keys():
        owner = next((f for f in record.fields if f.offset < at < f.offset + f.size), None)
        if not owner or owner.offset not in evidence or evidence[at] != {
                v + at - owner.offset for v in evidence[owner.offset]}:
            return None
    pairs = [(fields[k], next(iter(evidence[k]))) for k in sorted(fields.keys() & evidence.keys())]
    if sum(f.offset != pos for f, pos in pairs) < 2 or pairs[0][1] != 0:
        return None
    lines, end, moved = [], 0, False
    for f, pos in pairs:
        moved |= f.offset != pos
        if pos < end or pos % f.alignment or pos != f.offset + (shift if moved else 0):
            return None
        if pos > end:
            lines.append(f"    unsigned char unk{end:02x}[{pos - end:#x}];")
        comment = re.search(rf"\b{f.name}\b[^;\n]*;[ \t]*/\* *(.*?) *\*/", source)
        note = re.sub(r"^0x[\da-fA-F]+\b:?\s*", "", comment[1]) if comment else ""
        lines.append(f"    {f.declaration} /* {pos:#04x}{': ' + note if note else ''} */")
        end = pos + f.size
    if end != length or length % max(f.alignment for f, _ in pairs):
        return None
    return "\n" + "\n".join(lines) + "\n"


def pointer_args(names: Names, records: set[str], sources) -> dict:
    """Only a simple prefix of single-word arguments has known register numbers."""
    options = defaultdict(set)
    for text, private in sources:
        for m in re.finditer(r"(?m)^(?:extern\s+)?[\w \t*]+[ *](\w+)\s*\(([^;{}()]*)\)\s*[;{]", text):
            key = names.eur.address_of.get(m[1])
            if key not in names.map:
                continue
            for i, arg in enumerate(calls.split_list(m[2])[:4]):
                ptr = re.fullmatch(r"(?:(?:const|volatile|struct)\s+)*(\w+)\s*\*\s*\w*", arg)
                if ptr:
                    if ptr[1] in records and ptr[1] not in private:
                        options[key, i].add(ptr[1])
                elif not re.fullmatch(r"(?:(?:const|unsigned|signed)\s+)*"
                                      r"(?:int|char|short|long|[su](?:8|16|32)|BOOL)(?:\s+\w+)?", arg):
                    break
    args = defaultdict(dict)
    for (key, i), types in options.items():
        if len(types) == 1:
            args[key][i] = next(iter(types))
    return args


def resize_array(r: Record, text: str, seen: dict) -> tuple[str, str, int] | None:
    """Infer a smaller row count only if it uniquely explains a uniformly shifted tail."""
    changes = {n - k for k, values in seen.items() for n in values if k != n}
    if len(changes) != 1 or not r.size:
        return None
    shift = changes.pop()
    if shift >= 0 or sum(seen.get(f.offset) == {f.offset + shift} for f in r.fields) < 2:
        return None

    def fits(end):
        return all((k < end + shift and v == {k}) or (k >= end and v == {k + shift}) for k, v in seen.items())

    if any(f.size == -shift and fits(f.offset + f.size) for f in r.fields):
        return None  # Losing this member would explain the same accesses.
    candidates = []
    for m in re.finditer(r"\b(\w+)\s*\[\s*(\w+)\s*\*\s*\w+\s*\]", r.body):
        define = re.search(rf"(?m)^#define[ \t]+{m[2]}[ \t]+(\d+)[ \t]*$", text)
        if not define or len(re.findall(rf"\b{m[2]}\b", text)) != 2:
            continue
        field = next((f for f in r.fields if f.name == m[1]), None)
        if not field or define.start() >= r.start:
            continue
        rows = int(define[1])
        stride = field.size // rows
        end = field.offset + field.size
        if shift % stride or field.size + shift <= 0 or shift % max(f.alignment for f in r.fields):
            continue
        if fits(end):
            candidates.append((define, rows + shift // stride, end))
    if len(candidates) != 1:
        return None
    define, count, end = candidates[0]
    tail = re.match(r"}\s*\w*\s*;[ \t]*(?:/\*[^*\n]*bytes\s*\*/)?", text[r.end:])
    if not tail:
        return None

    def offset(m):
        at = int(m[1], 16)
        return m[0].replace(m[1], hex(at + shift)) if end <= at <= r.size else m[0]

    stop = r.end + tail.end()
    body = re.sub(r"/\*\s*(0x[\da-fA-F]+)\b", offset, text[r.start:stop])
    updated = text[:r.start] + body + text[stop:]
    updated = updated[:define.start(1)] + str(count) + updated[define.end(1):]
    return updated, define[0].split()[1], count


def expected_offset(original: Record, current: Record, at: int) -> int | None:
    """Match by member and array index, even when an earlier member disappeared."""
    if not original.size or not current.size:
        return None
    index, pos = divmod(at, original.size)
    for field in original.fields:
        if field.offset <= pos < field.offset + field.size:
            relative = pos - field.offset
            for new in current.fields:
                if new.name == field.name and relative < new.size:
                    return index * current.size + new.offset + relative
            return None
    return at if original.body == current.body else None


def audit(names: Names, texts: dict[str, str], editable: dict[str, str], uncomment,
          root=Path(__file__).resolve().parents[1]) -> tuple[list[str], list[str]]:
    """Measure both headers independently. Only generated copies may receive a shorter layout."""
    from region_sync import eur_paths

    plain = {p: uncomment(t) for p, t in texts.items()}
    eur = plain.copy()
    for path in plain:
        if path.startswith(f"src/{names.other.name}/"):
            source = root / eur_paths(path, names.other.name)[0]
            if source.is_file():
                eur[path] = uncomment(source.read_text(encoding="utf-8"))

    def measured(headers):
        items = [r for p, t in headers.items() for r in records(p, t)]
        measure_all(items, "\n".join(headers.values()), headers)
        return items

    items = measured(plain)
    originals = {(r.path, r.name): r for r in measured(eur)}
    origins = {v: k for k, v in names.map.items()}
    objects = defaultdict(set)
    sources = [(text, set()) for text in eur.values()]

    def instances(text, private, regional):
        for match in re.finditer(r"\bextern\s+(?:(?:volatile|const|struct|union)\s+)*(\w+)\s+([^;{}()*]+);", text):
            if match[1] in private:
                continue
            for decl in match[2].split(","):
                obj = re.fullmatch(r"(\w+)((?:\s*\[[^\]]*\])*)", decl.strip())
                if obj:
                    key = (origins.get(names.other.address_of.get(obj[1])) if regional
                           else names.eur.address_of.get(obj[1]))
                    if regional or key in names.map:
                        name = obj[1] if regional else names.other.symbol_at[names.map[key]]
                        objects[match[1]].add((name, key, dimensions(obj[2])))

    instances("\n".join(plain.values()), set(), True)
    for regional, paths in [(False, (root / u for u in names.eur.units if u.endswith((".c", ".cpp")))),
                            (True, (root / "src" / names.other.name).rglob("*.c*"))]:
        for path in paths:
            if not path.is_file():
                continue
            text = uncomment(path.read_text(encoding="utf-8"))
            private = {r.name for r in records("", text)}
            instances(text, private, regional)
            if not regional:
                sources.append((text, private))
    args = pointer_args(names, {r.name for r in items}, sources)
    evidence = offsets(names, {k for r in items for _, k, _ in objects[r.name] if k}, args)
    here, there = spans(names.eur), spans(names.other)
    notes, errors = [], []
    for r in reversed(items):
        label = f"{r.path} {r.name}"
        original = originals.get((r.path, r.name), r)
        if r.unsupported:
            notes.append(f"{label}: unverified ({r.unsupported} layout not checked)")
            continue
        uses = objects[r.name]
        pointers = evidence.get(r.name, {})
        if not uses and not pointers:
            notes.append(f"{label}: unverified (no global found, no pointer evidence)")
            continue
        for obj, key, count in sorted(uses, key=str) or [("pointer", None, 1)]:
            title = f"{label} {obj}"
            old, new = here.get(key), there.get(names.map.get(key))
            seen = {k: set(v) for k, v in evidence.get(key, {}).items()}
            for k, values in pointers.items():
                if not original.size or 0 <= k < original.size:
                    seen.setdefault(k, set()).update(values)
            limit = original.size * count if original.size and count else old
            seen = {k: v for k, v in seen.items() if k >= 0 and (not limit or k < limit)}
            extent = r.size * count if r.size and count else None
            detail = (f"size {hex(extent) if extent else '?'}, next symbol EUR {hex(old) if old else '?'}, "
                      f"regional {hex(new) if new else '?'}")
            own = r.path not in editable and r.path.startswith(f"src/{names.other.name}/")
            diff = {}
            for k, values in seen.items():
                expected = expected_offset(original, r, k)
                if expected is None:
                    if own and (not extent or all(0 <= v < extent for v in values)):
                        notes.append(f"{title}: unverified member at EUR {k:#x}, regional "
                                     f"{'/'.join(map(hex, sorted(values)))}")
                        continue
                    if not own:
                        expected = k  # A generated copy still promises the EUR layout.
                if values != {expected}:
                    diff[k] = values
            change = ", ".join(f"{k:#x} -> {'/'.join(map(hex, sorted(v)))}" for k, v in sorted(diff.items()))
            if diff or (not own and extent and new and extent > new and (not old or extent <= old)):
                if r.path in editable and not uses and (result := resize_array(r, editable[r.path], seen)):
                    editable[r.path], bound, rows = result
                    note = f"inferred {bound} = {rows}"
                    notes.append(f"{title}: {note}, offsets {change}, other members unverified")
                    for other in items:
                        if other is not r and re.search(rf"\b{bound}\b", other.body):
                            notes.append(f"{other.path} {other.name}: {note} in {r.path}, layout unverified")
                    continue
                replacement = None
                if r.size and len(uses) == 1 and count == 1 and old == r.size and new and r.path in editable:
                    replacement = shorter(r, new, seen, editable[r.path][r.start:r.end])
                if not replacement:
                    errors.append(f"{title}: {detail}, offsets {change or 'unconfirmed'}")
                    continue
                text = editable[r.path]
                tail = re.sub(r"^(}\s*\w*\s*;)[ \t]*(?:/\*[^*\n]*bytes\s*\*/)?",
                              rf"\1 /* {new:#x} bytes */", text[r.end:], count=1)
                editable[r.path] = text[:r.start] + replacement + tail
                dropped = ", ".join(f.name for f in r.fields if f.offset not in seen)
                notes.append(f"{title}: shorter regional layout, {detail}, offsets {change}, "
                             f"dropped {dropped}, unverified gaps left opaque")
                continue
            observed = {pos for values in seen.values() for pos in values}
            missing = [f.name for f in r.fields or [] if f.offset not in observed]
            if missing or not original.size or not extent or extent != new or original.size * count != old:
                extra = f", unchecked members {', '.join(missing)}" if missing else ""
                if not uses:
                    detail = "paired pointer offsets " + ", ".join(map(hex, sorted(observed)))
                notes.append(f"{title}: unverified ({detail}{extra})")
    return sorted(notes), sorted(errors)
