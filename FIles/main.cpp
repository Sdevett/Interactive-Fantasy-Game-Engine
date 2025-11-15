// ---------------------------------------------------------------------------
// Name: Group 4
// Course-Section: CS105-section 1
// Assignment: project 4
// Date due: 09/05/2025
// Description: This is version 1 of the Interactive Fiction game engine.
//  This engine allows players to move about a pre-made world defined in
//  an .ifd file.
// ---------------------------------------------------------------------------

#include <iostream>

#include "Game.h"

//---------------------------------------------------------------------------
/* The main function starts program execution. It creates a game object which
 * actually handles running the game.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
int main()
{
    std::string gameFile;
    std::cout << "Enter Name of Game File (including extension): ";
    getline(std::cin, gameFile);

    Game game(gameFile);
    game.play();

    return 0;
}
