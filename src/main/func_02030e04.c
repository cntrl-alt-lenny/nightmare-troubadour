#include "game/memory_clear.h"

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

typedef struct {
    unsigned int unk0;
    unsigned short unk4[4];
} SndArcBankInfo;

typedef struct {
    unsigned int unk0 : 24;
    unsigned int unk3 : 8;
} SndArcWaveArcInfo;

typedef struct {
    unsigned short unk0;
    unsigned short unk2;
} WaveArcEntry;

extern WaveArcEntry *data_021ab71c;
extern char data_021ac2b0[];
extern unsigned short *data_021ab748;
extern unsigned short data_021ac29c;
extern void *NNS_SndArcGetBankInfo(int bankNo);
extern void *NNS_SndArcGetWaveArcInfo(int waveArcNo);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern void NNS_SndArcSetFileAddress(unsigned int id, void *address);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void func_0202fa40(void *block);
extern void func_0203130c(Block *block);

Block *func_02030e04(Request *request, int bankNo, int waveArcNo, int flags) {
    Block *head;
    int count;
    unsigned int fileId;
    Block *work;
    unsigned int id;
    int size;
    int allocSize;
    unsigned int bankFileId;
    SndArcWaveArcInfo *waveArcInfo;

    bankFileId = ((SndArcBankInfo *)NNS_SndArcGetBankInfo(bankNo))->unk0;
    waveArcInfo = NNS_SndArcGetWaveArcInfo(waveArcNo);
    if (!waveArcInfo) {
        return 0;
    }
    fileId = waveArcInfo->unk0;
    count = data_021ab71c[waveArcNo].unk2;
    head = func_0202fa88(fileId);
    if (head) {
        head->unk18++;
    } else {
        size = count * 4 + 0x3c;
        allocSize = size + count * 4 + 4;
        head = NNS_FndAllocFromExpHeapEx(data_021ab74c, allocSize + 0x40, 0x20);
        if (!head) {
            return 0;
        }
        head->unk10 = fileId;
        head->unk8 = 0;
        head->unk18 = 1;
        head->unk14 = 0;
        head->unk1b = 0;
        head->unk1a = 7;
        head->unkc = size;
        *(int *)((char *)head + allocSize + 0x1c) = 0;
        if (flags & 0x8000) {
            if (size != func_02031418(0, fileId, (char *)(head + 1), size, 0, 0)) {
                return 0;
            }
            head->unk19 = 1;
            NNS_SndArcSetFileAddress(fileId, head + 1);
        } else {
            head->unk19 = 2;
        }
        NNS_FndAppendListObject(data_021ac2b0, head);
    }
    id = bankNo | 0x8df0000;
    work = func_0202fa88(id);
    if (work) {
        work->unk18++;
    } else {
        BankWork *bankWork;

        size = count * 4 + 0x34;
        work = NNS_FndAllocFromExpHeapEx(data_021ab74c, size + data_021ab748[bankNo] * 32 + 0x20, 4);
        if (!work) {
            head->unk18--;
            if (!head->unk18) {
                func_0202fa40(head);
            }
            return 0;
        }
        work->unk10 = id;
        work->unk8 = 0;
        work->unk18 = 1;
        work->unk14 = 0;
        head->unk1b = 0;
        work->unk1a = 4;
        work->unkc = size;
        work->unk19 = 1;
        MI_CpuClear32(bankWork = (BankWork *)(work + 1), size - 0x20);
        bankWork->unk10 = count;
        bankWork->unk8 = bankNo;
        bankWork->unkc = waveArcNo;
        bankWork->unka = bankFileId;
        bankWork->unke = fileId;
        bankWork->unk4 = data_021ab748[bankNo] << 5;
        bankWork->unk0 = 0;
        NNS_FndAppendListObject(data_021ac2b0, work);
        request->unk58 = 0;
    }
    if (!request->unk14) {
        request->unk14 = work;
    }
    data_021ac29c = 1;
    func_0203130c(head);
    return head;
}
