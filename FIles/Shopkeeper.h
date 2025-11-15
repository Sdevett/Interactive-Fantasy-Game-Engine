#ifndef H_Shopkeeper
#define H_Shopkeeper

#include <memory>

#include "NPC.h"

class Shop;
class Player;

//---------------------------------------------------------------------------
/* Questgiver
 * This class defines a NPC that can serve as an accessor to a Shop.
 * This class inherits from the NPC class.
 * Public Methods:
 *  void talk(Player&)
 *  void addShop(Shop*)
 */
class Shopkeeper : public NPC
{
   public:
    void talk(Player&);
    void addShop(std::shared_ptr<Shop>);

    friend std::ostream& operator<<(std::ostream&, const Shopkeeper&);

   private:
    std::shared_ptr<Shop> shop;
};

#endif
