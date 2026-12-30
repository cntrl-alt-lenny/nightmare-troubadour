typedef struct {
    short id;
    char pad2[0x12];
} Unk_0206bd90;

extern Unk_0206bd90 data_0206bd90[];
extern int func_02027238(int cardId);

Unk_0206bd90 *func_ov020_02276504(int cardId) {
    Unk_0206bd90 *entry = data_0206bd90;
    int id = func_02027238(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
