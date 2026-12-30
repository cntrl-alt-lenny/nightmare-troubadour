/* The places of the table take functions with different parameters, so none are given here. */
typedef int CardFunction();

typedef struct {
    unsigned int card;
    CardFunction *function;
} CardFunctionEntry;

extern const CardFunctionEntry gOv020_AiEventReplyCards[130];

extern int func_ov020_0224a474(int player, const CardFunctionEntry *entry, void *previous);
extern int func_ov020_022515c0(int player);

int func_ov020_0224a404(int player) {
    unsigned int i;
    const CardFunctionEntry *entry = gOv020_AiEventReplyCards;

    for (i = 0; i < 130; i++, entry++) {
        if (func_ov020_0224a474(player, entry, 0)) {
            return 1;
        }
    }
    if (func_ov020_022515c0(player)) {
        return 1;
    }
    return 0;
}
