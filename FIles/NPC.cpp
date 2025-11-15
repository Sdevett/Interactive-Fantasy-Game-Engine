#include "NPC.h"

#include <iostream>

#include "Item.h"
#include "Player.h"

//------------------------------------------------------------
/* The give method allows the player to give an item to an NPC.
 * INCOMING DATA: Player object for access reasons.
 * OUTGOING DATA: None
 */
void NPC::give(Player& player)
{
    std::string giveItem;
    std::cout << "What item to give? ";
    getline(std::cin, giveItem);

    std::shared_ptr<Item> item = player.getItemByName(giveItem);

    if (item == nullptr)
    {
        Value currency = player.getCurrencyByName(giveItem);
        if (currency.currency == "")
        {
            std::cout << "You do not currently have the item " << giveItem << "." << std::endl;
            return;
        }

        Value spend = {currency.currency, 0};
        std::cout << "How much do you want to give? ";
        std::string amount;
        std::getline(std::cin, amount);
        spend.amount = std::stoi(amount);

        if (!player.hasEnoughValue(spend))
        {
            std::cout << "You can only give at most " << currency.amount << "." << std::endl;
            return;
        }

        player.loseValue(spend);
        std::cout << "You have given " << spend.amount << " " << spend.currency << " to " << name << "." << std::endl;
        return;
    }
    else if (item->isQuestItem())
    {
        std::cout << "Something tells you you should not just give away that item." << std::endl;
    }
    else
    {
        std::cout << "You have given away" << giveItem << " to " << name << std::endl;
        player.items.deleteNode(item);
    }
}

//---------------------------------------------------------------------------
/* The talk method allows the player to talk to an NPC.
 * INCOMING DATA: Player object for access reasons.
 * OUTGOING DATA: None
 */
void NPC::talk(Player& player)
{
    player.checkQuests(name);
    std::cout << name << ": " << desc << std::endl;
}

//---------------------------------------------------------------------------
/* Getter method for NPC name.
 * INCOMING DATA: None
 * OUTGOING DATA: string name of NPC.
 */
std::string NPC::getName()
{
    return name;
}

//---------------------------------------------------------------------------
/* Getter method for NPC dialogue.
 * INCOMING DATA: None
 * OUTGOING DATA: string dialogue for NPC.
 */
std::string NPC::getDesc()
{
    return desc;
}

//---------------------------------------------------------------------------
/* Getter method for NPC starting area.
 * INCOMING DATA: None
 * OUTGOING DATA: int NPC starting area.
 */
int NPC::getStart()
{
    return startArea;
}

//---------------------------------------------------------------------------
/* Setter method for NPC name.
 * INCOMING DATA: String NPC name.
 * OUTGOING DATA: None
 */
void NPC::setName(std::string n)
{
    name = n;
}

//---------------------------------------------------------------------------
/* Setter method for NPC dialogue.
 * INCOMING DATA: String NPC dialogue.
 * OUTGOING DATA: None
 */
void NPC::setDesc(std::string d)
{
    desc = d;
}

//---------------------------------------------------------------------------
/* Setter method for NPC start area.
 * INCOMING DATA: int start area.
 * OUTGOING DATA: None
 */
void NPC::setStart(int s)
{
    startArea = s;
}

std::ostream& operator<<(std::ostream& os, const NPC& npc)
{
    os << "Generic NPC:" << std::endl;
    os << "\tName: " << npc.name << std::endl;
    os << "\tDesc: " << npc.desc << std::endl;
    os << "\tStart Area: " << npc.startArea << std::endl;
    return os;
}
