#ifndef H_area
#define H_area

#include <iostream>
#include <string>
#include <vector>

#include "ull.h"

class Item;
class NPC;
class Shop;
class Player;

//---------------------------------------------------------------------------
/* Area
 * The area class holds and manages the key data of a room in the game.
 * Specifically, an area object holds the description of the room, as well
 * as whether the room is instadeath or a goal. It also contains a list of
 * items in the current room.
 * Public Methods\Attributes:
 *  void setDescription(string)
 *  void setGoal(bool)
 *  void setID(bool)
 *  void setShop(Shop*)
 *  void addNPC(NPC*)
 *  string getDescription()
 *  bool getID()
 *  bool getGoal()
 *  Shop* getShop()
 *  void displayArea()
 *  void search()
 *  void talkToNPC(Player)
 *  void accessShop(Player)
 *  void giveToNPC(Player)
 *  NPC* getNPCByName(string)
 *  uLList<Item*> items
 *  vector<NPC*> npcs
 */
class Area
{
   public:
    Area();
    void setDescription(std::string);
    void setGoal(bool);
    void setID(bool);
    void setShop(std::shared_ptr<Shop> s);
    void addNPC(std::shared_ptr<NPC> npc);
    std::string getDescription();
    bool getID();
    bool getGoal();
    std::shared_ptr<Shop> getShop();
    void displayArea();
    void search();
    void talkToNPC(Player& player);
    void accessShop(Player& player);
    void giveToNPC(Player& player);
    std::shared_ptr<NPC> getNPCByName(const std::string& name) const;

    uLList<std::shared_ptr<Item>> items;

   private:
    std::string description;
    std::shared_ptr<Shop> shop = nullptr;
    std::vector<std::shared_ptr<NPC>> npcs;
    bool instadeath;
    bool goal;
};

#endif  // H_area
