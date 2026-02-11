#include "ReadingJournal.h"
#include "PrintedBook.h"
#include "AudioBook.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

void ReadingJournal::addItem(std::unique_ptr<Item> item)
{
    items.push_back(std::move(item));
}

void ReadingJournal::showAll() const
{
    if (items.empty())
    {
        std::cout << "Journal is empty.\n";
        return;
    }

    for (const auto &item : items)
        item->display();
}

void ReadingJournal::findByTitle(const std::string &query) const
{
    bool found = false;

    for (const auto &item : items)
    {
        if (item->getTitle().find(query) != std::string::npos)
        {
            item->display();
            found = true;
        }
    }

    if (!found)
        std::cout << "Nothing found.\n";
}

void ReadingJournal::removeByTitle(const std::string &title)
{
    auto it = std::remove_if(items.begin(), items.end(),
                             [&](const std::unique_ptr<Item> &item)
                             {
                                 return item->getTitle() == title;
                             });

    if (it != items.end())
    {
        items.erase(it, items.end());
        std::cout << "Removed successfully.\n";
    }
    else
    {
        std::cout << "Book not found.\n";
    }
}

void ReadingJournal::saveToFile(const std::string &filename) const
{
    std::ofstream out(filename);

    if (!out)
    {
        std::cerr << "Failed to open file for saving.\n";
        return;
    }

    for (const auto &item : items)
        item->serialize(out);
}

void ReadingJournal::loadFromFile(const std::string &filename)
{
    std::ifstream in(filename);

    if (!in)
        return;

    std::string line;

    while (std::getline(in, line))
    {
        std::stringstream ss(line);
        std::string type, title, author, yearStr, extra;

        std::getline(ss, type, '|');
        std::getline(ss, title, '|');
        std::getline(ss, author, '|');
        std::getline(ss, yearStr, '|');
        std::getline(ss, extra);

        int year = std::stoi(yearStr);

        if (type == "P")
        {
            int pages = std::stoi(extra);
            addItem(std::make_unique<PrintedBook>(title, author, year, pages));
        }
        else if (type == "A")
        {
            double duration = std::stod(extra);
            addItem(std::make_unique<AudioBook>(title, author, year, duration));
        }
    }
}
