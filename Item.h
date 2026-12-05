#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <cstring>
#include "DateTime.h"
#include "Exceptions.h"

using namespace std;

class Folder;

class Item
{
    friend ostream &operator<<(ostream &out, const Item &it);
    friend class Folder;
    friend class Explorer;

protected:
    char name[50];
    Folder *parent;
    DateTime createdDate;

private:
    static int totalItems;

public:
    Item(const char *n = "item");
    Item(const Item &other);
    virtual ~Item();

    Item &setName(const char *newName);

    const char *getName() const;
    DateTime getDate() const;
    Folder *getParent() const;

    const Item &operator=(const Item &other);
    bool operator==(const Item &other) const;

    virtual int getTotalSize() const = 0;
    virtual void printDetails(ostream &out) const = 0;
    virtual Item *clone() const = 0;
    virtual const char *getType() const = 0;

    static int getTotalItems();
};

#endif
