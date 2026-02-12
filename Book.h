#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

class Item
{
protected:
    std::string title;
    std::string author;
    int rating;

public:
    Item(std::string t, std::string a, int r) : title(t), author(a), rating(r) {}
    virtual ~Item() {}

    virtual void display() const = 0;
    virtual std::string serialize() const = 0;

    std::string getTitle() const { return title; }
    int getRating() const { return rating; }
};

class PrintedBook : public Item
{
private:
    int pages;

public:
    PrintedBook(std::string t, std::string a, int r, int p) : Item(t, a, r), pages(p) {}
    void display() const override;
    std::string serialize() const override;
};

class AudioBook : public Item
{
private:
    double duration;

public:
    AudioBook(std::string t, std::string a, int r, double d) : Item(t, a, r), duration(d) {}
    void display() const override;
    std::string serialize() const override;
};

class ReadingJournal
{
private:
    std::vector<Item *> items;
    const std::string filename = "journal.txt";

public:
    ReadingJournal();
    ~ReadingJournal();

    void addItem(Item *i);
    void showAll() const;
    void saveToFile() const;
    void loadFromFile();

    void searchByTitle(const std::string &query) const;
    void removeItem(int index);
    void sortByRating();
};

#endif