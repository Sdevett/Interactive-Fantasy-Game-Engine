#ifndef H_ITEM
#define H_ITEM

#include <iostream>
#include <memory>
#include <vector>

#include "structs.h"

//---------------------------------------------------------------------------
/* Item
 * The item class handles defining and storing data needed for items in the
 * game world.
 * Each item has a name, description, and starting room defined in the .ifd
 * file, along with several other attributes used by derived items.
 * Additionally, there are also several helper methods to make using
 * items easier.
 * Public Methods:
 *  Item()
 *  void setName(string)
 *  void setDesc(string)
 *  void setSR(int)
 *  string getName() const
 *  string getDesc() const
 *  int getSR() const
 *  void displayName() const
 *  void displayDesc() const
 *  void setActiveMessage(string)
 *  string getActiveMessage const
 *  void setActiveArea(int)
 *  int getActiveArea() const
 *  void addRule(Rule*)
 *  vector<Rule*> getItemUseRules() const
 *  void addEffect(Effect*)
 *  vector<Effect*> getItemConsumeEffects() const
 *  friend ostream& operator<<(ostream&, const Item&)
 */
class Item
{
   public:
    Item();
    void setName(std::string n);
    void setDesc(std::string desc);
    void setValue(Value value);
    std::string getName() const;
    std::string getDesc() const;
    Value getValue() const;
    void displayName() const;
    void displayDesc() const;
    std::string getType() const;
    bool isQuestItem() const;
    void setQuestItem();

    virtual void setActiveMessage(std::string s);
    virtual std::string getActiveMessage() const;
    virtual void setActiveArea(int i);
    virtual int getActiveArea() const;
    virtual void addRule(std::shared_ptr<Rule> temp);
    virtual std::vector<std::shared_ptr<Rule>> getItemUseRules() const;
    virtual void addEffect(std::shared_ptr<Effect> temp);
    virtual std::vector<std::shared_ptr<Effect>> getItemConsumeEffects() const;

    friend std::ostream& operator<<(std::ostream&, const Item&);

   protected:
    std::string name;
    std::string description;
    int startRoom;
    std::string activeMessage;
    int activeArea;
    std::string type;
    bool questItem;
    Value itemValue;
};

#endif
