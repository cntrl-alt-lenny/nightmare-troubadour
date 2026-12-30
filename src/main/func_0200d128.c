typedef struct {
    char pad0[0x7c];
    unsigned int unk7c;
} Object;

/* A negative index changes all bits at once. */
int func_0200d128(Object *object, int bit, int enabled) {
    if (bit < 0) {
        object->unk7c = enabled ? (unsigned int)-1 : 0u;
    } else if (enabled) {
        object->unk7c = object->unk7c | (1u << bit);
    } else {
        object->unk7c = object->unk7c & ~(1u << bit);
    }
    return 1;
}
