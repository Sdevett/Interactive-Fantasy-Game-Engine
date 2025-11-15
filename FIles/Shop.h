#ifndef H_Shop
#define H_Shop

#include <memory>
#include <vector>

#include "ull.h"

class Player;
class Item;

//---------------------------------------------------------------------------
/* Shop
 * This class provides an interface for buying and/or selling items to the
 * user. Any time the classes "browse" method is used, the shop interface will
 * open, handling the shopping aspect.
 * Public Methods:
 *  void browse(Player&)
 *  void addItem(Item*)
 *  void removeItem(Item*)
 *  void clearItems()
 */
class Shop
{
   public:
    void browse(Player&);
    void addItem(std::shared_ptr<Item>);
    void removeItem(std::shared_ptr<Item>);
    void clearItems();

    friend std::ostream& operator<<(std::ostream&, const Shop&);

   private:
    std::vector<int> itemIndexes;
    uLList<std::shared_ptr<Item>> itemList;
    std::shared_ptr<Item> searchForItemByName(std::string) const;
};

#endif
