#ifndef ITEM_H
#define ITEM_H

#include <string>

struct Item
{
    Item(std::string s, int nb)
    {
        Nom = s;
        NbElement = nb;
    }

    std::string Nom;
    int NbElement;
};

#endif //ITEM_H