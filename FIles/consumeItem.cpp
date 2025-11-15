#include "consumeItem.h"

//---------------------------------------------------------------------------
/* Default constructor for ConsumeItem class.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
ConsumeItem::ConsumeItem() : Item()
{
    type = "consume";
}

//---------------------------------------------------------------------------
/* The setActiveMessage is the setter for the activeMessage attribute.
 * INCOMING DATA: string activeMessage will be set to.
 * OUTGOING DATA: None
 */
void ConsumeItem::setActiveMessage(std::string s)
{
    activeMessage = s;
}

//---------------------------------------------------------------------------
/* The getActiveMessage is the getter for the activeMessage attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string current activeMessage.
 */
std::string ConsumeItem::getActiveMessage() const
{
    return activeMessage;
}

//---------------------------------------------------------------------------
/* The setActiveArea is the setter for the activeArea attribute.
 * INCOMING DATA: string activeArea will be set to.
 * OUTGOING DATA: None
 */
void ConsumeItem::setActiveArea(int i)
{
    activeArea = i;
}

//---------------------------------------------------------------------------
/* The getActiveArea is the getter for the activeArea attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: int current activeArea.
 */
int ConsumeItem::getActiveArea() const
{
    return activeArea;
}

//---------------------------------------------------------------------------
/* The addEffect method adds an Effect to the effects vector attribute.
 * INCOMING DATA: Effect pointer being added to the rules vector.
 * OUTGOING DATA: None
 */
void ConsumeItem::addEffect(std::shared_ptr<Effect> temp)
{
    effects.push_back(temp);
}

//---------------------------------------------------------------------------
/* The getItemConsumeEffects method is the getter for the effects vector
 * attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: vector<Effect*> current effects.
 */
std::vector<std::shared_ptr<Effect>> ConsumeItem::getItemConsumeEffects() const
{
    return effects;
}

std::ostream& operator<<(std::ostream& os, const ConsumeItem& item)
{
    os << "Consume Item:\n";
    os << "\tName: " << item.name << std::endl;
    os << "\tDesc: " << item.description << std::endl;
    os << "\tQuest Item: " << (item.questItem ? "True" : "False") << std::endl;
    os << "\tValue: " << item.itemValue.currency << ": " << item.itemValue.amount << std::endl;
    os << "\tActive Message: " << item.activeMessage << std::endl;
    os << "\tActive Area: " << item.activeArea << std::endl;
    os << "\tEffects: [";
    for (auto effect : item.effects)
    {
        os << effect->effectID << " " << effect->effectAmt << ", ";
    }
    os << "]\n";
    return os;
}
