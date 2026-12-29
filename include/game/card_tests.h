#ifndef GAME_CARD_TESTS_H_
#define GAME_CARD_TESTS_H_

typedef int (*CardTest)(int cardId);
enum { TEST_COUNT = 35 };

extern int Card_HasToonName(int id);
extern int Card_IsEffectMonster(int id);
extern int Card_IsFusion(int id);
extern int Card_IsGravekeeper(int id);
extern int Card_IsNinja(int id);
extern int Card_IsPlacedByEffectOnly(int card);
extern int Card_IsResponseTargetFor12DA(int x);
extern int Card_IsRitualMonster(int id);
extern int func_0202af8c(int card);
extern int Card_IsSpirit(int id);
extern int Card_IsToken(int id);
extern int Card_IsToon(int id);
extern int Card_IsUnion(int id);
extern int Card_IsNegationException12D3Or147E(int card);

#endif
