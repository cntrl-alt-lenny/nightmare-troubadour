extern void *func_ov020_02276504(int cardId);

void *func_ov020_02272b98(int unused, int cardId, int allowFallback) {
    void *view = func_ov020_02276504(cardId);

    if (allowFallback == 0) {
        return view;
    }
    if (view != 0) {
        return view;
    }
    return func_ov020_02276504(0xfa7);
}
