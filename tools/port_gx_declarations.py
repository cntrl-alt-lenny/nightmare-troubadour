"""port_gx_declarations.py: GX sources whose declaration of a function is not the one that everybody else uses.

One file per function hides such a difference from the compiler. Here each function is declared once, in a header, and
its own file and its callers follow that. A function pointer has its true type, so no call needs a cast.
"""
from __future__ import annotations

import re
from collections.abc import Callable

Change = Callable[[str], str]


def swap(*changes: tuple[str, str]) -> Change:
    """Regular expressions that must all be found."""
    def change(t: str) -> str:
        for old, new in changes:
            t, n = re.subn(old, new, t)
            if not n:
                raise ValueError(f"no {old!r}")
        return t
    return change


def background(name: str, kind: str) -> Change:
    """A getter of the BG tiles or maps gives a pointer."""
    def change(t: str) -> str:
        at = re.search(rf"\b(?:int|void \*)\s*{name}\(void\)", t)
        return t[:at.start()] + f"{kind}{name}(void)" + re.sub(r"return (?!0;)(?:\(void \*\)\((.*)\)|(.*?));",
                      lambda m: f"return ({kind.strip()})({m[1] or m[2]});", t[at.end():], flags=re.S)
    return change


BG = {f"src/main/{n}": background(n.split(".")[0], "void *" if "Char" in n else "unsigned short *") for n in (
    "G2_GetBG0CharPtr.legacy.c", "G2_GetBG1CharPtr.legacy.c", "G2_GetBG2CharPtr.legacy.c", "G2_GetBG3CharPtr.legacy.c",
    "G2S_GetBG2CharPtr.legacy.c", "G2_GetBG1ScrPtr.c", "G2_GetBG2ScrPtr.legacy.c", "G2_GetBG3ScrPtr.legacy.c",
    "G2S_GetBG2ScrPtr.legacy.c", "G2S_GetBG3ScrPtr.legacy.c")}

DMA_COPY = swap((r"extern void MIi_CheckDma0SourceAddress.*\n", ""), (r"typedef unsigned int u32;\n", "#include \"game/dma.h\"\n#include <nitro/mi.h>\n\ntypedef unsigned int u32;\n"),
                (r"\(u32 dmaNo, u32 src, u32 dest, u32 size\)", "(int channel, const void *src, void *dst, u32 size)"),
                (r"Address\(dmaNo, src,", "Address(channel, (u32)src,"), (r"dmaNo \* 3", "channel * 3"),
                (r"wait\(dmaNo, src, dest,", "wait(channel, (u32)src, (u32)dst,"))

