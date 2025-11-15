#include "Item.h"

//---------------------------------------------------------------------------
/* Default constructor for Item class.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
Item::Item()
{
    activeMessage = "That seems quite impossible.";
    activeArea = -1;
    type = "basic";
    questItem = false;
}

//---------------------------------------------------------------------------
/* The setName method is the setter for the itemName attribute.
 * INCOMING DATA: string name of item.
 * OUTGOING DATA: None
 */
void Item::setName(std::string n)
{
    name = n;
}

//---------------------------------------------------------------------------
/* The setDesc method is the setter for the itemDesc attribute.
 * INCOMING DATA: string description of item.
 * OUTGOING DATA: None
 */
void Item::setDesc(std::string desc)
{
    description = desc;
}

//---------------------------------------------------------------------------
/* The setSR method is the setter for the startingRoomIndex attribute.
 * INCOMING DATA: int index of starting room for item.
 * OUTGOING DATA: None
 */
void Item::setValue(Value value)
{
    itemValue = value;
}

//---------------------------------------------------------------------------
/* The getName method is the getter for the itemName attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string name of item.
 */
std::string Item::getName() const
{
    return name;
}

//---------------------------------------------------------------------------
/* The getDesc method is the getter for the itemDesc attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string description of item.
 */
std::string Item::getDesc() const
{
    return description;
}

//---------------------------------------------------------------------------
/* The displayName method is a helper method that prints the item name and
 * a newline to the console.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Item::displayName() const
{
    std::cout << name << std::endl;
}

//---------------------------------------------------------------------------
/* The displayDesc method is a helper method that prints the item description
 * and a newline to the console.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Item::displayDesc() const
{
    std::cout << description << std::endl;
}

//---------------------------------------------------------------------------
/* The getType method is the getter for the type attribute.
 * INCOMING DATA: None
 * OUTGOING DATA: string type of item (basic, consume, use).
 */
std::string Item::getType() const
{
    return type;
}

//--------------------------------------------------------------------------
/*The isQuestItem method returns the boolean attribute quest item to the user
 * INCOMING DATA: None
 * OUTGOING DATA: questItem (boolean)
 */
bool Item::isQuestItem() const
{
    return questItem;
}

//--------------------------------------------------------------------------
/* The setQuestItem method sets this item as a quest item.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Item::setQuestItem()
{
    questItem = true;
}

//--------------------------------------------------------------------------
/*The getValue method returns currency value of the item
 * INCOMING DATA: None
 * OUTGOING DATA: itemValue (Value)
 */
Value Item::getValue() const
{
    return itemValue;
}

//---------------------------------------------------------------------------
/* The setActiveMessage is the setter for the activeMessage attribute.
 * NOTE: This method does not apply to standard Item objects, only to
 * derived Item objects. Calling this method on Item objects will only result
 * in a debug message getting printed out.
 * INCOMING DATA: string activeMessage will be set to.
 * OUTGOING DATA: None
 */
void Item::setActiveMessage(std::string s)
{
    std::cout << "DEBUG WARNING: Objects of the Item (basic items) class don't have active messages." << std::endl;
}

//---------------------------------------------------------------------------
/* The getActiveMessage is the getter for the activeMessage attribute.
 * NOTE: This method does not apply to standard Item objects, only to derived
 * Item objects. Calling this method on Item objects will result in default
 * data being returned.
 * INCOMING DATA: None
 * OUTGOING DATA: string current activeMessage.
 */
std::string Item::getActiveMessage() const
{
    // Objects of the Item (basic items) class don't have active messages.
    std::string aM = "";
    return aM;
}

//---------------------------------------------------------------------------
/* The setActiveArea is the setter for the activeArea attribute.
 * NOTE: This method does not apply to standard Item objects, only to
 * derived Item objects. Calling this method on Item objects will only result
 * in a debug message getting printed out.
 * INCOMING DATA: string activeArea will be set to.
 * OUTGOING DATA: None
 */
void Item::setActiveArea(int i)
{
    std::cout << "DEBUG WARNING: Objects of the Item (basic items) class don't have active areas." << std::endl;
}

//---------------------------------------------------------------------------
/* The getActiveArea is the getter for the activeArea attribute.
 * NOTE: This method does not apply to standard Item objects, only to derived
 * Item objects. Calling this method on Item objects will result in default
 * data being returned.
 * INCOMING DATA: None
 * OUTGOING DATA: int current activeArea.
 */
int Item::getActiveArea() const
{
    // as this is a basic item, it doesn't have an active area
    return -1;
}

//---------------------------------------------------------------------------
/* The addRule method adds a Rule to the rules vector attribute.
 * NOTE: This method does not apply to standard Item objects, only to
 * derived Item objects. Calling this method on Item objects will only result
 * in a debug message getting printed out.
 * INCOMING DATA: Rule pointer being added to the rules vector.
 * OUTGOING DATA: None
 */
void Item::addRule(std::shared_ptr<Rule> temp)
{
    std::cout << "DEBUG WARNING: Objects of the Item (basic items) class don't have associated rules." << std::endl;
}

//---------------------------------------------------------------------------
/* The getItemUseRules method is the getter for the rules vector attribute.
 * NOTE: This method does not apply to standard Item objects, only to derived
 * Item objects. Calling this method on Item objects will result in default
 * data being returned.
 * INCOMING DATA: None
 * OUTGOING DATA: vector<Rule*> current rules.
 */
std::vector<std::shared_ptr<Rule>> Item::getItemUseRules() const
{
    // shouldn't ever call this method directly
    std::vector<std::shared_ptr<Rule>> blank;
    return blank;
}

//---------------------------------------------------------------------------
/* The addEffect method adds an Effect to the effects vector attribute.
 * NOTE: This method does not apply to standard Item objects, only to
 * derived Item objects. Calling this method on Item objects will only result
 * in a debug message getting printed out.
 * INCOMING DATA: Effect pointer to add to the effects vector.
 * OUTGOING DATA: None
 */
void Item::addEffect(std::shared_ptr<Effect> temp)
{
    std::cout << "DEBUG WARNING: Objects of the Item (basic items) class don't have associated effects." << std::endl;
}

//---------------------------------------------------------------------------
/* The getItemConsumeEffects method is the getter for the
 * effects vector attribute.
 * NOTE: This method does not apply to standard Item objects, only to derived
 * Item objects. Calling this method on Item objects will result in default
 * data being returned.
 * INCOMING DATA: None
 * OUTGOING DATA: vector<Effect*> current effects.
 */
std::vector<std::shared_ptr<Effect>> Item::getItemConsumeEffects() const
{
    // shouldn't ever call this method directly
    std::vector<std::shared_ptr<Effect>> blank;
    return blank;
}

//---------------------------------------------------------------------------
/* This method overloads the << operator to allow for printing debug info
 * about the item to the specified stream.
 * INCOMING DATA: ostream stream being printed to, item being printed.
 * OUTGOING DATA: ostream object passed in for chaining purposes.
 */
std::ostream& operator<<(std::ostream& os, const Item& item)
{
    os << "Basic Item:\n";
    os << "\tName: " << item.getName() << std::endl;
    os << "\tDesc: " << item.getDesc() << std::endl;
    os << "\tQuest Item: " << (item.questItem ? "True" : "False") << std::endl;
    os << "\tValue: " << item.itemValue.currency << ": " << item.itemValue.amount << std::endl;
    return os;
}
