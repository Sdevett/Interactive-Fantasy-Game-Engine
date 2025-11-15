#include "Map.h"

#include <stdlib.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Area.h"
#include "IFDParser.h"
#include "LinkData.h"
#include "ParsingHelperStructs.h"
#include "XMLTree.h"
#include "areaNode.h"
#include "structs.h"

//---------------------------------------------------------------------------
/* The Map() method is the main constructor for the Map class. It initializes
 * the key class attributes for the class.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
Map::Map()
{
    areacnt = 0;
    ifderr = false;
}

//---------------------------------------------------------------------------
/* The buildMap() method handles parsing the tokenized .ifd file data into
 * the central areas graph used in navigating the world.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Map::buildMap(std::string gameFile)
{
    ifderr = false;
    std::shared_ptr<XMLTree> xmlTree = IFDParser::parseFile(gameFile);

    if (xmlTree->getName() == "game")
    {
        std::vector<std::shared_ptr<XMLTree>> areas = xmlTree->findall("area");
        std::shared_ptr<XMLTree> links = xmlTree->find("links");

        for (const std::shared_ptr<XMLTree>& area : areas)
        {
            makeArea(area);
        }

        makeLinks(links);
    }
    else
    {
        std::cout << " :: ERROR :: No \"<game>\" tag found." << std::endl;
        std::cout << "Game Loading Failed" << std::endl;
    }

    // link up areas
    linkLinks();
}

//---------------------------------------------------------------------------
/* The makeArea method is a helper method for the Map.buildMap method. Once
 * the buildMap has found an <area> tag, the makeArea handles parsing the
 * internal data of the <area> tag.
 * INCOMING DATA: XMLTree* containing all area data for the current area.
 * OUTGOING DATA: None
 */
void Map::makeArea(std::shared_ptr<XMLTree> areaData)
{
    std::string xstr;
    std::shared_ptr<areaNode> tempNodePtr = std::make_shared<areaNode>();
    tempNodePtr->info = std::make_unique<Area>();

    tempNodePtr->info->setDescription(areaData->find("desc")->getText());

    std::string feats = areaData->find("feats")->getText();
    std::istringstream ss(feats);

    getline(ss, xstr, ',');
    tempNodePtr->info->setID(atoi(xstr.c_str()));
    getline(ss, xstr, ',');
    tempNodePtr->info->setGoal(atoi(xstr.c_str()));

    int shopIndex = std::stoi(areaData->find("shop")->getText()) - 1;
    std::istringstream aa(areaData->find("items")->getText());
    std::vector<int> itemIndexes;
    while (std::getline(aa, xstr, ','))
    {
        itemIndexes.push_back(std::stoi(xstr) - 1);
    }

    AreaShopIndexHolder helper1 = {tempNodePtr, shopIndex};
    AreaItemIndexesHolder helper2 = {tempNodePtr, itemIndexes};

    areaShopHolder.push_back(helper1);
    areaItemHolder.push_back(helper2);

    areasVec.push_back(tempNodePtr);
}  // end makeArea()

//---------------------------------------------------------------------------
/* The makeLinks method is a helper method for the Map.buildMap method. It
 * handles parsing the <links> tags into individual linkset data.
 * INCOMING DATA: XMLTree* containing all the links data.
 * OUTGOING DATA: None
 */
void Map::makeLinks(std::shared_ptr<XMLTree> links)
{
    if (links == nullptr)
    {
        std::cout << "Warning: No <links> tag found in file." << std::endl;
        return;
    }
    std::string xstr;
    int u, d, l, r;
    std::vector<std::shared_ptr<XMLTree>> linksets = links->findall("linkset");

    for (const std::shared_ptr<XMLTree>& linkset : linksets)
    {
        std::shared_ptr<LinkData> tempLDPtr = std::make_shared<LinkData>();
        std::istringstream ss(linkset->getText());
        getline(ss, xstr, ',');
        u = atoi(xstr.c_str());
        getline(ss, xstr, ',');
        d = atoi(xstr.c_str());
        getline(ss, xstr, ',');
        l = atoi(xstr.c_str());
        getline(ss, xstr, ',');
        r = atoi(xstr.c_str());

        tempLDPtr->setDigits(u, d, l, r);
        linkVec.push_back(tempLDPtr);
    }
}  // makeLinks()

