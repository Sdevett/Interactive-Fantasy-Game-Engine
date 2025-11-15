#ifndef H_QUEST
#define H_QUEST
#include <iostream>

//---------------------------------------------------------------------------
/* Quest
 * This class defines the basics of a quest.
 * This class is abstract, and different types of quests must implement some
 * of its methods.
 * Public Methods:
 *  Quest()
 *  Quest(string, string, string)
 *  string getName()
 *  void setName(string)
 *  string getQuestGiver()
 *  void setQuestGiver(string)
 *  string getDescription()
 *  void setDescription(string)
 *  bool isComplete()
 *  void setComplete(bool)
 *  bool checkComplete(string)
 *  void print()
 */
class Quest
{  // Abstract Class
   public:
    Quest();
    Quest(std::string, std::string, std::string);
    std::string getName() const;
    void setName(std::string);
    std::string getQuestGiver() const;
    void setQuestGiver(std::string);
    std::string getDescription() const;
    void setDescription(std::string);
    bool isComplete() const;
    void setComplete(bool);
    virtual bool checkComplete(std::string) = 0;  // pure virtual method
    virtual void print() const;

    friend std::ostream& operator<<(std::ostream&, const Quest&);

   protected:
    std::string name;
    std::string questGiver;
    std::string description;
    bool complete;
};

#endif
