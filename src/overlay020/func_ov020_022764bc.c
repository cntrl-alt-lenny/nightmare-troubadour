typedef struct {
    short id;
    char pad2[0x16];
} Unk_0206c0e0;

extern Unk_0206c0e0 data_0206c0e0[];
extern int func_02027238(int cardId);

Unk_0206c0e0 *func_ov020_022764bc(int cardId) {
    Unk_0206c0e0 *entry = data_0206c0e0;
    int id = func_02027238(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
