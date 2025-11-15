#ifndef H_Map
#define H_Map

#include <memory>
#include <string>
#include <vector>

#include "ParsingHelperStructs.h"
#include "areaNode.h"

class LinkData;
class XMLTree;

//---------------------------------------------------------------------------
/* Map
 * The map object is used to load and manage the area graph that defines how
 * areas connect to eachother.
 * Additionally, it also provides several helper methods to make interacting
 * with the area graph easier.
 * Public Methods:
 *  Map()
 *  void buildMap()
 *  void makeArea(XMLTree*)
 *  void makeLinks(XMLTree*)
 *  void linkLinks()
 *  areaNode* getStart()
 *  void print()
 *  int reverseLookUp(areaNode*) const
 *  friend ostream& operator<<(ostream&, const Map&)
 */
class Map
{
   public:
    Map();
    void buildMap(std::string);
    void makeArea(std::shared_ptr<XMLTree>);
    void makeLinks(std::shared_ptr<XMLTree>);
    void linkLinks();
    std::shared_ptr<areaNode> getStart();
    void print();
    int reverseLookUp(std::shared_ptr<areaNode>) const;
    friend std::ostream& operator<<(std::ostream&, const Map&);

   protected:
    std::vector<std::shared_ptr<areaNode>> areasVec;
    int areacnt;
    std::vector<std::shared_ptr<LinkData>> linkVec;
    std::vector<AreaShopIndexHolder> areaShopHolder;
    std::vector<AreaItemIndexesHolder> areaItemHolder;

    bool ifderr;
};

#endif