FILES: dict[str, Change] = BG | {
    "src/main/MI_DmaCopy16.legacy.c": DMA_COPY,
    "src/main/MI_DmaCopy32.legacy.c": DMA_COPY,
    "src/main/G3X_GetClipMtx.legacy.c": swap((r"extern void MI_Copy64B.*\n\n", ""), (r"#include <nitro/types.h>", "#include <nitro/g3.h>\n#include <nitro/types.h>"),
                                             (r"\(int \*out\)", "(void *matrix)"), (r", out\)", ", matrix)")),
    "src/main/G3_LoadMtx43.c": swap((r"extern void GX_SendFifo48B\(void", "#include <nitro/g3.h>\n\nextern void GX_SendFifo48B(const void"), (r"Mtx43\(void \*m\)", "Mtx43(const void *matrix)"),
                                    (r"48B\(m,", "48B(matrix,")),
    "src/main/GXS_LoadOBJ.legacy.c": swap((r"Load\(void \*src", "Load(const void *src"), (r"LoadOBJ\(void \*src, int off", "LoadOBJ(const void *src, u32 off")),
    "src/main/GX_LoadOBJ.legacy.c": swap((r"Load\(void \*src", "Load(const void *src"), (r"LoadOBJ\(void \*src, int off", "LoadOBJ(const void *src, u32 off")),
    "src/main/GX_LoadBG3Scr.legacy.c": swap((r"\(void \*src, int offset", "(const void *src, u32 offset")),
    "src/main/GX_LoadBGPltt.legacy.c": swap((r"\(void \*src, int offset", "(const void *src, unsigned int offset")),
    "src/main/GX_LoadOBJExtPltt.legacy.c": swap((r"\(void \*src, int offset, int size", "(const void *src, unsigned int offset, unsigned int size")),
    "src/main/Vram_LoadBg0Map.legacy.c": swap((r"\(void \*a, int b, u32 c\)", "(const void *src, int offset, u32 size)"), (r"c > 0x1c", "size > 0x1c"),
                                              (r"\(handle, a, p \+ b, c\)", "(handle, src, p + offset, size)"), (r"\(a, p \+ b, c\)", "(src, p + offset, size)")),
    "src/main/NNS_FndAllocFromExpHeapEx.legacy_sp3.c": swap((r"struct FndHeapHead;\n\n", ""), (r"#include \"game/heap_ops.h\"", "#include \"game/heap_ops.h\"\n#include <nnsys/fnd_heap.h>"),
                                                            (r"int requested", "unsigned int requested")),
    "src/main/NNS_FndFreeToExpHeap.legacy_sp3.c": swap((r"\(char \*o, int p\)", "(void *heap, void *block)"), (r"\(o \+ 0x24\)", "((char *)heap + 0x24)"),
                                                       (r"FndMBlock \*block = \(FndMBlock \*\)p - 1", "FndMBlock *head = (FndMBlock *)block - 1"),
                                                       (r"&t, block\)", "&t, head)"), (r"usedList, block\)", "usedList, head)"),
                                                       (r"build a temp record from p - 0x10, add it to the lists at\n \* o \+ 0x24 \(.*\)",
                                                        "takes the block off the list of used ones and gives its region\n * back to the free ones")),
    "src/main/NNS_FndInitList.c": swap((r"\(FndList \*p, unsigned short v\) \{", "(void *list, unsigned short linkOffset) {\n    FndList *p = list;\n"), (r"= v;", "= linkOffset;")),
    "src/main/NNS_G2dApplyOamManagerToHW.legacy_sp3.c": swap((r"ToHW\(OamManager \*manager\) \{", "ToHW(void *object) {\n    OamManager *manager = object;\n")),
    "src/main/NNS_G2dEntryOamManagerAffine.legacy_sp3.c": swap((r"Affine\(OamManager \*s, int \*values\) \{", "Affine(void *manager, const void *matrix) {\n    OamManager *s = manager;\n    const int *values = matrix;")),
    "src/main/NNS_G2dEntryOamManagerOam.legacy_sp3.c": swap((r"Oam\(OamManager \*manager, const Sprite \*entries, int count\) \{",
                                                             "Oam(void *object, const void *sprites, int count) {\n    OamManager *manager = object;\n    const Sprite *entries = sprites;\n")),
    "src/main/NNS_G2dInitImageProxy.c": swap((r"\(int \*p\) \{", "(void *proxy) {\n    int *p = proxy;")),
    "src/main/NNS_G2dLoadImage1DMapping.legacy_sp3.c": swap((r"\(PictureData \*h, int offset, int mode, int \*out\) \{",
                                                             "(const void *image, int offset, int mode, void *proxy) {\n    const PictureData *h = image;\n    int *out = proxy;")),
    "src/main/NNS_G3dGeBufferOP_N.c": swap((r"int command, void \*parameters, int n", "int command, const void *parameters, int n")),
    "src/main/NNSi_SndFaderGet.c": swap((r"\(SndFader \*self\) \{", "(void *fader) {\n    SndFader *self = fader;")),
    "src/main/NNSi_SndFaderSet.legacy_sp3.c": swap((r"extern int.*\n\n", ""), (r"#include \"game/library_objects.h\"\n", "#include \"game/library_objects.h\"\n#include <nnsys/snd.h>\n"),
                                                   (r"\(SndFader \*self, int target, int frames\) \{", "(void *fader, int target, int frames) {\n    SndFader *self = fader;\n")),
    "src/main/NNS_SndStrmSetup.legacy_sp3.c": swap((r"extern int _u32_div_f.*\n\n", ""), (r"_u32_div_f\(totalBytes, (stream->channelCount \* \(blocksPerBuffer << 5\))\)", r"(unsigned int)totalBytes / (\1)"),
                                                   (r"_u32_div_f\(ticksPerSample \* samples, blocksPerBuffer\)", "(unsigned int)(ticksPerSample * samples) / blocksPerBuffer")),
    "src/main/StrmCallback.legacy_sp3.c": swap((r"extern int _u32_div_f.*\n\n", ""), (r"_u32_div_f\((strm->bufferSize), (strm->interval)\)", r"(unsigned int)\1 / \2")),
    "src/main/memset.c": swap((r"int size\)", "unsigned int size)"), (r"#include \"game/runtime_string.h\"\n", "#include \"game/runtime_string.h\"\n#include <runtime/string.h>\n")),
    "src/main/WMi_CheckIdle.legacy.c": swap((r"\nextern int DC_InvalidateRange.*\n", ""), (r"#include <nitro/wm.h>\n", "#include <nitro/os_cache.h>\n#include <nitro/wm.h>\n"),
                                            (r"\(int\)gWmSystemWork->status, 2", "&gWmSystemWork->status->state, sizeof(gWmSystemWork->status->state)")),
    "src/main/FSi_CompareDigest.legacy.c": swap((r"\(void \*src, void \*dst, int size\)", "(const void *src, void *dst, unsigned int size)")),
    "src/main/calcSrtCameraMtx_.legacy_sp3.c": swap((r"Apply43\(MtxFx43 \*src", "Apply43(const MtxFx43 *src")),
    "src/overlay002/Ov002_CopyDuelBytes.c": swap((r"void \*dst, int size\);", "void *dst, unsigned int size);")),
    "src/main/Wh_GetErrorName.c": swap((r"DC_FlushRange\(void \*", "DC_FlushRange(const void *")),
    "src/main/CARDi_ReadFromCache.legacy.c": swap((r"CpuCopyBytes\(void \*dst, u32 src, u32 len\)", "CpuCopyBytes(const void *src, void *dst, u32 size)"),
                                           (r"(CpuCopyBytes\([^;]*, )(g->dest,)", r"\1(void *)\2")),
    "src/main/NNS_G3dGlbInit.legacy_sp3.c": swap((r"struct Mtx33;\n", ""), (r"struct Mtx33 \*mtx", "struct MtxFx33 *mtx"), (r"\(struct Mtx33 \*\)", "")),
    "src/main/OS_SetSwitchThreadCallback.legacy.c": swap((r"int OS_Set", "typedef void (*SwitchThreadCallback)(OSThread *from, OSThread *to);\n\nSwitchThreadCallback OS_Set"),
                                                         (r"int callback", "SwitchThreadCallback callback"), (r"int previous = \(int\)", "SwitchThreadCallback previous = "),
                                                         (r"\(void \(\*\)\(OSThread \*, OSThread \*\)\)", "")),
    "src/main/OS_InitMutex.c": swap((r"\(OSMutex \*p\) \{", "(void *mutex) {\n    OSMutex *p = mutex;\n")),
    "src/main/OS_LockMutex.legacy.c": swap((r"\(OSMutex \*mutex\) \{", "(void *object) {\n    OSMutex *mutex = object;")),
    "src/main/OS_UnlockMutex.legacy.c": swap((r"\(OSMutex \*mutex\) \{", "(void *object) {\n    OSMutex *mutex = object;")),
    "src/main/OS_SetThreadPriority.legacy.c": swap((r"\(OSThread \*thread, u32 priority\) \{", "(void *object, u32 priority) {\n    OSThread *thread = object;")),
    "libs/nitro/include/nitro/os_sync.h": swap((r"void \*thread, int priority", "void *thread, unsigned int priority")),
    "src/main/Main_SetTransferPoll.c": swap((r"\(int value\)", "(SceneStep poll)"), (r"\(SceneStep\)value", "poll")),
    "include/game/scene.h": swap((r"Main_SetTransferPoll\(int value\)", "Main_SetTransferPoll(int (*poll)(void))")),
    "src/main/OSi_CommonCallback.legacy.c": swap((r"\(int a, unsigned int b\)", "(int tag, unsigned int data, int error)"), (r"\(b & 0x7f00\)", "(data & 0x7f00)")),
    "include/game/irq_control.h": swap((r"CommonCallback\(int a, unsigned int b\)", "CommonCallback(int tag, unsigned int data, int error)")),
    "src/main/OS_InitReset.legacy.c": swap((r"\(void \(\*\)\(int, unsigned int, int\)\)", "")),
    "libs/nitro/Text_SkipGlyph.legacy.c": swap((r"/\*.*\*/\n", "#include \"game/text.h\"\n\n/* Does nothing: a text is only measured. */\n"),
                                               (r"\(int \*unused0,.*?\)", "(TextState *text, int code, char *tiles, int x, int y, int size)")),
    "include/game/text.h": swap((r"Text_SkipGlyph\(.*?\)", "Text_SkipGlyph(TextState *text, int code, char *tiles, int x, int y, int size)")),
    "include/game/wireless_library.h": swap((r"WMi_SetCallbackTable\(int index, int callback\)", "WMi_SetCallbackTable(int index, WmCallback callback)")),
    "src/main/WMi_SetCallbackTable.c": swap((r"int callback\)", "WmCallback callback)"), (r"\(WmCallback\)callback", "callback")),
    "include/game/script_player.h": swap((r"\(\*callback\)\(\)", "(*callback)(void *)")),
    "src/main/Script_SetCloseCallback.c": swap((r"\(\*callback\)\(\)", "(*callback)(void *)")),
}

