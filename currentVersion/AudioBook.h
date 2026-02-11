#ifndef AUDIOBOOK_H
#define AUDIOBOOK_H

#include "Item.h"

class AudioBook : public Item
{
private:
    double duration;

public:
    AudioBook(std::string t, std::string a, int y, double d);

    void display() const override;
    void serialize(std::ostream &out) const override;

    double getDuration() const;
};

#endif
