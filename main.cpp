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

    std::cout << "---READING DIARY---" << std::endl;

    while (true)
    {
        std::cout << "\n1. Add printed book"
                  << "\n2. Add an audio book"
                  << "\n3. Display list"
                  << "\n4. Save & exit"
                  << "\nChoice: ";

        if (!(std::cin >> choice))
        {
            std::cout << "Error: Please enter a number from 1 to 4..." << std::endl;
            clearBuffer();
            continue;
        }

        if (choice == 4)
            break;

        if (choice == 1 || choice == 2)
        {
            std::string t, a;
            int r;

            clearBuffer();
            std::cout << "Name: ";
            std::getline(std::cin, t);
            std::cout << "Author: ";
            std::getline(std::cin, a);

            std::cout << "Rate (1-5): ";
            while (!(std::cin >> r))
            {
                std::cout << "Invalid rate. Please enter a number: ";
                clearBuffer();
            }

            if (choice == 1)
            {
                int p;
                std::cout << "Pages count: ";
                while (!(std::cin >> p))
                {
                    std::cout << "Invalid count: ";
                    clearBuffer();
                }
                journal.addItem(new PrintedBook(t, a, r, p));
            }
            else
            {
                double d;
                std::cout << "Duration (hours): ";
                while (!(std::cin >> d))
                {
                    std::cout << "Invalid duration: ";
                    clearBuffer();
                }
                journal.addItem(new AudioBook(t, a, r, d));
            }
        }
        else if (choice == 3)
        {
            journal.showAll();
        }
    }

    std::cout << "Data saved successfully.Exiting..." << std::endl;
    return 0;
}