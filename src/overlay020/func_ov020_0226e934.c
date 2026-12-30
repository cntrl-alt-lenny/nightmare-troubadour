typedef struct {
    int enabled;
    int visible;
} Ov020DuelStatus;

extern void func_ov020_0226e7d4(Ov020DuelStatus *status, int visible);

void func_ov020_0226e934(Ov020DuelStatus *status, int enabled) {
    status->enabled = enabled;
    if (!enabled) {
        return;
    }
    func_ov020_0226e7d4(status, status->visible);
}
