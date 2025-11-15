#ifndef H_LinkData
#define H_LinkData

//---------------------------------------------------------------------------
/* LinkData
 * This is a helper class used during the parsing of .ifd files.
 * Specifically, it is used to temporarily hold the linking data that defines
 * how a room connects to its neighbors. It will always hold exactly 4 room
 * room indexes (up, down, left, right).
 * Public Methods/Attributes:
 *  static const int SIZE = 4;
 *  void setDigits(int, int, int, int)
 *  void getDigit(int)
 */
class LinkData
{
   public:
    static const int SIZE = 4;

    void setDigits(int, int, int, int);
    int getDigit(int);

   private:
    int digits[4];
};

#endif
