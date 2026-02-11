#include <iostream>
#include <limits>
#include <memory>

#include "ReadingJournal.h"
#include "PrintedBook.h"
#include "AudioBook.h"

int getInt()
{
    int value;
    while (!(std::cin >> value))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Try again: ";
    }
    return value;
}

double getDouble()
{
    double value;
    while (!(std::cin >> value))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Try again: ";
    }
    return value;
}

int main()
{
    ReadingJournal journal;
    journal.loadFromFile("journal.txt");

    int choice = 0;

    while (true)
    {
        std::cout << "\n--- Reading Journal ---\n"
                  << "1. Add Printed Book\n"
                  << "2. Add Audio Book\n"
                  << "3. Show All\n"
                  << "4. Search by Title\n"
                  << "5. Remove by Title\n"
                  << "6. Exit\n"
                  << "Choice: ";

        choice = getInt();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 6)
        {
            journal.saveToFile("journal.txt");
            break;
        }

        if (choice == 1 || choice == 2)
        {
            std::string title, author;
            int year;

            std::cout << "Title: ";
            std::getline(std::cin, title);

            std::cout << "Author: ";
            std::getline(std::cin, author);

            std::cout << "Year: ";
            year = getInt();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (choice == 1)
            {
                std::cout << "Pages: ";
                int pages = getInt();

                journal.addItem(
                    std::make_unique<PrintedBook>(title, author, year, pages));
            }
            else
            {
                std::cout << "Duration (hours): ";
                double duration = getDouble();

                journal.addItem(
                    std::make_unique<AudioBook>(title, author, year, duration));
            }

            std::cout << "Added successfully.\n";
        }
        else if (choice == 3)
        {
            journal.showAll();
        }
        else if (choice == 4)
        {
            std::string query;
            std::cout << "Search title: ";
            std::getline(std::cin, query);
            journal.findByTitle(query);
        }
        else if (choice == 5)
        {
            std::string title;
            std::cout << "Exact title to remove: ";
            std::getline(std::cin, title);
            journal.removeByTitle(title);
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