PROTOTYPES = [
    (r"extern int OS_SetSwitchThreadCallback\(int callback\);\n", ""),
    (r"G3_MultMtx(33|43)\(void \*", r"G3_MultMtx\1(const void *"), (r"MIi_CheckDma0SourceAddress\(u32, u32, u32, u32\)", "MIi_CheckDma0SourceAddress(u32 channel, u32 source, u32 size, u32 direction)"),
    (r"GraphicsLoad_CopyMap\(void \*", "GraphicsLoad_CopyMap(const void *"), (r"G2d_CopyMainSpriteAttributes\(void \*", "G2d_CopyMainSpriteAttributes(const void *"),
    (r"string_put_char\(struct TextSink \*, s8\)", "string_put_char(struct TextSink *out, char c)"),
    (r"Main_SetTransferPoll\(int value\)", "Main_SetTransferPoll(int (*poll)(void))"), (r"Text_SkipGlyph\(.*?\)", "Text_SkipGlyph(struct TextState *text, int code, char *tiles, int x, int y, int size)"),
    (r"(WMi_SetCallbackTable\(int index, )int callback", r"\1void (*callback)(union WmEvent *event)"), (r"(Script_SetCloseCallback\(struct Script \*script, void \(\*callback\))\(\)", r"\1(void *)"),
    (r"(Wh_On\w+)\(struct Callback \*\)", r"\1(union WmEvent *event)"), (r"struct Callback;\n", ""),
]


