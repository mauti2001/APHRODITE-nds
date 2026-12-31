#ifndef APHRODITE_WORLD_H
#define APHRODITE_WORLD_H
#include <stdint.h>
#define APH_REGION_COUNT 9
#define APH_STARTER_COUNT 3
#define APH_CREATURE_COUNT 30
#define APH_QUEST_COUNT 60
typedef enum { TYPE_NORMAL, TYPE_FIRE, TYPE_WATER, TYPE_GRASS, TYPE_ELECTRIC, TYPE_EARTH, TYPE_AIR, TYPE_ICE, TYPE_DRAGON, TYPE_LIGHT, TYPE_SHADOW, TYPE_POISON, TYPE_STONE, TYPE_SPIRIT, TYPE_METAL, TYPE_PSYCHIC } AphType;
typedef struct { const char *name; const char *biome; const char *capital; uint8_t fragment; } AphRegion;
typedef struct { const char *name; const char *animal; AphType type1, type2; uint8_t evolves_to; uint8_t mega_form; uint8_t region; } AphCreature;
typedef struct { const char *title; const char *description; uint8_t region; uint8_t reward; } AphQuest;
extern const AphRegion aph_regions[APH_REGION_COUNT];
extern const uint8_t aph_starters[APH_STARTER_COUNT];
extern const AphCreature aph_creatures[APH_CREATURE_COUNT];
extern const AphQuest aph_quests[APH_QUEST_COUNT];
#endif
