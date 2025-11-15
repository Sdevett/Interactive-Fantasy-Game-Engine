#ifndef H_XMLTree
#define H_XMLTree

#include <iostream>
#include <memory>
#include <vector>

//---------------------------------------------------------------------------
/* XMLTree
 * The XMLTree class is a tree-based container used to store the results of
 * a parsed .ifd file.
 * Each node in the tree consists of a string name, a string text, and
 * a list of child nodes. Typically, leaf nodes are the only ones containing
 * text. This class contains additional methods for finding children nodes
 * based on their name.
 * Public Methods:
 *  XMLTree(string, string, vector<shared_ptr<XMLTree>>)
 *  string getName()
 *  string getText()
 *  shared_prt<XMLTree> find(string)
 *  vector<shared_ptr<XMLTree>> findall(string)
 */
class XMLTree
{
   public:
    XMLTree(std::string, std::string, std::vector<std::shared_ptr<XMLTree>>);
    std::string getName() const;
    std::string getText() const;

    std::shared_ptr<XMLTree> find(std::string) const;
    std::vector<std::shared_ptr<XMLTree>> findall(std::string) const;

    bool isLeaf() const;

    friend std::ostream& operator<<(std::ostream&, const XMLTree&);

   private:
    std::string name;
    std::string text;
    std::vector<std::shared_ptr<XMLTree>> subNodes;
};

#endif
