#include "Shop.h"

#include <string>

#include "Item.h"
#include "Player.h"

//---------------------------------------------------------------------------
/* The browse method serves as the interface for interacting with a shop.
 * When called, this method takes control of input handling while the player
 * accesses the shop.
 * INCOMING DATA: Player for access purposes.
 * OUTGOING DATA: None
 */
void Shop::browse(Player& player)
{
    // options: exit, purchase (item), sell (item), inventory, browse, help
    std::string choice = "";
    std::string itemName;
    std::shared_ptr<Item> item = nullptr;
    while (choice != "exit")
    {
        std::cout << "\nWhat would you like to do?" << std::endl;
        std::getline(std::cin, choice);

        if (choice == "help")
        {
            std::cout << "Here is the list of commands:\n";
            std::cout << "\tbrowse - list the items in the shop.\n";
            std::cout << "\tinventory - list items in inventory.\n";
            std::cout << "\tpurchase - purchase an item from the shop.\n";
            std::cout << "\tsell - sell an item to the shop.\n";
            std::cout << "\texit - exit the shop.\n";
            std::cout << "\thelp - print commands for the shop." << std::endl;
        }
        else if (choice == "purchase")
        {
            std::cout << "What item would you like to purchase? ";
            std::getline(std::cin, itemName);

            item = searchForItemByName(itemName);

            if (item == nullptr)
            {
                std::cout << "It appears that item is not available for sell here." << std::endl;
                continue;
            }

            if (item->getValue().amount < 0)
            {
                std::cout << "Sorry, you cannot buy that item." << std::endl;
                continue;
            }

            if (!player.hasEnoughValue(item->getValue()))
            {
                std::cout << "You cannot afford this item." << std::endl;
                continue;
            }

            std::cout << "You have purchased " << itemName << std::endl;
            player.loseValue(item->getValue());
            itemList.deleteNode(item);
            player.items.insertLast(item);
        }
        else if (choice == "sell")
        {
            std::cout << "What would you like to sell? ";
            std::getline(std::cin, itemName);

            item = player.getItemByName(itemName);

            if (item == nullptr)
            {
                std::cout << "It appears you do not have that item to sell." << std::endl;
                continue;
            }

            if (item->getValue().amount < 0)
            {
                std::cout << "Sorry, I cannot take that item." << std::endl;
                continue;
            }

            std::cout << "You have sold " << itemName << std::endl;

            player.gainValue(item->getValue());

            player.items.deleteNode(item);
            itemList.insertLast(item);
        }
        else if (choice == "browse")
        {
            std::cout << "Items available for purchase:";
            if (itemList.isEmptyList())
            {
                std::cout << "\nThere are no items available for purchase." << std::endl;
                continue;
            }

            for (const std::shared_ptr<Item>& item : itemList)
            {
                std::cout << "\n\t" << item->getName() << ", Cost: ";
                std::cout << item->getValue().amount << " " << item->getValue().currency;
            }
            std::cout << std::endl;
        }
        else if (choice == "inventory")
        {
            player.printShopInventory();
        }
        else if (choice == "exit")
        {
            // do nothing.
        }
        else
        {
            std::cout << "I am sorry, I do not understand that command." << std::endl;
        }
    }
}

//---------------------------------------------------------------------------
/* The addItem method adds an item to the shop.
 * INCOMING DATA: Item pointer being added.
 * OUTGOING DATA: None
 */
void Shop::addItem(std::shared_ptr<Item> item)
{
    itemList.insertLast(item);
}

//---------------------------------------------------------------------------
/* The removeItem method removes an item from the shop.
 * INCOMING DATA: Item pointer being removed.
 * OUTGOING DATA: None
 */
void Shop::removeItem(std::shared_ptr<Item> item)
{
    itemList.deleteNode(item);
}

//---------------------------------------------------------------------------
/* The clearItems method clears the shop of all items.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Shop::clearItems()
{
    itemList.initializeList();
}

//---------------------------------------------------------------------------
/* The searchForItemByName method is a helper method for getting an item in
 * the shop by its name.
 * INCOMING DATA: string itemName.
 * OUTGOING DATA: Corresponding Item pointer.
 */
std::shared_ptr<Item> Shop::searchForItemByName(std::string itemName) const
{
    for (const std::shared_ptr<Item>& item : itemList)
    {
        if (item->getName() == itemName)
        {
            return item;
        }
    }
    return nullptr;
}

std::ostream& operator<<(std::ostream& os, const Shop& shop)
{
    os << "Shop [";
    for (auto item : shop.itemList)
    {
        os << *item << ", ";
    }
    os << "]";
    return os;
}
