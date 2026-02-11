#ifndef PRINTEDBOOK_H
#define PRINTEDBOOK_H

#include "Item.h"

class PrintedBook : public Item
{
private:
    int pages;

public:
    PrintedBook(std::string t, std::string a, int y, int p);

    void display() const override;
    void serialize(std::ostream &out) const override;

    int getPages() const;
};

#endif
