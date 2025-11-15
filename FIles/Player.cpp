#include "Player.h"

#include "Area.h"
#include "Item.h"
#include "Map.h"
#include "MapV2.h"
#include "NPC.h"
#include "Quest.h"

//---------------------------------------------------------------------------
/* Main constructor for the Player class. Initializes internal pointers to
 * NULL.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
Player::Player()
{
    lastLocation = NULL;
    currentLocation = NULL;
}

//---------------------------------------------------------------------------
/* The setCurrent method changes the players current room. When called, the
 * current room is saved as the last location before the current room is
 * updated to the new location. Note: if user tries to move to the
 * current room (as in the case that they try to move somewhere they cannot),
 * then BOTH currentLocation and lastLocation will be the same.
 * INCOMING DATA: areaNode* for the new location being moved too.
 * OUTGOING DATA: None
 */
void Player::setCurrent(std::shared_ptr<areaNode> loc)
{
    lastLocation = currentLocation;
    currentLocation = loc;
}

//---------------------------------------------------------------------------
/* The playerMoved method is used to detect whether the last move attempt
 * was successful or not. If it is successful, the player will be in a
 * different room than they were in previously. If not, then they will be in
 * the same room they were in previously.
 * INCOMING DATA: None
 * OUTGOING DATA: bool specifying if the player just moved rooms.
 */
bool Player::playerMoved() const
{
    return !(lastLocation == currentLocation);
}

//---------------------------------------------------------------------------
/* The getCurrent method is a helper method that returns the current room
 * the player is in as an areaNode pointer.
 * INCOMING DATA: None
 * OUTGOING DATA: areaNode* pointing to the current room.
 */
std::shared_ptr<areaNode> Player::getCurrent() const
{
    return currentLocation;
}

//---------------------------------------------------------------------------
/* The inventory method is a helper method used to display the contents of
 * the players inventory. When called, it prints the names of all items in
 * the inventory, assuming there are items in it.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Player::inventory() const
{
    if (values.size() == 0)
    {
        std::cout << "No currencies in your inventory." << std::endl;
    }
    else
    {
        std::cout << "You have the following currencies:\n";
        for (const auto& value : values)
        {
            std::cout << "\t" << value.currency << ": " << value.amount << std::endl;
        }
    }
    if (items.isEmptyList())  // No items in inventory
    {
        std::cout << "No items are in your inventory." << std::endl;
    }
    else
    {
        std::cout << "You have the following items:" << std::endl;
        items.printNames();
    }
}

//---------------------------------------------------------------------------
/* The take method allows players to enter the name of an item and, if it is
 * in the current area, removes the item from the current area and adds it to
 * the player inventory.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Player::take()
{
    std::string itemName;
    std::shared_ptr<Item> foundItem = nullptr;
    std::shared_ptr<nodeType<std::shared_ptr<Item>>> curItem = nullptr;
    uLList<std::shared_ptr<Item>>& areaItems = currentLocation->info->items;

    std::cout << "Take what item? ";
    getline(std::cin, itemName);

    if (areaItems.isEmptyList())
    {  // No items in current area.
        std::cout << "No items are in this area to take." << std::endl;
        return;
    }

    // Loop through items in current area to see if any match itemName.
    curItem = areaItems.getFirst();
    while (curItem != nullptr)
    {
        if (curItem->info->getName() == itemName)
        {  // Found item whose name matches itemName, save item and exit loop.
            foundItem = curItem->info;
            break;
        }
        else
        {
            curItem = curItem->link;
        }
    }

    // If item was found, then foundItem will point to it.
    if (foundItem != nullptr)
    {  // Take specified item from area.
        std::cout << "You have taken: " << foundItem->getName() << std::endl;
        areaItems.deleteNode(foundItem);
        items.insertLast(foundItem);
    }
    else  // Specified item was not found in area.
    {
        std::cout << "No item by that name here." << std::endl;
    }
}

//---------------------------------------------------------------------------
/* The leave method allows players to enter the name of an item and, if the
 * item is in their inventory, removes the item from their inventory and add
 * it to the current area.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Player::leave()
{
    std::string itemName;
    std::shared_ptr<Item> foundItem = nullptr;
    std::shared_ptr<nodeType<std::shared_ptr<Item>>> curItem = nullptr;

    std::cout << "Leave what item? ";
    getline(std::cin, itemName);

    if (items.isEmptyList())
    {  // No items in inventory.
        std::cout << "You have no items in your inventory." << std::endl;
        return;
    }

    // Loop through items in inventory to see if any match itemName.
    curItem = items.getFirst();
    while (curItem != nullptr)
    {
        if (curItem->info->getName() == itemName)
        {  // Found item whose name matches itemName, save item and exit loop.
            foundItem = curItem->info;
            break;
        }
        else
        {
            curItem = curItem->link;
        }
    }

    // If item was found, then foundItem will point to it.
    if (foundItem != nullptr)
    {  // Drop specified item in current area.
        std::cout << "You have dropped: " << foundItem->getName() << std::endl;
        items.deleteNode(foundItem);
        currentLocation->info->items.insertLast(foundItem);
    }
    else  // Specified item was not found in inventory.
    {
        std::cout << "No item by that name in your inventory." << std::endl;
    }
}

//---------------------------------------------------------------------------
/* The examine method allows players to enter the name of an item and, if the
 * item is in their inventory, will print the description of the item to
 * the console.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Player::examine() const
{
    std::string itemName;
    std::shared_ptr<Item> foundItem = nullptr;

    std::cout << "Examine what item? ";
    getline(std::cin, itemName);

    if (items.isEmptyList())
    {  // No items in inventory.
        std::cout << "You have no items in your inventory." << std::endl;
        return;
    }

    foundItem = getItemByName(itemName);
    if (foundItem == nullptr)
    {
        std::cout << "No item by that name in your inventory." << std::endl;
        return;
    }
    else
    {
        std::cout << foundItem->getDesc() << "\nCost: ";
        std::cout << foundItem->getValue().amount << " " << foundItem->getValue().currency;
        std::cout << std::endl;
    }
}

//---------------------------------------------------------------------------
/* The giveItemToNPC method allows the player to give
 * an item to an NPC in their current location
 * INCOMING DATA: none
 * OUTGOING DATA: outputs the status of whether the give action was successful
 */
