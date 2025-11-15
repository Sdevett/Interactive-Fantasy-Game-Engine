#ifndef H_AREAQUEST
#define H_AREAQUEST
#include <string>

#include "Quest.h"

//---------------------------------------------------------------------------
/* AreaQuest
 * This class implements the Quest abstract class so quests can be created that
 * require searching of areas to complete.
 * Public Methods:
 *  void setTarget(string)
 *  string getTarget()
 *  bool checkComplete(string)          (overridden)
 */
class AreaQuest : public Quest
{
   public:
    AreaQuest(std::string n, std::string q, std::string d, std::string t);
    void setTarget(std::string t);
    std::string getTarget();
    bool checkComplete(std::string area) override;

   private:
    std::string targetArea;
};

#endif
