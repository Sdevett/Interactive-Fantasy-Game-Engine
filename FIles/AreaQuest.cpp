#include "AreaQuest.h"

//---------------------------------------------------------------------------
/* Main Constructor for AreaQuest.
 * INCOMING DATA: strings for the quest name, questgiver name, description, and
 * target area data.
 * OUTGOING DATA: None
 */
AreaQuest::AreaQuest(
    std::string name, std::string questGiver,
    std::string desc, std::string targetArea) : Quest(name, questGiver, desc)
{
    this->targetArea = targetArea;
}

//---------------------------------------------------------------------------
/* The setTarget method is the setter method for the internal targetArea attribute.
 * INCOMING DATA: string target area
 * OUTGOING DATA: None
 */
void AreaQuest::setTarget(std::string targetArea)
{
    targetArea = targetArea;
}

//---------------------------------------------------------------------------
/* The getTarget method is the getter method for the internal targetArea attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string target area.
 */
std::string AreaQuest::getTarget()
{
    return targetArea;
}

//---------------------------------------------------------------------------
/* The checkComplete method checks if the quest is completed and marks it
 * when it is.
 * INCOMING DATA: string event identifier.
 * OUTGOING DATA: bool specifying if it is complete.
 */
bool AreaQuest::checkComplete(std::string area)
{
    if (area == targetArea)
    {
        complete = true;
        return true;
    }
    return false;
}
