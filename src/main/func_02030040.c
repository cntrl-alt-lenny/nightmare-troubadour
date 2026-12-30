#include "game/sound_load.h"
#include <nnsys/snd_arc_info.h>
typedef struct {
    unsigned int unk0;
    unsigned short unk4[4];
} SndArcBankInfo;

typedef struct {
    unsigned int unk0 : 24;
    unsigned int unk3 : 8;
} SndArcWaveArcInfo;

typedef struct {
    void *unk0;
    void *unk4;
} SndWaveArcLink;

typedef struct {
    char pad0[0x18];
    SndWaveArcLink unk18[4];
} SndBank;

extern int data_021ac2a0;
extern char data_021ab790[];
extern void *NNS_SndArcGetSeqInfo(int seqNo);
extern void *NNS_SndArcGetFileAddress(unsigned int id);
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void func_0202f898(SoundLoadRequest *request);
extern void func_0202fa40(SoundBlock *block);
extern int Sound_LoadBankWaveArchives(SoundLoadRequest *request, int bankNo, int flags);

int func_02030040(SoundLoadRequest *request, int flags, int release) {
    Unk021ab734 *def;
    int bankNo;
    SndArcBankInfo *bankInfo;
    SndBank *bank;
    unsigned int i;
    int j;
    SndArcWaveArcInfo *waveArcInfo;
    SoundBlock *block;
    unsigned int fileId;

    if (request == 0) {
        return 0;
    }
    def = &data_021ab734[request->id & 0xffff];
    if (NNS_SndArcGetSeqInfo(def->unk2) == 0) {
        return 0;
    }
    bankNo = def->unk4;
    bankInfo = NNS_SndArcGetBankInfo(bankNo);
    if (bankInfo == 0) {
        return 0;
    }
    bank = NNS_SndArcGetFileAddress(bankInfo->unk0);
    if (release != 0) {
        data_021ac2a0 = 1;
        OS_LockMutex(data_021ab790);
        func_0202f898(request);
        OS_UnlockMutex(data_021ab790);
        data_021ac2a0 = 0;
        for (i = 0; i < 4; i++) {
            if (bankInfo->unk4[i] == 0xffff) {
                continue;
            }
            waveArcInfo = NNS_SndArcGetWaveArcInfo(bankInfo->unk4[i]);
            if (waveArcInfo == 0) {
                return 0;
            }
            for (j = 0;; j++) {
                fileId = request->unk18[j];
                if (fileId == 0xffff) {
                    break;
                }
                if (fileId == waveArcInfo->unk0) {
                    block = request->unk38[j];
                    if (block != 0) {
                        block->unk18--;
                        if (block->unk18 == 0) {
                            func_0202fa40(block);
                            request->unk38[j] = 0;
                            if (bank != 0) {
                                bank->unk18[i].unk0 = 0;
                                bank->unk18[i].unk4 = 0;
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (Sound_LoadBankWaveArchives(request, bankNo, flags) == 0) {
            return 0;
        }
        for (j = 0;; j++) {
            if (request->unk18[j] == 0xffff) {
                break;
            }
            if (request->unk38[j] == 0) {
                request->unk38[j] = func_0202fa88(request->unk18[j]);
            }
        }
    }
    return 1;
}
