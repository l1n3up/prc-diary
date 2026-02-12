#include "Book.h"
#include <limits>

void clearBuffer()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main()
{
    ReadingJournal journal;
    int choice;

    while (true)
    {
        std::cout << "\n--- Diary actions ---"
                  << "\n1. Add a printe book"
                  << "\n2. Add an audiobook"
                  << "\n3. Show all"
                  << "\n4. Search by name"
                  << "\n5. Delete item"
                  << "\n6. Sort by rating"
                  << "\n7. Save and exit"
                  << "\nChoice: ";

        if (!(std::cin >> choice))
        {
            std::cout << "Enter a number:" << std::endl;
            clearBuffer();
            continue;
        }

        if (choice == 7)
            break;

        switch (choice)
        {
        case 1:
        case 2:
        {
            std::string t, a;
            int r;
            clearBuffer();
            std::cout << "Name: ";
            std::getline(std::cin, t);
            std::cout << "Author: ";
            std::getline(std::cin, a);
            std::cout << "Rating (1-5): ";
            std::cin >> r;

            if (choice == 1)
            {
                int p;
                std::cout << "Page count: ";
                std::cin >> p;
                journal.addItem(new PrintedBook(t, a, r, p));
            }
            else
            {
                double d;
                std::cout << "Duration: ";
                std::cin >> d;
                journal.addItem(new AudioBook(t, a, r, d));
            }
            break;
        }
        case 3:
            journal.showAll();
            break;
        case 4:
        {
            clearBuffer();
            std::string q;
            std::cout << "Search text: ";
            std::getline(std::cin, q);
            journal.searchByTitle(q);
            break;
        }
        case 5:
        {
            int idx;
            std::cout << "Number of deletable item: ";
            std::cin >> idx;
            journal.removeItem(idx);
            break;
        }
        case 6:
            journal.sortByRating();
            journal.showAll();
            break;
        default:
            std::cout << "Method not allowed." << std::endl;
        }
    }

    std::cout << "Exiting the app..." << std::endl;
    return 0;
}