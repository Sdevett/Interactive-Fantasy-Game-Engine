#include "MapV2.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Area.h"
#include "AreaQuest.h"
#include "BasicPlayer.h"
#include "ConsumeItem.h"
#include "HPSPPlayer.h"
#include "IFDParser.h"
#include "Item.h"
#include "ItemQuest.h"
#include "NPC.h"
#include "ParsingHelperStructs.h"
#include "Questgiver.h"
#include "Shop.h"
#include "Shopkeeper.h"
#include "TalkQuest.h"
#include "UseItem.h"
#include "XMLTree.h"
#include "areaNode.h"

//---------------------------------------------------------------------------
/* The MapV2() method is the main constructor for the MapV2 class. It
 * initializes the key class attributes for the class.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
MapV2::MapV2() : Map()
{
    player = nullptr;
}

//---------------------------------------------------------------------------
/* The buildMap() method handles parsing the tokenized .ifd file data into
 * the central areas graph used in navigating the world.
 * INCOMING DATA: string name of .ifd file to build.
 * OUTGOING DATA: None
 */
void MapV2::buildMap(std::string gameFile)
{
    ifderr = false;
    std::shared_ptr<XMLTree> xmlTree = IFDParser::parseFile(gameFile);
    if (xmlTree->getName() == "game")
    {
        std::shared_ptr<XMLTree> links = xmlTree->find("links");
        std::shared_ptr<XMLTree> player = xmlTree->find("ptype");
        std::vector<std::shared_ptr<XMLTree>> areas = xmlTree->findall("area");
        std::vector<std::shared_ptr<XMLTree>> items = xmlTree->findall("item");
        std::vector<std::shared_ptr<XMLTree>> npcs = xmlTree->findall("npc");
        std::vector<std::shared_ptr<XMLTree>> shops = xmlTree->findall("shop");

        makePlayer(player);
        makeLinks(links);

        for (const std::shared_ptr<XMLTree>& area : areas)
        {
            makeArea(area);
        }

        for (const std::shared_ptr<XMLTree>& item : items)
        {
            makeItem(item);
        }

        for (const std::shared_ptr<XMLTree>& NPC : npcs)
        {
            makeNPC(NPC);
        }

        for (const std::shared_ptr<XMLTree>& shop : shops)
        {
            makeShop(shop);
        }
    }
    else  // Incorrectly formatted .ifd file
    {
        std::cout << " :: ERROR :: No \"<game>\" tag found." << std::endl;
        std::cout << "Game Loading Failed" << std::endl;
    }

    // link up areas
    linkLinks();
    // link NPCs to their area
    linkNPCs();
    // link shops to their locations
    linkShops();
    // link quest data
    linkQuestData();
    // add items to starting roosm
    insertItems();
}

//---------------------------------------------------------------------------
/* The makePlayer method is a helper method that handles creation of a
 * Player-type object based on the data stored inside the given <ptype> tag.
 * INCOMING DATA: XMLTree* representing the <ptype> tag.
 * OUTGOING DATA: None
 */
void MapV2::makePlayer(std::shared_ptr<XMLTree> pType)
{
    if (pType == nullptr || pType->getText() == "basic")
    {
        player = std::make_shared<BasicPlayer>();
    }
    else if (pType->getText() == "hpsp")
    {
        player = std::make_shared<HPSPPlayer>();
    }
    else
    {
        std::cout << "Invalid player type provided: " << pType->getText() << std::endl;
        std::exit(-1);
    }
}

//---------------------------------------------------------------------------
/* The makeItem method is a helper method for the MapV2.buildMap method. Once
 * the buildMap has found an <item> tag, makeItem handles parsing the
 * internal data of the <item> tag.
 * INCOMING DATA: XMLTree* containing all the item data.
 * OUTGOING DATA: None
 */
void MapV2::makeItem(std::shared_ptr<XMLTree> item)
{
    std::shared_ptr<XMLTree> basicSearchRes = item->find("basic");
    std::shared_ptr<XMLTree> useSearchRes = item->find("use");
    std::shared_ptr<XMLTree> consumeSearchRes = item->find("consume");

    if (basicSearchRes != nullptr)
    {
        items.push_back(makeBasicItem(basicSearchRes));
    }
    else if (useSearchRes != nullptr)
    {
        items.push_back(makeUseItem(useSearchRes));
    }
    else if (consumeSearchRes != nullptr)
    {
        items.push_back(makeConsumeItem(consumeSearchRes));
    }
    else
    {
        std::cout << "Invalid item type provided." << std::endl;
        std::cout << item << std::endl;
    }
}

