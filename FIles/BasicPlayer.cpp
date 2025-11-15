#include "BasicPlayer.h"

#include "Area.h"
#include "Item.h"
#include "MapV2.h"

//---------------------------------------------------------------------------
/* The isGameOver is a helper method that returns whether stepping into the
 * current room has ended or not, as well as how the game has ended.
 * If the game has ended with a win, a 1 will be returned. If the player has
 * entered an instadeath room, a 2 will be returned. If the game is not over,
 * a 0 will be returned.
 * INCOMING DATA: None
 * OUTGOING DATA: int specifying whether the game has been won, lost, or
 * neither.
 */
int BasicPlayer::isGameOver() const
{
    if (currentLocation->info->getGoal())
    {
        return 1;  // game has ended with a win.
    }
    else if (currentLocation->info->getID())
    {
        return 2;  // game has ended with a loss.
    }
    else
    {
        return 0;  // game has not ended.
    }
}

//---------------------------------------------------------------------------
/* The resetPlayerStats method is a helper method used to reset a players
 * stats to the default amount, assuming the player has any. For
 * BasicPlayer's, this method does nothing.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void BasicPlayer::resetPlayerStats() {}

//---------------------------------------------------------------------------
/* The reportStats method is a helper method used to print the players
 * current stats to the screen, assuming they have any. For BasicPlayer's,
 * this method simply prints "There are no stats to report.".
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void BasicPlayer::reportStats() const
{
    std::cout << "There are no stats to report." << std::endl;
}

//---------------------------------------------------------------------------
/* The consume method is used to handle when a player wants to consume an
 * item from their inventory. When called, this method gets the name of the
 * item to be consumed, and, assuming the item is in their inventory and
 * can be used in the current area, displayes the consume message, updates
 * the player stats, and removes the item from their inventory.
 * INCOMING DATA: MapV2 current map player is on.
 * OUTGOING DATA: None
 */
void BasicPlayer::consume(MapV2& map)
{
    std::string itemName;
    std::cout << "Which item do you want to consume? ";
    getline(std::cin, itemName);

    std::shared_ptr<Item> item = map.getItemByName(itemName);

    if (item == nullptr || !hasItemInInventory(item))
    {
        std::cout << "You do not currently have the item: " << item->getName() << "." << std::endl;
        return;
    }
    if (item->getType() != "consume")
    {
        std::cout << "You cannot consume that item: " << item->getName() << "." << std::endl;
        return;
    }
    if (!canUseItemInCurrentArea(item, map))
    {
        std::cout << "It does not seem to do anything." << std::endl;
        return;
    }

    std::cout << item->getActiveMessage() << std::endl;
    items.deleteNode(item);
}

//---------------------------------------------------------------------------
/* The use method is used to handle when the player wants to use an item
 * from their inventory. When called, this method gets the name of the item
 * being used from the user, and, assuming the item is both in their
 * inventory and can be used in the current area, displays the use message,
 * updates the map based on the items Rules, and removes the item from
 * the player's inventory.
 * INCOMING DATA: MapV2 current map the player is on.
 * OUTGOING DATA: None
 */
void BasicPlayer::use(MapV2& map)
{
    std::string itemName;
    std::cout << "Which item do you want to use? ";
    getline(std::cin, itemName);

    std::shared_ptr<Item> item = map.getItemByName(itemName);

    if (item == nullptr || !hasItemInInventory(item))
    {
        std::cout << "You do not currently have the item: " << itemName << "." << std::endl;
        return;
    }
    if (item->getType() != "use")
    {
        std::cout << "You cannot use that item: " << item->getName() << "." << std::endl;
        return;
    }
    if (!canUseItemInCurrentArea(item, map))
    {
        std::cout << "It does not seem to do anything." << std::endl;
        return;
    }

    std::cout << item->getActiveMessage() << std::endl;

    for (const std::shared_ptr<Rule>& rule : item->getItemUseRules())
    {
        map.updateByRule(rule);
    }
    items.deleteNode(item);
}

//---------------------------------------------------------------------------
/* The cheatyPrint method is a helper method used to display player info
 * when the user performs a cheaty print. This method prints the player type,
 * their stats, and the complete list of items they have in their inventory.
 * INCOMING DATA: ostream being written too.
 * OUTGOING DATA: None
 */
void BasicPlayer::cheatyPrint(std::ostream& os) const
{
    os << "Player Type: Basic" << std::endl;
    os << "Player Stats: There are no stats to report." << std::endl;
    Player::cheatyPrint(os);
}
