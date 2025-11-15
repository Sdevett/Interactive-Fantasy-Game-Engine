#include "Area.h"

#include "NPC.h"
#include "Player.h"
#include "Shop.h"

Area::Area()
{
    shop = nullptr;
}

//---------------------------------------------------------------------------
/* The setDescription method is the setter for the internal description
 * attribute.
 * INCOMING DATA: string description of area
 * OUTGOING DATA: None
 */
void Area::setDescription(std::string desc)
{
    description = desc;
}

//---------------------------------------------------------------------------
/* The setGoal method is the setter for the internal goal attribute.
 * INCOMING DATA: bool specifying if the room is a goal room.
 * OUTGOING DATA: None
 */
void Area::setGoal(bool g)
{
    goal = g;
}

//---------------------------------------------------------------------------
/* The setID method is the setter for the internal instadeath attribute.
 * INCOMING DATA: bool specifying if the room is an instadeath room.
 * OUTGOING DATA: None
 */
void Area::setID(bool id)
{
    instadeath = id;
}

//---------------------------------------------------------------------------
/* The setShop method is the setter for the internal shop attribute.
 * INCOMING DATA: Shop pointer present in the area.
 * OUTGOING DATA: None
 */
void Area::setShop(std::shared_ptr<Shop> s)
{
    shop = s;
}

//---------------------------------------------------------------------------
/* The setShop method is adds a npc element to the npc LL data member
 * INCOMING DATA: NPC pointer being added to the area.
 * OUTGOING DATA: None
 */
void Area::addNPC(std::shared_ptr<NPC> npc)
{
    npcs.push_back(npc);
}

//---------------------------------------------------------------------------
/* The getDescription method is the getter for the internal description
 * attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string description of the room
 */
std::string Area::getDescription()
{
    return description;
}

//---------------------------------------------------------------------------
/* The getID method is the getter for the internal instadeath attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: bool specifying if the room is an instadeath room.
 */
bool Area::getID()
{
    return instadeath;
}

//---------------------------------------------------------------------------
/* The getGoal method is the getter for the internal goal attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: bool specifying if the room is a goal room.
 */
bool Area::getGoal()
{
    return goal;
}

//---------------------------------------------------------------------------
/* The getGoal method is the getter for the internal shop attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: Shop* current shop in the area. If there is none, nullptr
 * is returned instead.
 */
std::shared_ptr<Shop> Area::getShop()
{
    return shop;
}

//---------------------------------------------------------------------------
/* The talkToNPC method is a helper method for allowing players to talk to
 * NPCs. When called, it asks the player for which npc to talk to before passing
 * the player over to that npc.
 * INCOMING DATA: Player object.
 * OUTGOING DATA: None
 */
void Area::talkToNPC(Player& player)
{
    std::string npcName;
    std::cout << "Who do you talk to? ";
    std::getline(std::cin, npcName);
    auto npc = getNPCByName(npcName);

    if (npc == nullptr)
    {
        std::cout << "There is no NPC by the name " << npcName << " here." << std::endl;
    }
    else
    {
        npc->talk(player);
    }
}

//---------------------------------------------------------------------------
/* The talkToNPC method is a helper method for allowing players to access
 * the area shop, provided there is one. If there is not, then that fact is
 * printed to the screen.
 * INCOMING DATA: Player object.
 * OUTGOING DATA: None
 */
void Area::accessShop(Player& player)
{
    if (shop == nullptr)
    {
        std::cout << "There is no shop in this area." << std::endl;
    }
    else
    {
        getShop()->browse(player);
    }
}

//---------------------------------------------------------------------------
/* The giveToNPC method is a helper method for allowing players to give items
 * to NPCs. When called, it asks the player for which npc they are giving to
 * before passing them over that NPCs give method.
 * INCOMING DATA: Player object.
 * OUTGOING DATA: None
 */
void Area::giveToNPC(Player& player)
{
    std::string npcName;
    std::cout << "Who do you wish to give an item to? ";
    std::getline(std::cin, npcName);
    auto npc = getNPCByName(npcName);

    if (npc == nullptr)
    {
        std::cout << "There is no NPC by the name " << npcName << " here." << std::endl;
    }
    else
    {
        npc->give(player);
    }
}

//---------------------------------------------------------------------------
/* The getGoal method is the getter for an npc pointer by their name
 * INCOMING DATA: None
 * OUTGOING DATA: npc*
 */
std::shared_ptr<NPC> Area::getNPCByName(const std::string& name) const
{
    for (auto npc : npcs)
    {
        if (npc->getName() == name)
        {
            return npc;
        }
    }
    return nullptr;
}

//---------------------------------------------------------------------------
/* The displayArea method prints the room description to the console.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Area::displayArea()
{
    std::cout << description << std::endl;
}

//---------------------------------------------------------------------------
/* The search method is a helper method that prints out the names of all
 * items in the current area to the console. If there are no items in the
 * area, that is printed instead.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Area::search()
{
    if (items.isEmptyList())  // No items in area
    {
        std::cout << "No items are in this area." << std::endl;
    }
    else
    {
        std::cout << "The following items are in this area:" << std::endl;
        items.printNames();
    }

    if (npcs.size() == 0)
    {
        std::cout << "No NPCs are in this area." << std::endl;
    }
    else
    {
        std::cout << "The following NPCs are in this area:" << std::endl;
        for (auto npc : npcs)
        {
            std::cout << "\t" << npc->getName() << std::endl;
        }
    }

    if (getShop() != nullptr)
    {
        std::cout << "There is a shop here." << std::endl;
    }
}
