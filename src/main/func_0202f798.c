typedef struct {
    char pad0[0x10];
    unsigned int unk10;
    char pad14[4];
    unsigned char unk18;
    char pad19[7];
} Unk0202f9cc;

typedef struct {
    char pad0[4];
    int unk4;
    char pad8[8];
    Unk0202f9cc *unk10;
    char pad14[4];
    unsigned int unk18[8];
    Unk0202f9cc *unk38[8];
    char pad58;
    unsigned char unk59;
    char unk5a;
} Unk0202f798;

extern int data_021ac2a0;
extern char data_021ab790[];
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void func_0202f9cc(Unk0202f9cc *block);
extern void func_0202f898(Unk0202f798 *request);
extern Unk0202f9cc *func_0202fa88(unsigned int id);

void func_0202f798(Unk0202f798 *request) {
    Unk0202f9cc *block;
    unsigned int *id;
    Unk0202f9cc **slot;

    if (request == 0) {
        return;
    }
    data_021ac2a0 = 1;
    OS_LockMutex(data_021ab790);
    request->unk5a--;
    if (request->unk5a <= 0) {
        request->unk4 = 0;
        request->unk59 = 0;
    }
    if (request->unk10 != 0) {
        request->unk10->unk18--;
        if (request->unk10->unk18 == 0) {
            func_0202f9cc(request->unk10);
            request->unk10 = 0;
        }
    }
    func_0202f898(request);
    slot = request->unk38;
    id = request->unk18;
    for (;;) {
        unsigned int fileId = *id;

        if (fileId == 0xffff) {
            break;
        }
        block = *slot++;
        id++;
        if (block == 0) {
            block = func_0202fa88(fileId);
            /* Odd: a block that is found is skipped, a missing one is used. */
            if (block != 0) {
                continue;
            }
        }
        block->unk18--;
        if (block->unk18 == 0) {
            func_0202f9cc(block);
        }
    }
    OS_UnlockMutex(data_021ab790);
    data_021ac2a0 = 0;
}
