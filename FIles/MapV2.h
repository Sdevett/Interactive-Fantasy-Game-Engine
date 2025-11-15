#ifndef H_MapV2
#define H_MapV2

#include <memory>
#include <string>
#include <vector>

#include "Map.h"
#include "ParsingHelperStructs.h"
#include "structs.h"

class XMLTree;
class Item;
class UseItem;
class ConsumeItem;
class NPC;
class Shopkeeper;
class Questgiver;
class Quest;
class Player;
class Questgiver;

//---------------------------------------------------------------------------
/* MapV2
 * The MapV2 class extends the functionality of the Map class by adding
 * functionality for items.
 * In addition to the methods of the Map class, this class also offers
 * additional helper methods to make it easier to manage items.
 * Public Methods:
 *  MapV2()
 *  void buildMap(string)
 *  void makePlayer(XMLTree*)
 *  void makeItem(XMLTree*)
 *  void makeNPC(XMLTree*)
 *  void makeShop(XMLTree*)
 *  Item* makeBasicItem(XMLTree*)
 *  UseItem* makeUseItem(XMLTree*)
 *  ConsumeItem* makeConsumeItem(XMLTree*)
 *  NPC* makeGenericNPC(XMLTree*)
 *  Shopkeeper* makeShopkeeper(XMLTree*)
 *  Questgiver* makeQuestgiver(XMLTree*)
 *  Quest* makeQuest(XMLTree*, string)
 *  void linkNPCs()
 *  void linkShops()
 *  void linkQuestData()
 *  void insertItems()
 *  void resetItems()
 *  void resetQuests()
 *  Item* getItemByName(string) const
 *  void updateByRule(Rule*)
 *  Player* getPlayer()
 */
class MapV2 : public Map
{
   public:
    MapV2();
    void buildMap(std::string);
    void makePlayer(std::shared_ptr<XMLTree>);
    void makeItem(std::shared_ptr<XMLTree>);
    void makeNPC(std::shared_ptr<XMLTree>);
    void makeShop(std::shared_ptr<XMLTree>);
    std::shared_ptr<Item> makeBasicItem(std::shared_ptr<XMLTree>);
    std::shared_ptr<UseItem> makeUseItem(std::shared_ptr<XMLTree>);
    std::shared_ptr<ConsumeItem> makeConsumeItem(std::shared_ptr<XMLTree>);
    std::shared_ptr<NPC> makeGenericNPC(std::shared_ptr<XMLTree>);
    std::shared_ptr<Shopkeeper> makeShopkeeper(std::shared_ptr<XMLTree>);
    std::shared_ptr<Questgiver> makeQuestgiver(std::shared_ptr<XMLTree>);
    std::shared_ptr<Quest> makeQuest(std::shared_ptr<XMLTree>, std::string);

    void linkNPCs();
    void linkShops();
    void linkQuestData();

    void insertItems();
    void resetItems();
    void resetQuests();
    std::shared_ptr<Item> getItemByName(std::string) const;
    void updateByRule(const std::shared_ptr<Rule>&);
    std::shared_ptr<Player> getPlayer();

    friend std::ostream& operator<<(std::ostream& osObject, const MapV2& map);

   private:
    std::vector<std::shared_ptr<Item>> items;
    std::shared_ptr<Player> player;
    std::vector<std::shared_ptr<NPC>> NPCs;
    std::vector<std::shared_ptr<Shop>> shops;
    std::vector<std::shared_ptr<Questgiver>> questNPCs;

    std::vector<ShopItemIndexHolder> shopItemHolder;
    std::vector<ShopkeeperShopIndexHolder> shopkeeperShopHolder;
    std::vector<QuestgiverItemIndexHolder> questgiverItemHolder;
    std::vector<ItemQuestItemIndexHolder> itemQuestItemHolder;
    std::vector<TalkQuestNPCIndexHolder> talkQuestNPCHolder;
};

#endif