//---------------------------------------------------------------------------
/* The makeNPC method is a helper method for the MapV2.buildMap method. Once
 * the buildMap has found an <NPC> tag, makeNPC handles parsing the
 * internal data of the <NPC> tag.
 * INCOMING DATA: XMLTree* containing all the NPC data.
 * OUTGOING DATA: None
 */
void MapV2::makeNPC(std::shared_ptr<XMLTree> npc)
{
    std::shared_ptr<XMLTree> genericSearchRes = npc->find("generic");
    std::shared_ptr<XMLTree> shopkeeperSearchRes = npc->find("shopkeeper");
    std::shared_ptr<XMLTree> questgiverSearchRes = npc->find("questgiver");
    if (genericSearchRes != nullptr)
    {
        NPCs.push_back(makeGenericNPC(genericSearchRes));
    }
    else if (shopkeeperSearchRes != nullptr)
    {
        NPCs.push_back(makeShopkeeper(shopkeeperSearchRes));
    }
    else if (questgiverSearchRes != nullptr)
    {
        NPCs.push_back(makeQuestgiver(questgiverSearchRes));
    }
    else
    {
        std::cout << "Invalid NPC type provided." << std::endl;
        std::cout << npc << std::endl;
    }
}

//---------------------------------------------------------------------------
/* The makeShop method is a helper method for the MapV2.buildMap method. Once
 * the buildMap has found a <shop> tag, makeShop handles parsing the
 * internal data of the <shop> tag.
 * INCOMING DATA: XMLTree* containing all the item data.
 * OUTGOING DATA: None
 */
void MapV2::makeShop(std::shared_ptr<XMLTree> shop)
{
    std::shared_ptr<XMLTree> items = shop->find("items");
    std::vector<int> indexes;
    std::string xstr;
    std::istringstream ss(items->getText());

    while (std::getline(ss, xstr, ','))
    {
        indexes.push_back(std::stoi(xstr) - 1);
    }

    std::shared_ptr<Shop> shopObj = std::make_shared<Shop>();
    ShopItemIndexHolder helper = {shopObj, indexes};

    shops.push_back(shopObj);
    shopItemHolder.push_back(helper);
}

//---------------------------------------------------------------------------
/* The makeBasicItem method is a helper method for the MapV2.makeItem method.
 * Once makeItem has found a <basic> tag, makeBasicItem handles parsing the
 * internal data of the <basic> tag, returning the new Item object.
 * INCOMING DATA: XMLTree* containing all the basic item data.
 * OUTGOING DATA: Pointer to Item object that was created.
 */
std::shared_ptr<Item> MapV2::makeBasicItem(std::shared_ptr<XMLTree> basicItem)
{
    std::shared_ptr<Item> itemPtr = std::make_shared<Item>();
    std::string name = basicItem->find("name")->getText();
    std::string desc = basicItem->find("desc")->getText();

    std::shared_ptr<XMLTree> value = basicItem->find("value");
    std::string type = value->find("type")->getText();
    int amount = std::stoi(value->find("amount")->getText());

    Value worth = {type, amount};

    itemPtr->setName(name);
    itemPtr->setDesc(desc);
    itemPtr->setValue(worth);

    return itemPtr;
}

//---------------------------------------------------------------------------
/* The makeUseItem method is a helper method for the MapV2.makeItem method.
 * Once makeItem has found a <use> tag, makeUseItem handles parsing the
 * internal data of the <use> tag, returning the new UseItem object.
 * INCOMING DATA: XMLTree* containing all the use item data.
 * OUTGOING DATA: Pointer to UseItem object that was created.
 */
