#ifndef H_Game
#define H_Game

#include <memory>
#include <string>

#include "MapV2.h"

class Player;

//---------------------------------------------------------------------------
/* Game
 * This class handles running the game, including getting user input and
 * keeping track of the decisions made.
 * Internally, this object keeps track of a Player object and a Map object.
 * Public Methods:
 *  Game(string)
 *  void play()
 */
class Game
{
   private:
    std::shared_ptr<Player> player1;
    MapV2 map;

   public:
    Game(std::string);
    void play();
};

#endif