//---------------------------------------------------------------------------
/* The linkLinks method is a helper method for the Map.buildMap method. This
 * method gets called after the entire .ifd file has been parsed, and
 * handles converting the link data into the final area graph by linking
 * the rooms together based on the temporary LinkData objects.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Map::linkLinks()
{
    for (int i = 0; i < linkVec.size(); i++)
    {
        areasVec[i]->u = areasVec[(linkVec[i]->getDigit(0)) - 1];
        areasVec[i]->d = areasVec[(linkVec[i]->getDigit(1)) - 1];
        areasVec[i]->l = areasVec[(linkVec[i]->getDigit(2)) - 1];
        areasVec[i]->r = areasVec[(linkVec[i]->getDigit(3)) - 1];
    }
}

//---------------------------------------------------------------------------
/* The getStart() method returns a pointer to the first area found in the
 * .ifd file. This is assumed to be the starting room.
 * INCOMING DATA: none
 * OUTGOING DATA: areaNode* for the first room in the area list.
 */
std::shared_ptr<areaNode> Map::getStart()
{
    return areasVec[0];  // returns a pointer to the first area listed
}

//---------------------------------------------------------------------------
/* The print method prints all the data defining the current map. This is
 * intended for debug/cheat commands during the game.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void Map::print()
{
    std::cout << "******************************************************************" << std::endl;
    std::cout << "CHEATING!!!! Printing the set of areas and connections on the map." << std::endl;
    std::cout << "******************************************************************" << std::endl;
    for (int i = 0; i < areasVec.size(); i++)
    {
        std::cout << "This is area: " << i + 1 << std::endl;
        std::cout << areasVec[i]->info->getDescription() << std::endl;
        if (areasVec[i]->info->getID() == 1)
        {
            std::cout << "Area is INSTADEATH." << std::endl;
        }
        if (areasVec[i]->info->getGoal() == 1)
        {
            std::cout << "Area is GOAL." << std::endl;
        }
        std::cout << "Connections:" << std::endl;
        std::cout << "\t u: Area #" << reverseLookUp(areasVec[i]->u) << std::endl;
        std::cout << "\t d: Area #" << reverseLookUp(areasVec[i]->d) << std::endl;
        std::cout << "\t l: Area #" << reverseLookUp(areasVec[i]->l) << std::endl;
        std::cout << "\t r: Area #" << reverseLookUp(areasVec[i]->r) << std::endl;
    }
}

//---------------------------------------------------------------------------
/* The reverseLookUp is a utility method that allows you to find the index of
 * a given room (rooms are 1 indexed).
 * INCOMING DATA: areaNode* room being looked up.
 * OUTGOING DATA: int index of the given room indexed from 1
 */
int Map::reverseLookUp(std::shared_ptr<areaNode> addy) const
{
    for (int i = 0; i < areasVec.size(); i++)
    {
        if (areasVec[i] == addy)
        {
            return i + 1;
        }
    }
    // this should not happen
    return -1;
}

//---------------------------------------------------------------------------
/* This method overloads the << operator, allowing Map objects to be printed
 * easier. When Maps are printed, they display tge complete information about
 * room layouts and data. The primary use of this is for debugging or
 * activating cheats.
 * INCOMING DATA: ostream stream being written too, Map object being printed
 * OUTGOING DATA: ostream that was input for chaining purposes.
 */
std::ostream& operator<<(std::ostream& os, const Map& map)
{
    os << "******************************************************************" << std::endl;
    os << "CHEATING!!!! Printing the set of areas and connections on the map." << std::endl;
    os << "******************************************************************" << std::endl;
    for (int i = 0; i < map.areasVec.size(); i++)
    {
        os << "This is area: " << i + 1 << std::endl;
        os << map.areasVec[i]->info->getDescription() << std::endl;
        if (map.areasVec[i]->info->getID() == 1)
        {
            os << "Area is INSTADEATH." << std::endl;
        }
        if (map.areasVec[i]->info->getGoal() == 1)
        {
            os << "Area is GOAL." << std::endl;
        }
        os << "Connections:" << std::endl;
        os << "\t u: Area #" << map.reverseLookUp(map.areasVec[i]->u) << std::endl;
        os << "\t d: Area #" << map.reverseLookUp(map.areasVec[i]->d) << std::endl;
        os << "\t l: Area #" << map.reverseLookUp(map.areasVec[i]->l) << std::endl;
        os << "\t r: Area #" << map.reverseLookUp(map.areasVec[i]->r) << std::endl;
    }

    return os;
}