std::shared_ptr<UseItem> MapV2::makeUseItem(std::shared_ptr<XMLTree> useItem)
{
    std::shared_ptr<UseItem> itemPtr = std::make_shared<UseItem>();
    std::string xstr;
    std::string name = useItem->find("name")->getText();
    std::string desc = useItem->find("desc")->getText();
    std::string actmess = useItem->find("actmess")->getText();
    int actar = stoi(useItem->find("actar")->getText());
    std::vector<std::shared_ptr<XMLTree>> rules = useItem->findall("rule");

    std::shared_ptr<XMLTree> value = useItem->find("value");
    std::string type = value->find("type")->getText();
    int amount = std::stoi(value->find("amount")->getText());

    Value worth = {type, amount};

    itemPtr->setName(name);
    itemPtr->setDesc(desc);
    itemPtr->setActiveMessage(actmess);
    itemPtr->setActiveArea(actar);
    itemPtr->setValue(worth);

    for (const std::shared_ptr<XMLTree>& xmlRule : rules)
    {
        std::shared_ptr<Rule> rule = std::make_shared<Rule>();
        std::istringstream ss(xmlRule->getText());

        // get starting room.
        getline(ss, xstr, ',');
        rule->beginRm = stoi(xstr);
        // get direction from starting room.
        getline(ss, xstr, ',');
        rule->direction = xstr[0];
        // get new ending room for direction.
        getline(ss, xstr, ',');
        rule->destRm = stoi(xstr);

        itemPtr->addRule(rule);
    }

    return itemPtr;
}

//---------------------------------------------------------------------------
/* The makeConsumeItem method is a helper method for the MapV2.makeItem
 * method. Once makeItem has found a <consume> tag, makeConsumeItem handles
 * parsing the internal data of the <consume> tag, returning the new
 * ConsumeItem object.
 * INCOMING DATA: XMLTree* containing all the consume item data.
 * OUTGOING DATA: Pointer to ConsumeItem object that was created.
 */
std::shared_ptr<ConsumeItem> MapV2::makeConsumeItem(std::shared_ptr<XMLTree> consumeItem)
{
    std::shared_ptr<ConsumeItem> itemPtr = std::make_shared<ConsumeItem>();
    std::string xstr;
    std::string name = consumeItem->find("name")->getText();
    std::string desc = consumeItem->find("desc")->getText();
    std::string actmess = consumeItem->find("actmess")->getText();
    int actar = stoi(consumeItem->find("actar")->getText());

    std::vector<std::shared_ptr<XMLTree>> effects = consumeItem->findall("effect");

    std::shared_ptr<XMLTree> value = consumeItem->find("value");
    std::string type = value->find("type")->getText();
    int amount = std::stoi(value->find("amount")->getText());

    Value worth = {type, amount};

    itemPtr->setName(name);
    itemPtr->setDesc(desc);
    itemPtr->setActiveMessage(actmess);
    itemPtr->setActiveArea(actar);
    itemPtr->setValue(worth);

    for (const std::shared_ptr<XMLTree> xmlEffect : effects)
    {
        std::shared_ptr<Effect> effect = std::make_shared<Effect>();
        std::istringstream ss(xmlEffect->getText());

        // get effect's id number.
        getline(ss, xstr, ',');
        effect->effectID = stoi(xstr);
        // get effect's amount number.
        getline(ss, xstr, ',');
        effect->effectAmt = stoi(xstr);

        itemPtr->addEffect(effect);
    }

    return itemPtr;
}

//---------------------------------------------------------------------------
/* The makeGenericNPC method is a helper method for the MapV2.makeNPC method.
 * Once makeNPC has found a <basic> tag, makeGenericNPC handles parsing the
 * internal data of the <basic> tag, returning the new NPC object.
 * INCOMING DATA: XMLTree* containing all the basic NPC data.
 * OUTGOING DATA: Pointer to NPC object that was created.
 */
std::shared_ptr<NPC> MapV2::makeGenericNPC(std::shared_ptr<XMLTree> genericNPC)
{
    std::shared_ptr<XMLTree> name = genericNPC->find("name");
    std::shared_ptr<XMLTree> dialogue = genericNPC->find("dialogue");
    std::shared_ptr<XMLTree> startArea = genericNPC->find("star");

    std::shared_ptr<NPC> npc = std::make_shared<NPC>();

    npc->setName(name->getText());
    npc->setDesc(dialogue->getText());
    npc->setStart(std::stoi(startArea->getText()) - 1);

    return npc;
}

//---------------------------------------------------------------------------
/* The makeShopkeeper method is a helper method for the MapV2.makeNPC method.
 * Once makeNPC has found a <shopkeeper> tag, makeShopkeeper handles parsing the
 * internal data of the <shopkeeper> tag, returning the new shopkeeper object.
 * INCOMING DATA: XMLTree* containing all the shopkeeper data.
 * OUTGOING DATA: Pointer to shopkeeper object that was created.
 */
