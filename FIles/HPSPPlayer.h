#ifndef H_HPSPPlayer
#define H_HPSPPlayer

#include <iostream>
#include <memory>

#include "Player.h"
#include "structs.h"

class MapV2;

//---------------------------------------------------------------------------
/* HPSPPlayer
 * This class implements the functionality for a Hit-Point and Sanity-Point
 * based Player type.
 * This class provides overrided implementations of certain methods specific
 * to the features this player type supports (which are hit-point and
 * sanity-point totals).
 * Public Methods:
 *  HPSPPlayer()
 *  int isGameOver()            (override)
 *  void resetPlayerStats()     (override)
 *  void reportStats()          (override)
 *  void consume(MapV2&)        (override)
 *  void use(MapV2)             (override)
 */
class HPSPPlayer : public Player
{
   public:
    HPSPPlayer();
    int isGameOver() const override;
    void resetPlayerStats() override;
    void reportStats() const override;
    void consume(MapV2&) override;
    void use(MapV2&) override;

   protected:
    void cheatyPrint(std::ostream&) const override;

   private:
    int hitPoints;
    int sanityPoints;

    void updateStatsByEffect(const std::shared_ptr<Effect>&);
};

#endif
