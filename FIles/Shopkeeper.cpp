#include "Shopkeeper.h"

#include "Item.h"
#include "Player.h"
#include "Shop.h"

/*--------------------------------------------------------
 * The talk method allows the players to talk to the npc and
 * then boots them into the shopkeeper's shop automatically
 * INPUT: player (Player&)
 * OUTPUT:shopkeeper dialog and shop browse
 */
void Shopkeeper::talk(Player& player)
{
    player.checkQuests(name);
    std::cout << name << ": " << desc << std::endl;
    shop->browse(player);
}

/*--------------------------------------------------------
 * The addShop method sets the shopkeepers shop
 * INPUT: s (Shop*)
 * OUTPUT: none
 */
void Shopkeeper::addShop(std::shared_ptr<Shop> s)
{
    shop = s;
}

std::ostream& operator<<(std::ostream& os, const Shopkeeper& npc)
{
    os << "Shopkeeper:" << std::endl;
    os << "\tName: " << npc.name << std::endl;
    os << "\tDesc: " << npc.desc << std::endl;
    os << "\tStart Area: " << npc.startArea << std::endl;
    return os;
}