std::shared_ptr<Shopkeeper> MapV2::makeShopkeeper(std::shared_ptr<XMLTree> shopkeeper)
{
    std::shared_ptr<XMLTree> name = shopkeeper->find("name");
    std::shared_ptr<XMLTree> dialogue = shopkeeper->find("dialogue");
    std::shared_ptr<XMLTree> startArea = shopkeeper->find("star");
    std::shared_ptr<XMLTree> shop = shopkeeper->find("shop");

    std::shared_ptr<Shopkeeper> npc = std::make_shared<Shopkeeper>();

    npc->setName(name->getText());
    npc->setDesc(dialogue->getText());
    npc->setStart(std::stoi(startArea->getText()) - 1);
    ShopkeeperShopIndexHolder helper = {npc, std::stoi(shop->getText()) - 1};
    shopkeeperShopHolder.push_back(helper);

    return npc;
}

//---------------------------------------------------------------------------
/* The makeQuestgiver method is a helper method for the MapV2.makeNPC method.
 * Once makeNPC has found a <questgiver> tag, makeQuestgiver handles parsing the
 * internal data of the <questgiver> tag, returning the new questgiver object.
 * INCOMING DATA: XMLTree* containing all the questgiver data.
 * OUTGOING DATA: Pointer to questgiver object that was created.
 */
std::shared_ptr<Questgiver> MapV2::makeQuestgiver(std::shared_ptr<XMLTree> questgiver)
{
    std::shared_ptr<XMLTree> name = questgiver->find("name");
    std::shared_ptr<XMLTree> dialogue = questgiver->find("dialogue");
    std::shared_ptr<XMLTree> startArea = questgiver->find("star");
    std::shared_ptr<XMLTree> cplDialogue = questgiver->find("cpldialogue");
    std::shared_ptr<XMLTree> currencyRewards = questgiver->find("currencyrewards");
    std::shared_ptr<XMLTree> itemRewards = questgiver->find("itemrewards");
    std::shared_ptr<XMLTree> quest = questgiver->find("quest");

    std::shared_ptr<Questgiver> npc = std::make_shared<Questgiver>();

    npc->setName(name->getText());
    npc->setDesc(dialogue->getText());
    npc->setStart(std::stoi(startArea->getText()) - 1);
    npc->setCompletiondialogue(cplDialogue->getText());

    std::vector<std::shared_ptr<XMLTree>> currencies = currencyRewards->findall("value");

    for (const std::shared_ptr<XMLTree>& value : currencies)
    {
        std::shared_ptr<XMLTree> type = value->find("type");
        std::shared_ptr<XMLTree> amount = value->find("amount");
        Value worth = {type->getText(), std::stoi(amount->getText())};
        npc->addcurrecyReward(worth);
    }

    std::string xstr;
    std::istringstream ss(itemRewards->getText());
    std::vector<int> itemIndexes;
    while (std::getline(ss, xstr, ','))
    {
        itemIndexes.push_back(std::stoi(xstr) - 1);
    }

    npc->setQuest(makeQuest(quest, npc->getName()));

    QuestgiverItemIndexHolder helper = {npc, itemIndexes};
    questgiverItemHolder.push_back(helper);

    questNPCs.push_back(npc);

    return npc;
}

//---------------------------------------------------------------------------
/* The makeQuest method is a helper method for the MapV2.makeQuestgiver method.
 * Once makeQuestgiver has found a <quest> tag, makeQuest handles parsing the
 * internal data of the <quest> tag, returning the new Quest object.
 * INCOMING DATA: XMLTree* containing all the quest data.
 * OUTGOING DATA: Pointer to Quest object that was created.
 */
