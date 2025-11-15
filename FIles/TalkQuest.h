#ifndef H_TALKQUEST
#define H_TALKQUEST
#include <string>

#include "Quest.h"

//---------------------------------------------------------------------------
/* TalkQuest
 * This class implements the Quest abstract class so quests can be created that
 * require talking to NPCs to complete.
 * Public Methods:
 *  void setTarget(string)
 *  string getTarget()
 *  bool checkComplete(string)          (overridden)
 */
class TalkQuest : public Quest
{
   public:
    TalkQuest(std::string, std::string, std::string, std::string);
    void setTarget(std::string);
    std::string getTarget();
    bool checkComplete(std::string) override;

   private:
    std::string targetNPC;
};

#endif
