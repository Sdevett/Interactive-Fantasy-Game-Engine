#include "LinkData.h"

//---------------------------------------------------------------------------
/* The setDigits method is the setter for the internal digits array.
 * INCOMING DATA: 4 int room indexes that define how this room connects to
 * its neighbors. Must be provided in the order up, down, left, right.
 * OUTGOING DATA: None
 */
void LinkData::setDigits(int u, int d, int l, int r)
{
    // u,l,d,r
    digits[0] = u;
    digits[1] = d;
    digits[2] = l;
    digits[3] = r;
}

//---------------------------------------------------------------------------
/* The getDigits method is the getter for the internal digits array. When
 * accessing the array, an index should be provided.
 * INCOMING DATA: int index into the digits array
 * OUTGOING DATA: int room index stored at given index in digits array
 */
int LinkData::getDigit(int pos)
{
    return digits[pos];
}
