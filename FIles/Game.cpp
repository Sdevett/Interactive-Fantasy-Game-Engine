#include "Game.h"

#include <iostream>

#include "Area.h"
#include "Player.h"

//---------------------------------------------------------------------------
/* This is the main constructor method for the game class. When called, it
 * handles initializing its internal Map and Player objects by building the
 * map and setting the player location to the first area.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
Game::Game(std::string gameFile)
{
    map.buildMap(gameFile);
    player1 = map.getPlayer();
    player1->setCurrent(map.getStart());
}

//---------------------------------------------------------------------------
/* This is the main game-loop. During each game loop, user input is received,
 * and the gamestate is updated correspondingly.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Game::play()
{
    std::string userInput;
    // cin.ignore();
    while (true)
    {
        // check game status
        if (player1->isGameOver() != 0)
        {
            player1->getCurrent()->info->displayArea();
            return;
        }
        if (!player1->playerMoved())
        {
            std::cout << "There appears to be no way to go that direction." << std::endl;
        }
        std::cout << std::endl;
        // display area data

        player1->getCurrent()->info->displayArea();

        // get movement selection
        std::cout << "Which way would you like to go?  Enter u, d, l, or r" << std::endl;
        getline(std::cin, userInput);

        // update area
        if (userInput == "u")  // User wants to go up
        {
            player1->setCurrent(player1->getCurrent()->u);
        }
        else if (userInput == "d")  // User wants to go down
        {
            player1->setCurrent(player1->getCurrent()->d);
        }
        else if (userInput == "l")  // User wants to go left
        {
            player1->setCurrent(player1->getCurrent()->l);
        }
        else if (userInput == "r")  // User wants to go right
        {
            player1->setCurrent(player1->getCurrent()->r);
        }
        else if (userInput == "search")
        {
            player1->getCurrent()->info->search();
            player1->checkQuests(std::to_string(map.reverseLookUp(player1->getCurrent()) - 1));
        }
        else if (userInput == "inventory")
        {
            player1->inventory();
        }
        else if (userInput == "take")
        {
            player1->take();
        }
        else if (userInput == "leave")
        {
            player1->leave();
        }
        else if (userInput == "examine")
        {
            player1->examine();
        }
        else if (userInput == "use")
        {
            player1->use(map);
        }
        else if (userInput == "consume")
        {
            player1->consume(map);
        }
        else if (userInput == "stats")
        {
            player1->reportStats();
        }
        else if (userInput == "talk")
        {
            player1->getCurrent()->info->talkToNPC(*player1);
        }
        else if (userInput == "shop")
        {
            player1->getCurrent()->info->accessShop(*player1);
        }
        else if (userInput == "give")
        {
            player1->getCurrent()->info->giveToNPC(*player1);
        }
        else if (userInput == "quests")
        {
            player1->printQuests();
        }
        else if (userInput == "iseedeadpeople")
        {  // issdeadpeople cheat code to reveal map
            std::cout << map << std::endl;
        }
        else if (userInput == "reset")
        {
            // clear player of all quests.
            player1->quests.initializeList();
            // clear player inventory of all items.
            player1->items.initializeList();
            player1->clearCurrencies();
            // reset all items to starting areas.
            map.resetItems();
            // reset player back to start room
            player1->setCurrent(map.getStart());
            // reset player stats back to default
            player1->resetPlayerStats();
            // reset map layout back to default
            map.linkLinks();
            // reset all Quests
            map.resetQuests();
        }
        else if (userInput == "exit")
        {
            std::cout << "Good bye!" << std::endl;
            return;
        }
        else if (userInput == "help")
        {
            std::cout << "You may type: " << std::endl;
            std::cout << "\t u, d, l, or r: to move up, down, left or right on the map," << std::endl;
            std::cout << "\t search: to search for items," << std::endl;
            std::cout << "\t inventory: to view items in inventory," << std::endl;
            std::cout << "\t take: to take an item," << std::endl;
            std::cout << "\t leave: to leave an item (from inventory)," << std::endl;
            std::cout << "\t examine: to examine an item (from inventory)," << std::endl;
            std::cout << "\t use: Use an item (from inventory)," << std::endl;
            std::cout << "\t consume: Consume an item (from inventory,)" << std::endl;
            std::cout << "\t stats: View current player stats," << std::endl;
            std::cout << "\t talk: Talk to NPC in current area," << std::endl;
            std::cout << "\t shop: Open area shop (if there is one)," << std::endl;
            std::cout << "\t give: Give item to NPC in current area," << std::endl;
            std::cout << "\t quests: View all quest descriptions," << std::endl;
            std::cout << "\t reset: to reset the game," << std::endl;
            std::cout << "\t exit: to exit the game." << std::endl;
        }
        else  // Invalid user input
        {
            std::cout << "I do not understand: " << userInput << std::endl;
        }
    }  // end while
}  // end play()
