#ifndef H_IFDParser
#define H_IFDParser

#include <memory>
#include <string>
#include <vector>

class XMLTree;

//---------------------------------------------------------------------------
/* IFDParser
 * This class is a factory class for generating XMLTree structures from a
 * .ifd file.
 * Instances of this class should not be created, as this class contains
 * no instance attributes or methods, only static methods.
 * Public Methods:
 *  XMLTree* parseFile(string)          (static)
 */
class IFDParser
{
   public:
    static std::shared_ptr<XMLTree> parseFile(std::string);

   private:
    static std::string readFile(std::string);
    static void replaceReservedKeywords(std::string&);
    static std::vector<std::string> tokenize(std::string);
    static void mismatchedTagError(const std::vector<std::string>&, const std::string&, const int);
};

#endif
