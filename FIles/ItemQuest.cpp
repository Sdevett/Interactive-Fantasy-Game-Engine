#include "ItemQuest.h"

#include <iostream>
#include <string>

//---------------------------------------------------------------------------
/* Main Constructor for ItemQuest.
 * INCOMING DATA: strings for the quest name, questgiver name, description, and
 * target item data.
 * OUTGOING DATA: None
 */
ItemQuest::ItemQuest(
    std::string name, std::string questGiver,
    std::string desc, std::string targetItem) : Quest(name, questGiver, desc)
{
    this->targetItem = targetItem;
}

//---------------------------------------------------------------------------
/* The setTarget method is the setter method for the internal targetItem attribute.
 * INCOMING DATA: string target item
 * OUTGOING DATA: None
 */
void ItemQuest::setTarget(std::string targetItem)
{
    this->targetItem = targetItem;
}

//---------------------------------------------------------------------------
/* The getTarget method is the getter method for the internal targetItem attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string target item.
 */
std::string ItemQuest::getTarget()
{
    return targetItem;
}

//---------------------------------------------------------------------------
/* The checkComplete method checks if the quest is completed and marks it
 * when it is.
 * INCOMING DATA: string event identifier.
 * OUTGOING DATA: bool specifying if it is complete.
 */
bool ItemQuest::checkComplete(std::string item)
{
    if (item == targetItem)
    {
        complete = true;
        return true;
    }
    return false;
}
