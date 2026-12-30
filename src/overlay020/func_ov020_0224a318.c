typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 8;
    u16 swapPlayer : 1;
    u16 unk2_f : 1;
} Ov020Effect;

typedef struct {
    unsigned int card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

extern const CardFunctionEntry gOv020_AiChainReplyRules[44];
extern const CardFunctionEntry gOv020_AiEventReplyCards[130];

extern int func_ov020_0224a474(int player, const CardFunctionEntry *entry, Ov020Effect *previous);
extern int Card_IsMonster(int id);

int func_ov020_0224a318(int player, Ov020Effect *link) {
    unsigned int i;
    const CardFunctionEntry *entry;

    entry = gOv020_AiChainReplyRules;
    for (i = 0; i < 44; i++, entry++) {
        if (func_ov020_0224a474(player, entry, link)) {
            return 1;
        }
    }
    if (player == (link->player ^ link->swapPlayer) && !Card_IsMonster(link->id) && link->id != 0x13f9) {
        return 0;
    }
    entry = gOv020_AiEventReplyCards;
    for (i = 0; i < 130; i++, entry++) {
        if (func_ov020_0224a474(player, entry, link)) {
            return 1;
        }
    }
    return 0;
}
