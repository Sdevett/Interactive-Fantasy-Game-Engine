#include "HPSPPlayer.h"

#include "Area.h"
#include "Item.h"
#include "MapV2.h"

//---------------------------------------------------------------------------
/* Main constructor for the HPSPPlayer class. This method sets the players
 * hit points and sanity points to the default value of 100.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
HPSPPlayer::HPSPPlayer() : Player()
{
    hitPoints = 100;
    sanityPoints = 100;
}

//---------------------------------------------------------------------------
/* The isGameOver is a helper method that returns whether stepping into the
 * current room has ended or not, as well as how the game has ended.
 * The following values can be returned:
 *  Player has entered a win room - 1
 *  Player has entered an instadeath room - 2
 *  Player has run out of hit points - 3
 *  Player has run out of sanity points - 4
 *  Otherwise (game is not over) - 0
 * INCOMING DATA: None
 * OUTGOING DATA: int specifying whether the game has been won, lost, or
 * neither.
 */
int HPSPPlayer::isGameOver() const
{
    if (currentLocation->info->getGoal())
    {
        return 1;  // game has ended with a win.
    }
    else if (currentLocation->info->getID())
    {
        return 2;  // game has ended with a loss.
    }
    else if (hitPoints <= 0)
    {
        return 3;  // player has died from hp loss.
    }
    else if (sanityPoints <= 0)
    {
        return 4;  // player has died from sanity loss.
    }
    else
    {
        return 0;  // game has not ended.
    }
}

//---------------------------------------------------------------------------
/* The resetPlayerStats method is a helper method used to reset a players
 * stats to the default amount, assuming the player has any. For
 * HPSPPlayer's, this method resets their hit points and sanity points to
 * 100.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void HPSPPlayer::resetPlayerStats()
{
    hitPoints = 100;
    sanityPoints = 100;
}

//---------------------------------------------------------------------------
/* The reportStats method is a helper method used to print the players
 * current stats to the screen, assuming they have any. For HPSPPlayer's,
 * this method prints the players hit points and sanity points.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void HPSPPlayer::reportStats() const
{
    std::cout << "Current Hit Points - " << hitPoints << std::endl;
    std::cout << "Current Sanity Points - " << sanityPoints << std::endl;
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
void HPSPPlayer::consume(MapV2& map)
{
    std::string itemName;
    std::cout << "Which item do you want to consume? ";
    getline(std::cin, itemName);

    std::shared_ptr<Item> item = map.getItemByName(itemName);

    if (item == nullptr || !hasItemInInventory(item))
    {
        std::cout << "You do not currently have the item: " << itemName << "." << std::endl;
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

    for (const std::shared_ptr<Effect> effect : item->getItemConsumeEffects())
    {
        updateStatsByEffect(effect);
    }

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
void HPSPPlayer::use(MapV2& map)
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
void HPSPPlayer::cheatyPrint(std::ostream& os) const
{
    os << "Player Type: HPSP" << std::endl;
    os << "Player Stats: HP=" << hitPoints << ", SP=" << sanityPoints << std::endl;
    Player::cheatyPrint(os);
}

//---------------------------------------------------------------------------
/* The updateStatsByEffect method is a helper method for interpreting the
 * effect data and updating the stat changes accordingly. In this case,
 * the EffectID determines which stat to effect in the following ways:
 *  0 - hit points decrease
 *  1 - hit points increase
 *  2 - sanity points decrease
 *  3 - sanity points increase
 * INCOMING DATA: Effect* effect being applied to the player.
 * OUTGOING DATA: None
 */
void HPSPPlayer::updateStatsByEffect(const std::shared_ptr<Effect>& effect)
{
    switch (effect->effectID)
    {
        case 0:
            hitPoints -= effect->effectAmt;
            break;
        case 1:
            hitPoints += effect->effectAmt;
            break;
        case 2:
            sanityPoints -= effect->effectAmt;
            break;
        case 3:
            sanityPoints += effect->effectAmt;
            break;
        default:
            std::cout << "I do not understand the given effect." << std::endl;
    }
}