void Player::giveItemToNPC()
{
    std::string npcName;
    std::cout << "Who do you wish to give an item to? ";
    getline(std::cin, npcName);

    std::shared_ptr<NPC> npc = currentLocation->info->getNPCByName(npcName);
    if (npc == nullptr)
    {
        std::cout << "There is no such person in this area \n";
    }
    else
    {
        npc->give(*this);
    }
}

//---------------------------------------------------------------------------
/* The talkToNPC method allows the player to talk with an NPC
 * in their current location
 * INCOMING DATA: none
 * OUTGOING DATA: outputs the npcs info to the screen
 */
void Player::talkToNPC()
{
    std::string npcName;
    std::cout << "Who do you wish to give an item to? ";
    std::getline(std::cin, npcName);

    std::shared_ptr<NPC> npc = currentLocation->info->getNPCByName(npcName);
    if (npc == nullptr)
    {
        std::cout << "There is no such person in this area \n";
    }
    else
    {
        npc->talk(*this);
    }
}

//---------------------------------------------------------------------------
/* The clearCurrencies method is a helper method for clearing all currencies
 * out of the player inventory.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Player::clearCurrencies()
{
    values.clear();
}

//---------------------------------------------------------------------------
/* The checkQuests method is a helper method for updating quest completion
 * status.
 * INCOMING DATA: string event identifier.
 * OUTGOING DATA: None
 */
void Player::checkQuests(const std::string& eventID)
{
    for (const std::shared_ptr<Quest>& quest : quests)
    {
        quest->checkComplete(eventID);
    }
}

//---------------------------------------------------------------------------
/* The hasItemInInventory method is a helper method that checks if the
 * given item is in the players inventory.
 * INCOMING DATA: pointer to the item being checked for.
 * OUTGOING DATA: whether the item is in the players inventory.
 */
bool Player::hasItemInInventory(const std::shared_ptr<Item>& item) const
{
    return items.search(item);
}

//---------------------------------------------------------------------------
/* The canUseItemInCurrentArea method is a helper method that checks if the
 * provided item can be used in the area the player is currently in.
 * INCOMING DATA: Pointer to Item being checked, reference to current Map.
 * OUTGOING DATA:
 */
bool Player::canUseItemInCurrentArea(const std::shared_ptr<Item>& item, const MapV2& map) const
{
    int useableAreas = item->getActiveArea();
    return (useableAreas == 0 || useableAreas == map.reverseLookUp(currentLocation));
}

//---------------------------------------------------------------------------
/* The getItemByName method is a helper method for getting the item pointer
 * based on the name of the item.
 * INCOMING DATA: string item name.
 * OUTGOING DATA: Corresponding Item pointer.
 */
std::shared_ptr<Item> Player::getItemByName(const std::string& itemName) const
{
    for (const std::shared_ptr<Item>& item : items)
    {
        if (item->getName() == itemName)
        {
            return item;
        }
    }
    return nullptr;
}

