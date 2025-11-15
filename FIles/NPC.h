#ifndef _NPC_H_
#define _NPC_H_

#include <string>

class Player;

//---------------------------------------------------------------------------
/* NPC
 * This class defines a generic NPC that can be talked too, and can be given
 * items/currrencies.
 * Public Methods:
 *  void give(Player&)
 *  void talk(Player&)
 *  string getName()
 *  string getDesc()
 *  int getStart()
 *  void setName(string)
 *  void setDesc(string)
 *  void setStart(int)
 */
class NPC
{
   public:
    virtual void give(Player&);
    virtual void talk(Player&);

    std::string getName();
    std::string getDesc();
    int getStart();

    void setName(std::string);
    void setDesc(std::string);
    void setStart(int);

    friend std::ostream& operator<<(std::ostream&, const NPC&);

   protected:
    std::string name;
    std::string desc;
    int startArea;
};

#endif
