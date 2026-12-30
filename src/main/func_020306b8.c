#include "game/sound_load.h"
#include <nitro/mi.h>
#include "game/sound_commands.h"

typedef SoundBlock SoundBlock;

extern void *data_021ab74c;

typedef unsigned int u32;
typedef struct FndExpHeap FndExpHeap;

extern int SND_GetWaveDataCount(SndWaveArc *waveArc);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void DC_StoreRange(const void *start, u32 size);
extern u32 func_02033638(FndExpHeap *heap, void *memory, u32 size);
extern SoundBlock *func_020310b4(SoundBlock *block, SndWaveArc *waveArc, int waveArcNo, unsigned int waveNo, int flags);
extern void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address);
extern int func_02030974(int bankNo);

int func_020306b8(SoundLoadRequest *request, int flags) {
    BankWork *work;
    SoundBlock **waves;
    SndBank *bank;
    SndWaveArc *waveArc;
    SoundBlock *block;
    int i;
    SndInstCursor cursor;
    SndInstData inst;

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
    waveArc = (SndWaveArc *)(block + 1);
    if (!(request->unk58 & 0x80)) {
        int waveArcNo;
        SoundBlock *first;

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
            int count = SND_GetWaveDataCount(waveArc);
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
        cursor = Snd_ResetInstrumentCursor(bank);
        while (SND_GetNextInstData(bank, &inst, &cursor)) {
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
                /* The table holds file offsets until a wave is loaded, then its address. */
                SND_SetWaveDataAddress(waveArc, i, (int)(block + 1));
            }
        }
        work->unk12 = i;
        request->unk58 |= 0x40;
        func_02030974(work->unk8);
    }
    return 1;
}
