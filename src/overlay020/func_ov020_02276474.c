typedef struct {
    short id;
    char pad2[6];
} Unk_0206afd0;

extern Unk_0206afd0 data_0206afd0[];
extern int func_02027238(int cardId);

Unk_0206afd0 *func_ov020_02276474(int cardId) {
    Unk_0206afd0 *entry = data_0206afd0;
    int id = func_02027238(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
