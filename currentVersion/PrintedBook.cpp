#include "PrintedBook.h"
#include <iostream>

PrintedBook::PrintedBook(std::string t, std::string a, int y, int p)
    : Item(std::move(t), std::move(a), y), pages(p) {}

void PrintedBook::display() const
{
    std::cout << title << " — " << author
              << " (" << year << "), "
              << pages << " pages\n";
}

void PrintedBook::serialize(std::ostream &out) const
{
    out << "P|"
        << title << "|"
        << author << "|"
        << year << "|"
        << pages << "\n";
}

int PrintedBook::getPages() const
{
    return pages;
}
