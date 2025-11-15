#ifndef H_areanode
#define H_areanode

#include <memory>

class Area;

//---------------------------------------------------------------------------
/* areaNode
 * This is a helper class for managing an areas information, allowing it to
 * be formed into a graph.
 * All attributes are public, and there are no methods. Instead, there is
 * an Area object, and 4 pointers to the areaNodes surrounding the room in
 * the four cardinal directions (up, down, left, right).
 * Public Attributes:
 *  Area* info
 *  areaNode* u
 *  areaNode* d
 *  areaNode* l
 *  areaNode* r
 */
struct areaNode
{
    std::unique_ptr<Area> info;
    std::shared_ptr<areaNode> u;
    std::shared_ptr<areaNode> d;
    std::shared_ptr<areaNode> l;
    std::shared_ptr<areaNode> r;
};

#endif  // H_areanode
