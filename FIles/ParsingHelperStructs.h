#ifndef H_ParsingHelperStructs
#define H_ParsingHelperStructs
#include <memory>
#include <vector>

#include "areaNode.h"

class Shop;
class Shopkeeper;
class ItemQuest;
class Questgiver;
class TalkQuest;

struct ShopItemIndexHolder
{
    std::shared_ptr<Shop> shop;
    std::vector<int> itemIndexes;
};

struct ShopkeeperShopIndexHolder
{
    std::shared_ptr<Shopkeeper> shopkeeper;
    int shopIndex;
};

struct QuestgiverItemIndexHolder
{
    std::shared_ptr<Questgiver> questgiver;
    std::vector<int> itemIndexes;
};

struct TalkQuestNPCIndexHolder
{
    std::shared_ptr<TalkQuest> talkQuest;
    int npcIndex;
};

struct ItemQuestItemIndexHolder
{
    std::shared_ptr<ItemQuest> itemQuest;
    int itemIndex;
};

struct AreaShopIndexHolder
{
    std::shared_ptr<areaNode> area;
    int shopIndex;
};

struct AreaItemIndexesHolder
{
    std::shared_ptr<areaNode> area;
    std::vector<int> itemIndexes;
};

#endif
