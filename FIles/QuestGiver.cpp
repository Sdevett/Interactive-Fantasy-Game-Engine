#include "QuestGiver.h"

#include "Item.h"
#include "Player.h"
#include "Quest.h"

//---------------------------------------------------------------------------
/* The give method allows the players to give an item to a npc and
 * if the item is this npcs target item  then it completes the quest
 * INPUT: player (Player&)
 * OUTPUT: give action completion status
 */
void Questgiver::give(Player& player)
{
    std::string giveItem;
    std::cout << "What item to give? ";
    getline(std::cin, giveItem);

    std::shared_ptr<Item> item = player.getItemByName(giveItem);

    if (item == nullptr)
    {
        Value currency = player.getCurrencyByName(giveItem);
        if (currency.currency == "")
        {
            std::cout << "You do not currently have the item " << giveItem << "." << std::endl;
            return;
        }

        Value spend = {currency.currency, 0};
        std::cout << "How much do you want to give? ";
        std::string amount;
        std::getline(std::cin, amount);
        spend.amount = std::stoi(amount);

        if (!player.hasEnoughValue(spend))
        {
            std::cout << "You can only give at most " << currency.amount << "." << std::endl;
            return;
        }

        player.loseValue(spend);
        std::cout << "You have given " << spend.amount << " " << spend.currency << " to " << name << "." << std::endl;
        return;
    }

    if (!quest->checkComplete(giveItem))
    {
        std::cout << "Something tells you you should not just give away that item." << std::endl;
        return;
    }

    std::cout << "You have given " << giveItem << " to " << name << "." << std::endl;
    player.items.deleteNode(item);
    talk(player);
}

//---------------------------------------------------------------------------
/* The talk method allows the player to talk to the npc and
 * adds the npcs quest to the player's quest ull
 * INPUT: player (Player&)
 * OUTPUT: outputs npc dialog
 */
void Questgiver::talk(Player& player)
{
    player.checkQuests(name);
    if (isCompleted)
    {
        std::cout << name << ": " << completionDialogue << std::endl;
    }
    else if (quest->isComplete())
    {
        std::cout << name << ": " << completionDialogue << std::endl;
        for (auto currencyReward : currencyRewards)
        {
            player.gainValue(currencyReward);
        }

        for (auto itemReward : itemRewards)
        {
            player.items.insertLast(itemReward);
        }

        isCompleted = true;
        player.quests.deleteNode(quest);
    }
    else if (hasGivenQuest)
    {
        std::cout << name << ": " << desc << std::endl;
    }
    else
    {
        std::cout << name << ": " << desc << std::endl;
        std::cout << "A new quest has been added to your questbook! \n";
        player.quests.insertFirst(quest);
        hasGivenQuest = true;
    }
}

//---------------------------------------------------------------------------
/* The setCompleteDialog method sets the npcs dialog after the quests completion
 * INPUT: d (string)
 * OUTPUT: none
 */
void Questgiver::setCompletiondialogue(std::string d)
{
    completionDialogue = d;
}

//---------------------------------------------------------------------------
/* The addCurrencyReward method adds a currency reward to
 * the rewardCurrencies vector
 * INPUT: reward (Vale)
 * OUTPUT: none
 */
void Questgiver::addcurrecyReward(Value reward)
{
    currencyRewards.push_back(reward);
}

//---------------------------------------------------------------------------
/* The setQuest method sets the npcs quest
 * INPUT: q (Quest*)
 * OUTPUT: none
 */
void Questgiver::setQuest(std::shared_ptr<Quest> q)
{
    quest = q;
}

//---------------------------------------------------------------------------
/* The addItemReward method adds a currency reward to
 * the itemReward vector
 * INPUT: i (Item*)
 * OUTPUT: none
 */
void Questgiver::addItemReward(std::shared_ptr<Item> i)
{
    itemRewards.push_back(i);
}

//---------------------------------------------------------------------------
/* The resetQuest method is a helper method used to reset the quest info back
 * to default.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Questgiver::resetQuest()
{
    hasGivenQuest = false;
    isCompleted = false;
    quest->setComplete(false);
}

std::ostream& operator<<(std::ostream& os, const Questgiver& npc)
{
    os << "Questgiver:\n";
    os << "\tName: " << npc.name << std::endl;
    os << "\tDesc: " << npc.desc << std::endl;
    os << "\tStart Area: " << npc.startArea << std::endl;
    os << "\tCompletion Dialogue: " << npc.completionDialogue << std::endl;
    os << "\tHas Given Quest, Is Completed: ";
    os << npc.hasGivenQuest ? "True, " : "False, ";
    os << npc.isCompleted ? "True\n" : "False\n";
    os << "\tQuest: " << npc.quest << std::endl;
    os << "\tCurrency Rewards:\n";
    if (npc.currencyRewards.size() == 0)
    {
        os << "\t\tNo Currency Rewards\n";
    }
    else
    {
        for (auto curr : npc.currencyRewards)
        {
            os << "\t\t" << curr.currency << ": " << curr.amount << std::endl;
        }
    }
    os << "\tItem Rewards:\n";
    if (npc.itemRewards.size() == 0)
    {
        os << "\t\tNo Item Rewards\n";
    }
    else
    {
        for (auto item : npc.itemRewards)
        {
            os << item;
        }
    }
    return os;
}
