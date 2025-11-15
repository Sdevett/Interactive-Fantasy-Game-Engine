#ifndef H_Player
#define H_Player

#include <iostream>
#include <memory>
#include <vector>

#include "areaNode.h"
#include "structs.h"
#include "ull.h"

class Item;
class Quest;
class MapV2;
class Map;

//---------------------------------------------------------------------------
/* Player
 * Class for keeping track of player data during the game.
 * Internally, the class keeps track of both the current room and the
 * previous room the player was in. Additionally, there are several helper
 * functions for getting information about the current room. A list
 * of items currently in the players inventory is also included.
 * Public Methods:
 *  Player()
 *  void setCurrent(areaNode*)
 *  bool playerMoved()
 *  areaNode* getCurrent()
 *  int isGameOver()
 *  void inventory()
 *  void take()
 *  void leave()
 *  void examine()
 *  void giveItemToNPC()
 *  void talkToNPC()
 *  void checkQuests(string)
 *  bool hasItemInInventory(Item*)
 *  bool canUseItemInCurrentArea(Item*, Map&)
 *  bool hasEnoughValue(Value&)
 *  void gainValue(Value&)
 *  void loseValue(Value&)
 *  Value getCurrencyByName(string)
 *  void printShopInventory()
 *  void printQuests()
 *  int isGameOver()
 *  void resetPlayerStats()
 *  void reportStats()
 *  void consume(MapV2&)
 *  void use(MapV2&)
 *  uLList<Item*> items
 */
class Player
{
   public:
    uLList<std::shared_ptr<Item>> items;
    uLList<std::shared_ptr<Quest>> quests;

    Player();
    void setCurrent(std::shared_ptr<areaNode>);
    bool playerMoved() const;
    std::shared_ptr<areaNode> getCurrent() const;
    void inventory() const;
    void take();
    void leave();
    void examine() const;
    void giveItemToNPC();
    void talkToNPC();
    void clearCurrencies();
    void checkQuests(const std::string&);
    bool hasItemInInventory(const std::shared_ptr<Item>&) const;
    bool canUseItemInCurrentArea(const std::shared_ptr<Item>&, const MapV2&) const;
    std::shared_ptr<Item> getItemByName(const std::string&) const;
    bool hasEnoughValue(const Value&) const;
    void gainValue(const Value&);
    void loseValue(const Value&);
    Value getCurrencyByName(const std::string&) const;
    void printShopInventory() const;
    void printQuests() const;

    virtual int isGameOver() const = 0;
    virtual void resetPlayerStats() = 0;
    virtual void reportStats() const = 0;
    virtual void consume(MapV2&) = 0;
    virtual void use(MapV2&) = 0;

    friend std::ostream& operator<<(std::ostream&, const Player&);

   protected:
    std::shared_ptr<areaNode> currentLocation;
    std::shared_ptr<areaNode> lastLocation;
    std::vector<Value> values;
    virtual void cheatyPrint(std::ostream&) const;
};

#endif
