#include "XMLTree.h"

//---------------------------------------------------------------------------
/* Constructor for the XMLTree class.
 * INCOMING DATA: name and text associated with the node, as well as a vector
 *   of pointers to the child nodes.
 * OUTGOING DATA: None
 */
XMLTree::XMLTree(std::string name, std::string text, std::vector<std::shared_ptr<XMLTree>> subNodes)
{
    this->name = name;
    this->text = text;
    this->subNodes = subNodes;
}

//---------------------------------------------------------------------------
/* Getter method for the name attribute of the node.
 * INCOMING DATA: None
 * OUTGOING DATA: string name of the node.
 */
std::string XMLTree::getName() const
{
    return name;
}

//---------------------------------------------------------------------------
/* Getter method for the text attribute of the node.
 * INCOMING DATA: None
 * OUTGOING DATA: string text stored at the node.
 */
std::string XMLTree::getText() const
{
    return text;
}

//---------------------------------------------------------------------------
/* The find method is a helper method used to get the child node with the
 * given name. If multiple children have that name, it returns the first
 * child encountered. If no child has the given name, a nullptr is returned
 * instead.
 * INCOMING DATA: string name of child being searched for.
 * OUTGOING DATA: XMLTree shared pointer for the child
 */
std::shared_ptr<XMLTree> XMLTree::find(std::string targetName) const
{
    for (const std::shared_ptr<XMLTree>& child : subNodes)
    {
        if (child->name == targetName)
        {
            return child;
        }
    }
    return nullptr;
}

//---------------------------------------------------------------------------
/* The findall method is a helper method used to get all the children nodes
 * whose name matches the given name. This method returns pointers to these
 * children in a vector.
 * INCOMING DATA: string name being looked for.
 * OUTGOING DATA: vector of shared pointers to children with the specified
 * name.
 */
std::vector<std::shared_ptr<XMLTree>> XMLTree::findall(std::string targetName) const
{
    std::vector<std::shared_ptr<XMLTree>> foundNodes;
    for (const std::shared_ptr<XMLTree>& child : subNodes)
    {
        if (child->name == targetName)
        {
            foundNodes.push_back(child);
        }
    }
    return foundNodes;
}

//---------------------------------------------------------------------------
/* The isLeaf method is a helper method for determining if the current
 * XMLTree is a leaf node in the tree.
 * INCOMING DATA: None
 * OUTGOING DATA: bool specifying whether the given tree is a leaf node.
 */
bool XMLTree::isLeaf() const
{
    return subNodes.size() == 0;
}

//---------------------------------------------------------------------------
/* The overloading of the output stream to work with XMLTree objects is
 * primarily used for debugging purposes.
 * INCOMING DATA: ostream being written too, XMLTree being written.
 * OUTGOING DATA: ostream given as input for chaining purposes.
 */
std::ostream& operator<<(std::ostream& os, const XMLTree& tree)
{
    os << "XMLTree(";
    os << "name=\"";
    for (const char& ch : tree.name)
    {
        if (ch == '"' || ch == '\'')
        {
            os << "\\";
        }
        os << ch;
    }
    os << "\"";
    os << ", text=\"";
    for (const char& ch : tree.text)
    {
        if (ch == '"')
        {
            os << "\\";
        }
        os << ch;
    }
    os << "\"";
    os << ", subNodes=[";
    for (int i = 0; i < tree.subNodes.size(); i++)
    {
        os << *(tree.subNodes[i]);
        if (i != tree.subNodes.size() - 1)
        {
            os << ", ";
        }
    }
    os << "])";
    return os;
}
