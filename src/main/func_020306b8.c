#include "game/memory_clear.h"
#include "game/library_objects.h"

typedef struct {
    char pad0[8];
    void *unk8;
    int unkc;
    unsigned int unk10;
    int unk14;
    unsigned char unk18;
    char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    char pad1c[4];
} Block;

typedef Block Unk0202fa88;

typedef struct {
    Block *unk0;
    int unk4;
    unsigned short unk8;
    unsigned short unka;
    unsigned short unkc;
    unsigned short unke;
    short unk10;
    short unk12;
    Block *unk14[];
} BankWork;

typedef struct {
    char pad0[0x10];
    Block *unk10;
    Block *unk14;
    char pad18[0x40];
    unsigned char unk58;
} Request;

extern void *data_021ab74c;
extern Unk0202fa88 *func_0202fa88(unsigned int id);

typedef unsigned int u32;
typedef struct FndExpHeap FndExpHeap;
typedef struct {
    char pad0[0x38];
    u32 waveCount;
    u32 waveOffset[];
} SndWaveArcView;

typedef struct {
    int instNo;
    int subNo;
} SndInstCursorView;

typedef struct {
    unsigned short waveNo;
    unsigned short waveArcSlot;
    unsigned char unk4[6];
} SndInstParamView;

typedef struct {
    unsigned char type;
    unsigned char pad1;
    SndInstParamView param;
} SndInstDataView;

extern int SND_GetWaveDataCount(SndWaveArc *waveArc);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void DC_StoreRange(const void *start, u32 size);
extern u32 func_02033638(FndExpHeap *heap, void *memory, u32 size);
extern void Snd_ResetInstrumentCursor(SndInstCursorView *cursor, SndBank *bank);
extern int SND_GetNextInstData(SndBank *bank, SndInstData *inst, SndInstCursor *cursor);
extern Block *func_020310b4(Block *block, SndWaveArcView *waveArc, int waveArcNo, unsigned int waveNo, int flags);
extern void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address);
extern int func_02030974(int bankNo);

int func_020306b8(Request *request, int flags) {
    BankWork *work;
    Block **waves;
    SndBank *bank;
    SndWaveArcView *waveArc;
    Block *block;
    int i;
    SndInstCursorView cursor;
    SndInstDataView inst;

    if (request->unk10 && request->unk10->unk19 != 1) {
        return 0;
    }
    if (!request->unk14) {
        return 1;
    }
    work = (BankWork *)(request->unk14 + 1);
    waves = work->unk14;
    block = func_0202fa88(work->unke);
    if (!block) {
        return 0;
    }
    if (block->unk19 != 1) {
        return 0;
    }
    waveArc = (SndWaveArcView *)(block + 1);
    if (!(request->unk58 & 0x80)) {
        int waveArcNo;
        Block *first;

        block = func_0202fa88(work->unka);
        if (!block) {
            return 0;
        }
        if (block->unk19 != 1) {
            return 0;
        }
        bank = (SndBank *)(block + 1);
        work->unk12 = 0;
        {
            int count = SND_GetWaveDataCount((SndWaveArc *)waveArc);
            int twice = count * 2;
            int bytes = count * 4;

            if (!waveArc->waveOffset[twice]) {
                Copy32(waveArc->waveOffset, waveArc->waveOffset + waveArc->waveCount, bytes);
                MI_CpuClear32(waveArc->waveOffset, bytes);
                waveArc->waveOffset[twice] = 1;
            }
            DC_StoreRange(waveArc->waveOffset, bytes * 2);
        }
        func_02033638(data_021ab74c, request->unk14, work->unk10 * 4 + 0x34);
        first = work->unk0;
        waveArcNo = work->unkc;
        Snd_ResetInstrumentCursor(&cursor, bank);
        while (SND_GetNextInstData(bank, (SndInstData *)&inst, (SndInstCursor *)&cursor)) {
            if (inst.type == 1 && !inst.param.waveArcSlot) {
                unsigned int waveNo = inst.param.waveNo;
                if (!waves[waveNo]) {
                    block = func_020310b4(first, waveArc, waveArcNo, waveNo, flags);
                    waves[waveNo] = block;
                    work->unk4 -= (block->unkc + 0x3f) & ~0x1f;
                }
            }
        }
        request->unk58 |= 0x80;
        return 0;
    }
    if (!(request->unk58 & 0x40)) {
        for (i = work->unk12; i < work->unk10; i++) {
            block = waves[i];
            if (block) {
                if (block->unk19 != 1) {
                    work->unk12 = i;
                    return 0;
                }
                SND_SetWaveDataAddress((SndWaveArc *)waveArc, i, (int)(block + 1));
            }
        }
        work->unk12 = i;
        request->unk58 |= 0x40;
        func_02030974(work->unk8);
    }
    return 1;
}
