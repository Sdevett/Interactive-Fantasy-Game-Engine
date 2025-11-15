#ifndef H_ConsumeItem
#define H_ConsumeItem

#include <iostream>
#include <memory>
#include <vector>

#include "Item.h"
#include "structs.h"

//---------------------------------------------------------------------------
/* ConsumeItem
 * The ConsumeItem inherits from the Item class, and implements the storage of
 * custom Effects objects for each item.
 * This class provides the same methods as the basic Item class, but overrides
 * the methods centered around the active message, active area, and Effects.
 * Public Methods:
 *  ConsumeItem()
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
 *  void addRule(Rule*)
 *  vector<Rule*> getItemUseRules() const
 *  void addEffect(Effect*)                             (overriden)
 *  vector<Effect*> getItemConsumeEffects() const       (overriden)
 *  friend ostream& operator<<(ostream&, const Item&)
 */
class ConsumeItem : public Item
{
   public:
    ConsumeItem();
    void setActiveMessage(std::string s) override;
    std::string getActiveMessage() const override;
    void setActiveArea(int i) override;
    int getActiveArea() const override;
    void addEffect(std::shared_ptr<Effect> temp) override;
    std::vector<std::shared_ptr<Effect>> getItemConsumeEffects() const override;

    friend std::ostream& operator<<(std::ostream&, const ConsumeItem&);

   private:
    std::vector<std::shared_ptr<Effect>> effects;
};

#endif