std::shared_ptr<Quest> MapV2::makeQuest(std::shared_ptr<XMLTree> quest, std::string questGiver)
{
    std::shared_ptr<XMLTree> exploreQuestSearchRes = quest->find("explore");
    std::shared_ptr<XMLTree> fetchQuestSearchRes = quest->find("fetch");
    std::shared_ptr<XMLTree> talkQuestSearchRes = quest->find("talk");

    if (exploreQuestSearchRes != nullptr)
    {
        std::shared_ptr<XMLTree> name = exploreQuestSearchRes->find("name");
        std::shared_ptr<XMLTree> desc = exploreQuestSearchRes->find("desc");
        std::shared_ptr<XMLTree> area = exploreQuestSearchRes->find("area");
        auto areaQuest = std::make_shared<AreaQuest>(
            name->getText(),
            questGiver,
            desc->getText(),
            std::to_string(std::stoi(area->getText()) - 1));

        return areaQuest;
    }
    else if (fetchQuestSearchRes != nullptr)
    {
        std::shared_ptr<XMLTree> name = fetchQuestSearchRes->find("name");
        std::shared_ptr<XMLTree> desc = fetchQuestSearchRes->find("desc");
        std::shared_ptr<XMLTree> item = fetchQuestSearchRes->find("item");
        auto itemQuest = std::make_shared<ItemQuest>(
            name->getText(),
            questGiver,
            desc->getText(),
            "");

        ItemQuestItemIndexHolder helper = {itemQuest, std::stoi(item->getText()) - 1};
        itemQuestItemHolder.push_back(helper);

        return itemQuest;
    }
    else if (talkQuestSearchRes != nullptr)
    {
        std::shared_ptr<XMLTree> name = talkQuestSearchRes->find("name");
        std::shared_ptr<XMLTree> desc = talkQuestSearchRes->find("desc");
        std::shared_ptr<XMLTree> npc = talkQuestSearchRes->find("npc");
        auto talkQuest = std::make_shared<TalkQuest>(
            name->getText(),
            questGiver,
            desc->getText(),
            "");

        TalkQuestNPCIndexHolder helper = {talkQuest, std::stoi(npc->getText()) - 1};
        talkQuestNPCHolder.push_back(helper);

        return talkQuest;
    }
    else
    {
        std::cout << "Invalid Quest type provided." << std::endl;
        std::cout << quest << std::endl;
        return nullptr;
    }
}

//---------------------------------------------------------------------------
/* The linkNPCs method is a helper method for linking all the appropriate
 * NPC data during map initialization.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void MapV2::linkNPCs()
{
    for (const std::shared_ptr<NPC>& npc : NPCs)
    {
        areasVec[npc->getStart()]->info->addNPC(npc);
    }
}

//---------------------------------------------------------------------------
/* The linkShops method is a helper method for linking all the appropriate
 * Shop data during map initialization.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void MapV2::linkShops()
{
    for (const AreaShopIndexHolder& data : areaShopHolder)
    {
        if (data.shopIndex >= 0)
        {
            data.area->info->setShop(shops[data.shopIndex]);
        }
    }

    for (const ShopkeeperShopIndexHolder& data : shopkeeperShopHolder)
    {
        data.shopkeeper->addShop(shops[data.shopIndex]);
    }
}

//---------------------------------------------------------------------------
/* The linkQuestData method is a helper method for linking all the appropriate
 * Quest data during map initilaization.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void MapV2::linkQuestData()
{
    // Set item names for item quests.
    for (const ItemQuestItemIndexHolder& data : itemQuestItemHolder)
    {
        data.itemQuest->setTarget(items[data.itemIndex]->getName());
        items[data.itemIndex]->setQuestItem();
    }

    // Set npc names for talk quests.
    for (const TalkQuestNPCIndexHolder& data : talkQuestNPCHolder)
    {
        data.talkQuest->setTarget(NPCs[data.npcIndex]->getName());
    }

    // Add items to rewards for questgivers (these items will never be removed, so
    // this only needs to be done once as opposed to every reset.)
    for (const QuestgiverItemIndexHolder& data : questgiverItemHolder)
    {
        for (int itemIndex : data.itemIndexes)
        {
            data.questgiver->addItemReward(items[itemIndex]);
        }
    }
}

//---------------------------------------------------------------------------
/* The insertItems method handles populating all the rooms with the items
 * they are supposed to contain.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void MapV2::insertItems()
{
    // Add items to shops
    for (const ShopItemIndexHolder& data : shopItemHolder)
    {
        for (int itemIndex : data.itemIndexes)
        {
            data.shop->addItem(items[itemIndex]);
        }
    }

    // Add items to areas
    for (const AreaItemIndexesHolder& data : areaItemHolder)
    {
        for (int itemIndex : data.itemIndexes)
        {
            data.area->info->items.insertFirst(items[itemIndex]);
        }
    }
}

//---------------------------------------------------------------------------
/* The resetItems method is a helper method that clears all items from every
 * area and repopulates them with their starting items, effectively resetting
 * all items on the map.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void MapV2::resetItems()
{
    for (const std::shared_ptr<areaNode>& area : areasVec)
    {
        area->info->items.initializeList();
    }

    for (const std::shared_ptr<Shop>& shop : shops)
    {
        shop->clearItems();
    }

    insertItems();
}

//---------------------------------------------------------------------------
/* The resetQuests method is a helper method that clears all completion data
 * from all quests, effectively resetting them.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
void MapV2::resetQuests()
{
    for (const std::shared_ptr<Questgiver> npc : questNPCs)
    {
        npc->resetQuest();
    }
}

//---------------------------------------------------------------------------
/* The getItemByName is a helper method used to retrieve an Item object based
 * solely on its name. This method searches the entire map for an Item with
 * the provided name, returning it once it has been found. If there is no
 * item with the given name, then a nullptr is returned instead.
 * INCOMING DATA: string name of item.
 * OUTGOING DATA: Item* item if it was found, nullptr otherwise.
 */
