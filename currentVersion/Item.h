#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <ostream>

class Item
{
protected:
    std::string title;
    std::string author;
    int year;

public:
    Item(std::string t, std::string a, int y);
    virtual ~Item() = default;

    virtual void display() const = 0;
    virtual void serialize(std::ostream &out) const = 0;

    std::string getTitle() const;
    std::string getAuthor() const;
    int getYear() const;
};

#endif
