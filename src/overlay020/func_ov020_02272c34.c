typedef struct {
    short id;
    char pad2[0x16];
} Unk_0206c0e0;

extern Unk_0206c0e0 *func_ov020_02276474(int cardId);
extern int Card_IsMonster(int id);

Unk_0206c0e0 *func_ov020_02272c34(void *unused, int id, int allowFallback) {
    Unk_0206c0e0 *result = func_ov020_02276474(id);

    if (allowFallback == 0) {
        return result;
    }
    if (result != 0) {
        return result;
    }
    return func_ov020_02276474((Card_IsMonster(id) != 0) ? 0xfe0 : 0x1362);
}
