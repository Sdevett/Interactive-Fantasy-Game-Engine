#ifndef H_useItem
#define H_useItem

#include <iostream>
#include <memory>
#include <vector>

#include "Item.h"
#include "structs.h"

//---------------------------------------------------------------------------
/* UseItem
 * The UseItem inherits from the Item class, and implements the storage of
 * custom Rules objects for each item.
 * This class provides the same methods as the basic Item class, but overrides
 * the methods centered around the active message, active area, and Rules.
 * Public Methods:
 *  UseItem()
 *  void setName(string)
 *  void setDesc(string)
 *  void setSR(int)
 *  string getName() const
 *  string getDesc() const
 *  int getSR() const
 *  void displayName() const
 *  void displayDesc() const
 *  void setActiveMessage(string)                       (overriden)
 *  string getActiveMessage const                       (overriden)
 *  void setActiveArea(int)                             (overriden)
 *  int getActiveArea() const                           (overriden)
 *  void addRule(Rule*)                                 (overriden)
 *  vector<Rule*> getItemUseRules() const               (overriden)
 *  void addEffect(Effect*)
 *  vector<Effect*> getItemConsumeEffects() const
 *  friend ostream& operator<<(ostream&, const Item&)
 */
class UseItem : public Item
{
   public:
    UseItem();
    void setActiveMessage(std::string s) override;
    std::string getActiveMessage() const override;
    void setActiveArea(int i) override;
    int getActiveArea() const override;
    void addRule(std::shared_ptr<Rule> temp) override;
    std::vector<std::shared_ptr<Rule>> getItemUseRules() const override;

    friend std::ostream& operator<<(std::ostream&, const UseItem&);

   private:
    std::vector<std::shared_ptr<Rule>> rules;
};
#endif