//---------------------------------------------------------------------------
/* The hasEnoughValue method is a helper method for determining if the user
 * has enough of the given value in their inventory.
 * INCOMING DATA: Value object being checked for.
 * OUTGOING DATA: bool specifying if the check passed.
 */
bool Player::hasEnoughValue(const Value& value) const
{
    for (const Value& val2 : values)
    {
        if (val2.currency == value.currency)
        {
            return val2.amount >= value.amount;
        }
    }
    return false;
}

//---------------------------------------------------------------------------
/* The gainValue method is a helper method for adding a value amount to the
 * player inventory.
 * INCOMING DATA: Value being added to inventory.
 * OUTGOING DATA: None
 */
void Player::gainValue(const Value& value)
{
    for (Value& val2 : values)
    {
        if (val2.currency == value.currency)
        {
            val2.amount += value.amount;
            return;
        }
    }
    Value newVal = {value.currency, value.amount};
    values.push_back(newVal);
}

//---------------------------------------------------------------------------
/* The loseValue method is a helper method for subtracting a value amount
 * from the player inventory.
 * INCOMING DATA: Value object being subtracted.
 * OUTGOING DATA: None
 */
void Player::loseValue(const Value& value)
{
    for (Value& val2 : values)
    {
        if (val2.currency == value.currency)
        {
            val2.amount -= value.amount;
            return;
        }
    }
}

//---------------------------------------------------------------------------
/* The getCurrencyByName method is a helper method for getting the Value
 * object based on its name.
 * INCOMING DATA: string currency name.
 * OUTGOING DATA: None
 */
Value Player::getCurrencyByName(const std::string& currName) const
{
    for (const Value& val : values)
    {
        if (val.currency == currName)
        {
            return val;
        }
    }
    Value val = {"", 0};
    return val;
}

//---------------------------------------------------------------------------
/* The printShopInventory is a special inventory print method used to
 * display the contents of the players inventory while inside a Shop interface.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Player::printShopInventory() const
{
    std::cout << "Currencies:";
    for (const Value& value : values)
    {
        std::cout << "\n\t" << value.amount << " " << value.currency;
    }
    std::cout << "\n\nItems:";
    for (const std::shared_ptr<Item> item : items)
    {
        std::cout << "\n\t" << item->getName() << ", Cost: ";
        std::cout << item->getValue().amount << " " << item->getValue().currency;
    }
    std::cout << std::endl;
}

//---------------------------------------------------------------------------
/* The printQuests method is used to display the current quest information.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Player::printQuests() const
{
    std::cout << "Current Quests:" << std::endl;
    if (quests.isEmptyList())
    {
        std::cout << "You have no quests currently." << std::endl;
        return;
    }
    for (const std::shared_ptr<Quest>& quest : quests)
    {
        quest->print();
        if (quest != quests.back())
        {
            std::cout << std::endl;
        }
    }
}

//---------------------------------------------------------------------------
/* The cheatyPrint method is a helper method used to print a players current
 * area and their inventory to the given output stream.
 * INCOMING DATA: ostream being printed too.
 * OUTGOING DATA: None
 */
void Player::cheatyPrint(std::ostream& os) const
{
    os << "Current area: ";
    currentLocation->info->displayArea();
    os << "Inventory Items: " << std::endl;
    for (const std::shared_ptr<Item>& item : items)
    {
        os << "Item Name: " << item->getName() << std::endl;
        os << "\tDescription: " << item->getDesc() << std::endl;
        os << "\tActive Area: " << item->getActiveArea() << std::endl;
        os << "\tActive Message: " << item->getActiveMessage() << std::endl;
        os << "\tRules:" << std::endl;
        for (const std::shared_ptr<Rule>& rule : item->getItemUseRules())
        {
            os << "\t\tbeginRm=" << rule->beginRm << ", direction=" << rule->direction << ", destRm=" << rule->destRm << std::endl;
        }
        os << "\tEffects:" << std::endl;
        for (const std::shared_ptr<Effect>& effect : item->getItemConsumeEffects())
        {
            os << "\t\teffectID=" << effect->effectID << ", effectAmt=" << effect->effectAmt << std::endl;
        }
    }

    os << "Currencies: " << std::endl;
    for (const auto& value : values)
    {
        os << "\t\tName=" << value.currency;
        os << ", amount=" << value.amount << std::endl;
    }
}

//---------------------------------------------------------------------------
/* This method overloads the << operator for player objects, allowing them
 * to be printed with relative ease.
 * INCOMING DATA: output stream and Player object.
 * OUTGOING DATA: Output stream given as input.
 */
std::ostream& operator<<(std::ostream& os, const Player& player)
{
    player.cheatyPrint(os);
    return os;
}
