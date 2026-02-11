#include "AudioBook.h"
#include <iostream>

AudioBook::AudioBook(std::string t, std::string a, int y, double d)
    : Item(std::move(t), std::move(a), y), duration(d) {}

void AudioBook::display() const
{
    std::cout << title << " — " << author
              << " (" << year << "), "
              << duration << " hours\n";
}

void AudioBook::serialize(std::ostream &out) const
{
    out << "A|"
        << title << "|"
        << author << "|"
        << year << "|"
        << duration << "\n";
}

double AudioBook::getDuration() const
{
    return duration;
}
