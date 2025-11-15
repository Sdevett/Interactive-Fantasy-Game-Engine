#ifndef H_Questgiver
#define H_Questgiver

#include <memory>
#include <vector>

#include "NPC.h"
#include "structs.h"

class Item;
class Quest;
class Player;

//---------------------------------------------------------------------------
/* Questgiver
 * This class defines a NPC that can create quests and give rewards for those
 * quests.
 * This class inherits from the NPC class.
 * Public Methods:
 *  void give(Player&)
 *  void talk(Player&)
 *  void setCompletiondialogue(string)
 *  void addCurrencyReward(Value)
 *  void setQuest(Quest*)
 *  void addItemReward(Item*)
 *  void resetQuest()
 */
class Questgiver : public NPC
{
   public:
    void give(Player& player);
    void talk(Player& player);
    void setCompletiondialogue(std::string d);
    void addcurrecyReward(Value reward);
    void setQuest(std::shared_ptr<Quest>);
    void addItemReward(std::shared_ptr<Item>);

    void resetQuest();

    friend std::ostream& operator<<(std::ostream&, const Questgiver&);

   private:
    std::vector<std::shared_ptr<Item>> itemRewards;
    std::vector<Value> currencyRewards;
    std::shared_ptr<Quest> quest;
    std::string completionDialogue;
    bool isCompleted;
    bool hasGivenQuest;
};

#endif
