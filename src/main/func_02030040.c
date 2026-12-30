typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    unsigned short unk2;
    unsigned short unk4;
    unsigned char unk6;
    unsigned char unk7;
} Unk021ab734;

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

typedef struct {
    char pad0[0x18];
    unsigned char unk18;
    char pad19[7];
} Unk0202f9cc;

typedef struct {
    char pad0[4];
    unsigned int unk4;
    char pad8[0x10];
    unsigned int unk18[8];
    Unk0202f9cc *unk38[8];
} Unk0202f798;

extern Unk021ab734 *data_021ab734;
extern int data_021ac2a0;
extern char data_021ab790[];
extern void *NNS_SndArcGetSeqInfo(int seqNo);
extern SndArcBankInfo *NNS_SndArcGetBankInfo(int bankNo);
extern void *NNS_SndArcGetFileAddress(unsigned int id);
extern SndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(int waveArcNo);
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void func_0202f898(Unk0202f798 *request);
extern void func_0202fa40(void *block);
extern Unk0202f9cc *func_0202fa88(unsigned int id);
extern int Sound_LoadBankWaveArchives(Unk0202f798 *request, int bankNo, int flags);

int func_02030040(Unk0202f798 *request, int flags, int release) {
    Unk021ab734 *def;
    int bankNo;
    SndArcBankInfo *bankInfo;
    SndBank *bank;
    unsigned int i;
    int j;
    SndArcWaveArcInfo *waveArcInfo;
    Unk0202f9cc *block;
    unsigned int fileId;

    if (request == 0) {
        return 0;
    }
    def = &data_021ab734[request->unk4 & 0xffff];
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
