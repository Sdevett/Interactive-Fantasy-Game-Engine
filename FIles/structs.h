#ifndef H_structs
#define H_structs

struct Rule
{
    int beginRm;
    char direction;
    int destRm;
};
struct Effect
{
    int effectID;
    int effectAmt;
};

struct Value
{
    std::string currency;
    int amount;
};

#endif
