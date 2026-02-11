#ifndef READINGJOURNAL_H
#define READINGJOURNAL_H

#include <vector>
#include <memory>
#include <string>
#include "Item.h"

class ReadingJournal
{
private:
    std::vector<std::unique_ptr<Item>> items;

public:
    void addItem(std::unique_ptr<Item> item);
    void showAll() const;
    void findByTitle(const std::string &query) const;
    void removeByTitle(const std::string &title);

    void saveToFile(const std::string &filename) const;
    void loadFromFile(const std::string &filename);
};

#endif
