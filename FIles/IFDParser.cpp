#include "IFDParser.h"

#include <stdlib.h>

#include <algorithm>
#include <fstream>
#include <ios>
#include <iostream>
#include <map>
#include <stack>

#include "XMLTree.h"

//---------------------------------------------------------------------------
/* This method is the primary factory method for the IFDParser class. It
 * handles parsing the given file into an XMLTree object.
 * INCOMING DATA: string name of .ifd file being interpreted.
 * OUTGOING DATA: XMLTree* resulting tree representation of the file.
 */
std::shared_ptr<XMLTree> IFDParser::parseFile(std::string fileName)
{
    std::string fileData = IFDParser::readFile(fileName);
    std::vector<std::string> tokens = IFDParser::tokenize(fileData);
    std::string token;

    std::stack<std::string> tokenStack;
    std::stack<std::shared_ptr<XMLTree>> currTrees;
    std::stack<int> subTreeIndexes;
    std::string currText = "";

    for (int i = 0; i < tokens.size(); i++)
    {
        token = tokens[i];
        if (token.length() > 1 && token[0] == '<' && token[1] == '/')
        {
            std::string openingTag = tokenStack.top();
            tokenStack.pop();

            if (openingTag != token[0] + token.substr(2, token.length() - 2))
            {
                IFDParser::mismatchedTagError(tokens, openingTag, i);
            }

            int subTreesStartIndex = subTreeIndexes.top();
            subTreeIndexes.pop();

            std::string name = openingTag.substr(1, openingTag.length() - 2);

            std::vector<std::shared_ptr<XMLTree>> children;
            for (int i = currTrees.size(); i > subTreesStartIndex; i--)
            {
                children.push_back(currTrees.top());
                currTrees.pop();
            }
            std::reverse(children.begin(), children.end());

            IFDParser::replaceReservedKeywords(currText);

            currTrees.push(std::make_shared<XMLTree>(name, currText, children));

            currText = "";
        }
        else if (token[0] == '<')
        {
            subTreeIndexes.push(currTrees.size());
            tokenStack.push(token);
        }
        else
        {
            currText = token;
        }
    }

    return currTrees.top();
}

//---------------------------------------------------------------------------
/* The readFile method is a helper method used for reading the contents of
 * the given file into a string without eating any whitespace.
 * INCOMING DATA: string name of .ifd file being interpreted.
 * OUTGOING DATA: string data stored in provided .ifd file.
 */
std::string IFDParser::readFile(std::string fileName)
{
    std::string fileData = "";
    char ch;
    std::ifstream inputFile(fileName);

    if (!inputFile.is_open())
    {
        std::cerr << "Cannot find specified file: " << fileName << std::endl;
        std::exit(-1);
    }

    inputFile >> std::noskipws;

    while (inputFile >> ch)
    {
        fileData += ch;
    }

    return fileData;
}

//---------------------------------------------------------------------------
/* The replaceReservedKeywords method is a helper method used for replacing
 * all reserved keywords from a data block with their xml-approved analogs.
 * INCOMING DATA: string name of .ifd file being interpreted.
 * OUTGOING DATA: string data stored in provided .ifd file.
 */
void IFDParser::replaceReservedKeywords(std::string& data)
{
    const std::map<std::string, std::string> RESERVED_KEYWORDS = {
        {"&", "&amp;"},
        {"<", "&lt;"},
        {">", "&gt;"},
        {"%", "&perc;"}};

    if (data.empty())
    {
        return;
    }

    std::size_t startPos;
    for (const auto& pair : RESERVED_KEYWORDS)
    {
        startPos = 0;
        while ((startPos = data.find(pair.second, startPos)) != std::string::npos)
        {
            data.replace(startPos, pair.second.length(), pair.first);
            startPos += pair.second.length();
        }
    }
}

//---------------------------------------------------------------------------
/* The tokenize method is a helper method used to convert raw file data into
 * a vector of individual tokens based on the pseudo-xml file format
 * specified in the .ifd file format specification.
 * INCOMING DATA: string raw data read from a .ifd file.
 * OUTGOING DATA: resulting vector of strings after tokenization.
 */
std::vector<std::string> IFDParser::tokenize(std::string fileData)
{
    std::vector<std::string> tokens;
    std::string currentToken = "";
    bool skipComment = false;
    bool readingTextBetweenTags = false;
    bool insideTag = false;

    for (const char& ch : fileData)
    {
        if (ch == '%')
        {
            currentToken = "";
            skipComment = true;
        }

        else if (skipComment)
        {
            if (ch == '\n')
            {
                currentToken = "";
                skipComment = false;
            }
        }
        else if (ch == '<')
        {
            if (readingTextBetweenTags)
            {
                tokens.push_back(currentToken);
                readingTextBetweenTags = false;
            }
            insideTag = true;
            currentToken = ch;
        }
        else if (ch == '>')
        {
            currentToken += ch;
            tokens.push_back(currentToken);
            currentToken = "";
            insideTag = false;
        }
        else if (!insideTag)
        {
            if (ch != '\n' && ch != '\t' && ch != ' ')
            {
                readingTextBetweenTags = true;
            }
            currentToken += ch;
        }
        else
        {
            currentToken += ch;
        }
    }
    return tokens;
}

//---------------------------------------------------------------------------
/* The mismatchedTagError method is a helper method used to display the
 * approximate location where a parsing error occured when a .ifd file fails
 * to correctly match all opening and closing tags together.
 * INCOMING DATA: token vector, opening tag that failed to have a closing
 * tag, index into the token vector where this error occurred.
 * OUTGOING DATA: This method never returns when called.
 */
void IFDParser::mismatchedTagError(
    const std::vector<std::string>& tokens,
    const std::string& openingTag,
    const int currIndex)
{
    const int SEARCH_RANGE = 4;
    std::string token = tokens[currIndex];

    std::cerr << "Failed to parse tree due to mismatched tags: ";
    std::cerr << openingTag + " and " + token << std::endl;
    std::cerr << "This error occurred around the tags:" << std::endl;
    std::cerr << "-----------------------------------------------" << std::endl;
    for (int i = -SEARCH_RANGE; i <= SEARCH_RANGE; i++)
    {
        if (currIndex + i >= 0 && currIndex + i < tokens.size())
        {
            std::cerr << tokens[currIndex + i] << std::endl;
        }
    }
    std::cerr << "-----------------------------------------------" << std::endl;
    std::exit(-1);
}
