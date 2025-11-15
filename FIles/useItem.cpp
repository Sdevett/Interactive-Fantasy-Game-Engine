#include "useItem.h"

//---------------------------------------------------------------------------
/* Default constructor for UseItem class.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
UseItem::UseItem() : Item()
{
    type = "use";
}

//---------------------------------------------------------------------------
/* The setActiveMessage is the setter for the activeMessage attribute.
 * INCOMING DATA: string activeMessage will be set to.
 * OUTGOING DATA: None
 */
void UseItem::setActiveMessage(std::string s)
{
    activeMessage = s;
}

//---------------------------------------------------------------------------
/* The getActiveMessage is the getter for the activeMessage attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string current activeMessage.
 */
std::string UseItem::getActiveMessage() const
{
    return activeMessage;
}

//---------------------------------------------------------------------------
/* The setActiveArea is the setter for the activeArea attribute.
 * INCOMING DATA: string activeArea will be set to.
 * OUTGOING DATA: None
 */
void UseItem::setActiveArea(int i)
{
    activeArea = i;
}

//---------------------------------------------------------------------------
/* The getActiveArea is the getter for the activeArea attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: int current activeArea.
 */
int UseItem::getActiveArea() const
{
    return activeArea;
}

//---------------------------------------------------------------------------
/* The addRule method adds a Rule to the rules vector attribute.
 * INCOMING DATA: Rule pointer being added to the rules vector.
 * OUTGOING DATA: None
 */
void UseItem::addRule(std::shared_ptr<Rule> temp)
{
    rules.push_back(temp);
}

//---------------------------------------------------------------------------
/* The getItemUseRules method is the getter for the rules vector attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: vector<Rule*> current rules.
 */
std::vector<std::shared_ptr<Rule>> UseItem::getItemUseRules() const
{
    return rules;
}

std::ostream& operator<<(std::ostream& os, const UseItem& item)
{
    os << "Use Item:\n";
    os << "\tName: " << item.name << std::endl;
    os << "\tDesc: " << item.description << std::endl;
    os << "\tQuest Item: " << (item.questItem ? "True" : "False") << std::endl;
    os << "\tValue: " << item.itemValue.currency << ": " << item.itemValue.amount << std::endl;
    os << "\tActive Message: " << item.activeMessage << std::endl;
    os << "\tActive Area: " << item.activeArea << std::endl;
    os << "\tRules: [";
    for (auto rule : item.rules)
    {
        os << rule->beginRm << " " << rule->direction << " " << rule->destRm << ", ";
    }
    os << "]\n";
    return os;
}
