#include "Item.h"

Item::Item(std::string t, std::string a, int y)
    : title(std::move(t)), author(std::move(a)), year(y) {}

std::string Item::getTitle() const
{
    return title;
}

std::string Item::getAuthor() const
{
    return author;
}

int Item::getYear() const
{
    return year;
}
