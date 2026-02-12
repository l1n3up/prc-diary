#include "Book.h"

std::string getStars(int r)
{
    int validRating = (r < 0) ? 0 : (r > 5) ? 5
                                            : r;
    return std::string(validRating, '*') + std::string(5 - validRating, ' ');
}

void PrintedBook::display() const
{
    std::cout << " [Book]  " << title << " | " << author << " (" << pages << " pgs.) [" << getStars(rating) << "]" << std::endl;
}

std::string PrintedBook::serialize() const
{
    return "P;" + title + ";" + author + ";" + std::to_string(rating) + ";" + std::to_string(pages);
}

void AudioBook::display() const
{
    std::cout << " [Audio]  " << title << " | " << author << " (" << duration << " hrs.) [" << getStars(rating) << "]" << std::endl;
}

std::string AudioBook::serialize() const
{
    return "A;" + title + ";" + author + ";" + std::to_string(rating) + ";" + std::to_string(duration);
}

ReadingJournal::ReadingJournal() { loadFromFile(); }

ReadingJournal::~ReadingJournal()
{
    saveToFile();
    for (Item *i : items)
        delete i;
}

void ReadingJournal::addItem(Item *i)
{
    items.push_back(i);
    std::cout << "Item added to the journal" << std::endl;
}

void ReadingJournal::showAll() const
{
    std::cout << "\n--- Your readers diary ---" << std::endl;
    if (items.empty())
    {
        std::cout << "Diary is currently empty." << std::endl;
        return;
    }
    for (size_t i = 0; i < items.size(); ++i)
    {
        std::cout << i + 1 << ".";
        items[i]->display();
    }
}

void ReadingJournal::searchByTitle(const std::string &query) const
{
    std::cout << "\nSearch results: \"" << query << "\"" << std::endl;
    bool found = false;
    for (const auto &i : items)
    {
        if (i->getTitle().find(query) != std::string::npos)
        {
            i->display();
            found = true;
        }
    }
    if (!found)
        std::cout << "Nothing has been found." << std::endl;
}

void ReadingJournal::removeItem(int index)
{
    if (index > 0 && index <= (int)items.size())
    {
        delete items[index - 1];
        items.erase(items.begin() + (index - 1));
        std::cout << "Popped." << std::endl;
    }
    else
    {
        std::cout << "Item with this number doesnt exist" << std::endl;
    }
}

void ReadingJournal::sortByRating()
{
    std::sort(items.begin(), items.end(), [](Item *a, Item *b)
              { return a->getRating() > b->getRating(); });
    std::cout << "Seřazeno od nejlepšího hodnocení." << std::endl;
}

void ReadingJournal::saveToFile() const
{
    std::ofstream ofs(filename, std::ios::trunc);
    if (!ofs.is_open())
        return;
    for (const auto &i : items)
        ofs << i->serialize() << "\n";
}

void ReadingJournal::loadFromFile()
{
    std::ifstream ifs(filename);
    if (!ifs.is_open())
        return;
    std::string line;
    while (std::getline(ifs, line))
    {
        if (line.empty())
            continue;
        std::stringstream ss(line);
        std::string type, t, a, r_str, val_str;
        if (std::getline(ss, type, ';') && std::getline(ss, t, ';') &&
            std::getline(ss, a, ';') && std::getline(ss, r_str, ';') &&
            std::getline(ss, val_str, ';'))
        {
            try
            {
                if (type == "P")
                    items.push_back(new PrintedBook(t, a, std::stoi(r_str), std::stoi(val_str)));
                else if (type == "A")
                    items.push_back(new AudioBook(t, a, std::stoi(r_str), std::stod(val_str)));
            }
            catch (...)
            {
                continue;
            }
        }
    }
}