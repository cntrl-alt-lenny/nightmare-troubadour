typedef struct {
    short id;
    char pad2[0x12];
} Unk_0206bd90;

extern Unk_0206bd90 *func_ov020_02276504(int cardId);

Unk_0206bd90 *func_ov020_02272b98(int unused, int cardId, int allowFallback) {
    Unk_0206bd90 *view = func_ov020_02276504(cardId);

    if (allowFallback == 0) {
        return view;
    }
    if (view != 0) {
        return view;
    }
    return func_ov020_02276504(0xfa7);
}