std::shared_ptr<Item> MapV2::getItemByName(std::string itemName) const
{
    for (const std::shared_ptr<Item>& item : items)
    {
        if (item->getName() == itemName)
        {
            return item;
        }
    }
    return nullptr;
}

//---------------------------------------------------------------------------
/* The updateByRule method is a helper method that updates the Area graph
 * based on the provided Rule object.
 * INCOMING DATA: Rule* specifying how to modify the Area graph.
 * OUTGOING DATA: None
 */
void MapV2::updateByRule(const std::shared_ptr<Rule>& rule)
{
    std::shared_ptr<areaNode> startArea = areasVec[rule->beginRm - 1];
    std::shared_ptr<areaNode> endArea = areasVec[rule->destRm - 1];

    switch (rule->direction)
    {
        case 'u':
            startArea->u = endArea;
            break;
        case 'd':
            startArea->d = endArea;
            break;
        case 'l':
            startArea->l = endArea;
            break;
        case 'r':
            startArea->r = endArea;
            break;
        default:
            break;
    }
}

//---------------------------------------------------------------------------
/* The getPlayer method is a getter method for the player object that was
 * created by the makePlayer() method during the map building process.
 * INCOMING DATA: None
 * OUTGOING DATA: Player* created by makePlayer().
 */
std::shared_ptr<Player> MapV2::getPlayer()
{
    return player;
}

//---------------------------------------------------------------------------
/* This method overloads the << operator, allowing MapV2 objects to be printed
 * easier. When MapV2s are printed, they display the complete information about
 * room layouts and data. The primary use of this is for debugging or
 * activating cheats.
 * INCOMING DATA: ostream stream being written too, MapV2 object being printed
 * OUTGOING DATA: ostream that was input for chaining purposes.
 */
std::ostream& operator<<(std::ostream& os, const MapV2& map)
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
        if (map.areasVec[i]->info->getShop() != nullptr)
        {
            os << "Area has shop." << std::endl;
        }
        os << "Connections:" << std::endl;
        os << "\t u: Area #" << map.reverseLookUp(map.areasVec[i]->u) << std::endl;
        os << "\t d: Area #" << map.reverseLookUp(map.areasVec[i]->d) << std::endl;
        os << "\t l: Area #" << map.reverseLookUp(map.areasVec[i]->l) << std::endl;
        os << "\t r: Area #" << map.reverseLookUp(map.areasVec[i]->r) << std::endl;
    }

    os << "******************************************************************" << std::endl;
    os << "CHEATING!!!! ITEM LOCATIONS FOR ALL AREA ITEMS." << std::endl;
    os << "******************************************************************" << std::endl;
    for (int i = 0; i < map.areasVec.size(); i++)
    {
        os << "Items for area " << i << ": " << map.areasVec[i]->info->getDescription() << std::endl;
        map.areasVec[i]->info->items.printNamesMore();
    }

    os << "******************************************************************" << std::endl;
    os << "CHEATING!!! PLAYER INFORMATION." << std::endl;
    os << "******************************************************************" << std::endl;
    os << *(map.player) << std::endl;

    os << "******************************************************************" << std::endl;
    os << "CHEATING!!! SHOP INFORMATION." << std::endl;
    os << "******************************************************************" << std::endl;
    for (auto shop : map.shops)
    {
        os << *shop << std::endl;
    }

    os << "******************************************************************" << std::endl;
    os << "CHEATING!!! NPC INFORMATION." << std::endl;
    os << "******************************************************************" << std::endl;
    for (auto npc : map.NPCs)
    {
        os << *npc << std::endl;
    }
    return os;
}