def plain(rel: str, t: str) -> str:
    """What every file gets, and then what its own file needs."""
    t = re.sub(r"(extern void OS_WakeupThread\()OSThreadQueue \*", r"\1void *", t)
    if rel.endswith("game/prototypes.h"):
        t = swap(*PROTOTYPES)(t)
    if rel.endswith("game/dma.h"):
        t = re.sub(r"\(unsigned long channel, unsigned long source,\s*unsigned long size, unsigned long direction\)", "(u32 channel, u32 source, u32 size, u32 direction)", t)
    t = re.sub(r"(void Ov002_CopyDuelBytes\(void \*\w+, )(?:const )?(void \*\w+, )int ", r"\1const \2unsigned int ", t)
    t = re.sub(r"(WMi_SetCallbackTable\([^;]*?, )\(int\)callback\)", r"\1callback)", t)
    t = t.replace("(DrawGlyph)Text_SkipGlyph", "Text_SkipGlyph").replace("(Ov002SlotTest)Ov002_", "Ov002_")
    if rel in ("include/game/wireless_library.h", "include/game/wm_operations.h"):
        t = re.sub(r"(WM_(?:SetLifeTime|SetBeaconIndication|SetWEPKeyEx|StartDCF)\()int callback", r"\1void (*callback)(union WmEvent *event)", t)
    if rel == "src/main/gG3dSbcCommandFuncs.c":
        t = t.replace("Handler_02084dc0", "SbcCommandHandler")
    if rel in ("src/main/WM_SetBeaconIndication.legacy.c", "src/main/WM_SetLifeTime.legacy.c", "src/main/WM_StartDCF.legacy.c", "src/main/WM_SetWEPKeyEx.legacy.c"):
        t = t.replace("(int callback,", "(WmCallback callback,")
    if rel == "src/overlay002/Ov002_ClearSpriteEffectSlot.c":
        t = t.replace("(Ov002SpriteEffect *slot) {", "(void *arg) {\n    Ov002SpriteEffect *slot = arg;\n")
    if rel == "src/overlay007/Ov007_OnAttackEnd.c":
        t = t.replace("(Script **effect) {", "(void *arg) {\n    Script **effect = arg;\n")
    if rel.startswith("include/game/ov0") or rel.endswith("prototypes.h"):
        t = re.sub(r"(Ov002_ClearSpriteEffectSlot|Ov007_OnAttackEnd)\([^)]*\);", r"\1(void *arg);", t)
    if rel == "src/main/Wh_GetErrorName.c":
        t = t.replace("(WmCallback)", "")
        heads = re.findall(r"void (\w+)\(WmEventHeader \*arg\)", t)
        for name in set(heads):  # the event's first words are the header that all events share
            t = re.sub(rf"(void {name}\()WmEventHeader \*arg(\) \{{.*?\n\}})", lambda m: (m[1] + "union WmEvent *event" + m[2]).replace("arg->", "event->head."), t, flags=re.S)
            t = re.sub(rf"(void {name}\()WmEventHeader \*arg\);", r"\1union WmEvent *event);", t)
        t = re.sub(r"void \(\*callback\)\(MeasureCallback \*\)", "WmCallback callback", t)
        t = re.sub(r"(void Wh_OnChannelMeasured\()MeasureCallback \*arg(\)( \{\n)?)", lambda m: m[1] + ("union WmEvent *event" + m[2] + ("    MeasureCallback *arg = &event->measured;\n" if m[3] else "")), t)
    if rel == "include/game/prototypes.h":
        t = re.sub(r"struct MeasureCallback;\n", "", t)
        t = t.replace("Wh_StartMeasuring(void (*callback)(struct MeasureCallback *), int channel)", "Wh_StartMeasuring(void (*callback)(union WmEvent *event), int channel)")
    if rel == "include/game/wm_records.h":
        c = re.search(r"typedef struct MeasureCallback \{.*?\} MeasureCallback;\n\n?", t, re.S)
        t = t.replace(c[0], "").replace("union WmEvent {\n", c[0] + "union WmEvent {\n    MeasureCallback measured;\n")
    return FILES[rel](t) if rel in FILES else t
