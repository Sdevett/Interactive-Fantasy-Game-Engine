#include "TalkQuest.h"

#include <iostream>
#include <string>

//---------------------------------------------------------------------------
/* Main Constructor for TalkQuest.
 * INCOMING DATA: strings for the quest name, questgiver name, description, and
 * target NPC data.
 * OUTGOING DATA: None
 */
TalkQuest::TalkQuest(
    std::string name, std::string questGiver,
    std::string desc, std::string targetNPC) : Quest(name, questGiver, desc)
{
    this->targetNPC = targetNPC;
}

//---------------------------------------------------------------------------
/* The setTarget method is the setter method for the internal targetNPC attribute.
 * INCOMING DATA: string target NPC
 * OUTGOING DATA: None
 */
void TalkQuest::setTarget(std::string targetNPC)
{
    this->targetNPC = targetNPC;
}

//---------------------------------------------------------------------------
/* The getTarget method is the getter method for the internal targetNPC attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string target NPC.
 */
std::string TalkQuest::getTarget()
{
    return targetNPC;
}

//---------------------------------------------------------------------------
/* The checkComplete method checks if the quest is completed and marks it
 * when it is.
 * INCOMING DATA: string event identifier.
 * OUTGOING DATA: bool specifying if it is complete.
 */
bool TalkQuest::checkComplete(std::string NPC)
{
    if (NPC == targetNPC)
    {
        complete = true;
        return true;
    }
    return false;
}
