typedef struct {
    unsigned int unk0;
    unsigned short unk4[4];
} SndArcBankInfo;

typedef struct {
    unsigned int unk0 : 24;
    unsigned int unk3 : 8;
} SndArcWaveArcInfo;

typedef struct SndBank SndBank;
typedef struct SndWaveArc SndWaveArc;

extern SndArcBankInfo *NNS_SndArcGetBankInfo(int bankNo);
extern SndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(int waveArcNo);
extern void *NNS_SndArcGetFileAddress(unsigned int id);
extern void SND_AssignWaveArc(SndBank *bank, int slot, SndWaveArc *waveArc);

int func_02030974(int bankNo) {
    SndArcBankInfo *info;
    SndBank *bank;
    unsigned int i;
    SndArcWaveArcInfo *waveArcInfo;
    SndWaveArc *waveArc;

    info = NNS_SndArcGetBankInfo(bankNo);
    if (info == 0) {
        return 0;
    }
    bank = NNS_SndArcGetFileAddress(info->unk0);
    if (bank == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (info->unk4[i] == 0xffff) {
            continue;
        }
        waveArcInfo = NNS_SndArcGetWaveArcInfo(info->unk4[i]);
        if (waveArcInfo == 0) {
            continue;
        }
        waveArc = NNS_SndArcGetFileAddress(waveArcInfo->unk0);
        if (waveArc == 0) {
            continue;
        }
        SND_AssignWaveArc(bank, i, waveArc);
    }
    return 1;
}
