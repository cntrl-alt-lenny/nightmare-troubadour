#define REG_VCOUNT (*(volatile unsigned short *)0x04000006)

typedef struct Slot Slot;

typedef struct {
    char pad0[8];
    Slot *unk8;
    int unkc;
    unsigned int unk10;
    int unk14;
    unsigned char unk18;
    char unk19;
    char unk1a;
    unsigned char unk1b;
    char pad1c[4];
} Block;

struct Slot {
    int unk0;
    Block *unk4;
    void *unk8;
    int unkc;
    unsigned int unk10;
    int unk14;
    int unk18;
    unsigned short unk1c;
    short unk1e;
    unsigned short unk20;
    unsigned short unk22;
};

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    Block *unk10;
    int unk14;
    unsigned int unk18[8];
    Block *unk38[8];
    char unk58;
    unsigned char unk59;
    char unk5a;
    char unk5b;
} Request;

extern short data_021ac29c;
extern char data_021ab790[];
extern int data_021ac2a0;
extern char data_021ac2b0[];
extern Slot data_021ac2bc[];
extern unsigned short data_021ab718;
extern Request data_021ac424[];
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void *NNS_FndGetNextListObject(void *list, void *object);
extern Slot *func_020315ec(Block *block);
extern void NNS_SndArcSetFileAddress(unsigned int id, void *address);
extern int func_02031418(int *slot, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern int func_020306b8(Request *request, int flags);
extern Block *func_0202faec(unsigned int id, Block *start);
extern void func_0202f798(Request *request);
extern int func_02031958(void);
extern void func_02032408(int a);

static inline int UnlockIfInterrupted(void) {
    if (data_021ac2a0 != 0) {
        OS_UnlockMutex(data_021ab790);
        return 1;
    }
    return 0;
}

int func_02030278(void) {
    int pending;
    int result;
    int i;
    Block *block;
    Request *request;
    int urgent;
    Block *start;
    int n;
    Slot *slot;

    urgent = 0;
    pending = 0;
    if (data_021ac29c != 0) {
        OS_LockMutex(data_021ab790);
        block = 0;
        for (;;) {
            int state;

            if (UnlockIfInterrupted()) {
                return 1;
            }
            block = NNS_FndGetNextListObject(data_021ac2b0, block);
            if (block == 0) {
                break;
            }
            if (block->unk19 == 1) {
                continue;
            }
            if (block->unk1b == 2) {
                urgent++;
            }
            switch (block->unk19) {
            case 2:
                pending++;
                slot = func_020315ec(block);
                if (slot != 0) {
                    block->unk8 = slot;
                    slot->unk4 = block;
                    slot->unk14 = block->unkc;
                    slot->unk18 = slot->unk14;
                    slot->unkc = block->unk14;
                    slot->unk10 = block->unk10;
                    slot->unk8 = block + 1;
                    slot->unk20 = block->unk1b;
                    slot->unk1e = 1;
                    block->unk19 = 3;
                }
                break;
            case 3:
                if (block->unk8 == 0) {
                    block->unk19 = -1;
                    block->unk8 = 0;
                    break;
                }
                state = block->unk8->unk1e;
                if (state == 0 || state == -1) {
                    if (state != 0) {
                        block->unk19 = -1;
                    } else {
                        block->unk19 = 1;
                        if (!(block->unk10 & 0x8000000)) {
                            NNS_SndArcSetFileAddress(block->unk10, block + 1);
                        }
                    }
                    block->unk8->unk4 = 0;
                    block->unk8 = 0;
                } else {
                    pending++;
                }
                break;
            }
        }
        if (pending == 0) {
            data_021ac29c = 0;
        }
        slot = data_021ac2bc;
        for (i = 0; i < 10; i++, slot++) {
            int size;
            int left;
            int offset;

            if (UnlockIfInterrupted()) {
                return 1;
            }
            if (slot->unk4 == 0) {
                continue;
            }
            pending++;
            if (urgent != 0 && slot->unk20 != 2) {
                continue;
            }
            if (slot->unk1e != 1) {
                if (slot->unk1e != 2) {
                    continue;
                }
                slot->unk18 = slot->unk14;
            }
            size = slot->unk18;
            if (size > 0x200) {
                size = 0x200;
            }
            if (data_021ab718 != 0) {
                continue;
            }
            left = 0xc0 - REG_VCOUNT;
            if (left > 0 && left < 14) {
                continue;
            }
            slot->unk1c = size;
            offset = slot->unk14 - slot->unk18;
            slot->unk18 -= size;
            if (size != func_02031418((int *)slot, slot->unk10, (char *)slot->unk8, size, offset, slot->unkc)) {
                slot->unk1e = -1;
            } else {
                int next = 1;

                if (slot->unk18 == 0) {
                    next = 0;
                }
                slot->unk1e = next;
            }
        }
        OS_UnlockMutex(data_021ab790);
    }

    request = data_021ac424;
    for (n = 0; n < 32; n++, request++) {
        if (request->unk4 != 0 && request->unk59 != 1) {
            pending++;
            OS_LockMutex(data_021ab790);
            if (UnlockIfInterrupted()) {
                continue;
            }
            if (request->unk59 == 3) {
                if (func_020306b8(request, request->unkc) != 0) {
                loaded: /* Leave the block search and finish this request before unlocking the mutex. */
                    request->unk59 = 1;
                    pending--;
                }
            } else {
                Block *found;
                int j;

                start = 0;
                for (j = 0; j < 8; j++) {
                    if (request->unk18[j] == 0xffff) {
                        if (request->unk14 == 0) {
                            goto loaded;
                        }
                        request->unk59 = 3;
                        break;
                    }
                    found = func_0202faec(request->unk18[j], start);
                    if (found != 0) {
                        start = found;
                        if (found->unk19 != 1) {
                            if (found->unk19 == -1) {
                                func_0202f798(request);
                            }
                            break;
                        }
                    }
                }
            }
            OS_UnlockMutex(data_021ab790);
        }
    }

    result = 0;
    if (pending > 0) {
        result = 1;
    }
    if (result == 0 || (unsigned int)func_02031958() >= 2) {
        func_02032408(result);
        result |= 0x80;
    }
    return result;
}
