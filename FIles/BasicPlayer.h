#ifndef H_BasicPlayer
#define H_BasicPlayer

#include <iostream>
#include <memory>

#include "Player.h"
#include "structs.h"

class Item;
class MapV2;

//---------------------------------------------------------------------------
/* BasicPlayer
 * This class implements a simple player object that inherits from the
 * abstract Player class.
 * This class provides overrided implementations of certain methods specific
 * to the features this player type supports (which is just the base player
 * features).
 * Public Methods:
 *  int isGameOver()            (override)
 *  void resetPlayerStats()     (override)
 *  void reportStats()          (override)
 *  void consume(MapV2&)        (override)
 *  void use(MapV2)             (override)
 */
class BasicPlayer : public Player
{
   public:
    int isGameOver() const override;
    void resetPlayerStats() override;
    void reportStats() const override;
    void consume(MapV2&) override;
    void use(MapV2&) override;

   protected:
    void cheatyPrint(std::ostream&) const override;
};

#endif
