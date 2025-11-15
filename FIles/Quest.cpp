#include "Quest.h"

//---------------------------------------------------------------------------
/* Default constructor for quests.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
Quest::Quest()
{
    name = "";
    questGiver = "";
    description = "";
    complete = false;
}

//---------------------------------------------------------------------------
/* Main constructor for quests.
 * INCOMING DATA: string quest name, questgiver name, and description.
 * OUTGOING DATA: None
 */
Quest::Quest(std::string n, std::string q, std::string d)
{
    name = n;
    questGiver = q;
    description = d;
    complete = false;
}

//---------------------------------------------------------------------------
/* Getter method for name attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string name.
 */
std::string Quest::getName() const
{
    return name;
}

//---------------------------------------------------------------------------
/* Setter method for name attribute.
 * INCOMING DATA: string name.
 * OUTGOING DATA: None
 */
void Quest::setName(std::string name)
{
    this->name = name;
}

//---------------------------------------------------------------------------
/* Getter method for questGiver attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string questGiver name.
 */
std::string Quest::getQuestGiver() const
{
    return questGiver;
}

//---------------------------------------------------------------------------
/* Setter method for questGiver attribute.
 * INCOMING DATA: string questGiver name.
 * OUTGOING DATA: None
 */
void Quest::setQuestGiver(std::string questGiver)
{
    this->questGiver = questGiver;
}

//---------------------------------------------------------------------------
/* Getter method for description attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string description.
 */
std::string Quest::getDescription() const
{
    return description;
}

//---------------------------------------------------------------------------
/* Setter method for description attribute.
 * INCOMING DATA: string description.
 * OUTGOING DATA: None
 */
void Quest::setDescription(std::string desc)
{
    this->description = desc;
}

//---------------------------------------------------------------------------
/* Getter method for complete attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: bool specifying whether the quest is complete.
 */
bool Quest::isComplete() const
{
    return complete;
}

//---------------------------------------------------------------------------
/* Setter method for complete attribute.
 * INCOMING DATA: bool specifying whether the quest is complete.
 * OUTGOING DATA: None
 */
void Quest::setComplete(bool completion)
{
    this->complete = completion;
}

//---------------------------------------------------------------------------
/* The print method is a helper method for printing the state of the quest.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Quest::print() const
{
    std::cout << *this;
}

std::ostream& operator<<(std::ostream& os, const Quest& quest)
{
    os << "Quest: " << quest.name << "\nGiven by: " << quest.questGiver
       << "\nDescription: " << quest.description << "\nCompleted: ";
    if (quest.complete)
    {
        os << "Yes" << std::endl;
    }
    else
    {
        os << "No" << std::endl;
    }
    return os;
}
