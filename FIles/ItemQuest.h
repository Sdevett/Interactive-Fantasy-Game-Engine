#ifndef H_ITEMQUEST
#define H_ITEMQUEST

#include <string>

#include "Quest.h"

//---------------------------------------------------------------------------
/* ItemQuest
 * This class implements the Quest abstract class so quests can be created that
 * require fetching an item to complete.
 * Public Methods:
 *  void setTarget(string)
 *  string getTarget()
 *  bool checkComplete(string)          (overridden)
 */
class ItemQuest : public Quest
{
   public:
    ItemQuest(std::string n, std::string q, std::string d, std::string t);
    // setters
    void setQuestName(std::string n);
    void setQuestGiver(std::string q);
    void setDesc(std::string d);
    void setTarget(std::string t);
    // getters
    std::string getItemName();
    std::string getQuestGiver();
    std::string getDesc();
    std::string getTarget();

    bool checkComplete(std::string item) override;

   private:
    std::string targetItem;
};

#endif
