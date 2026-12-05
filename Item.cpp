#include <iostream>
#include <cstring>
#include <ctime>
#include "Item.h"
#include "Folder.h"

using namespace std;

int Item::totalItems = 0;

Item::Item(const char *n)
{
    if (n == NULL)
    {
        n = "unnamed";
    }
    strncpy(name, n, 49);
    name[49] = '\0';

    time_t now = time(NULL);
    tm *t = localtime(&now);
    createdDate.setDateTime(t->tm_mon + 1, t->tm_mday, t->tm_year + 1900, t->tm_hour, t->tm_min);

    parent = NULL;
    totalItems++;
}

Item::Item(const Item &other) : createdDate(other.createdDate)
{
    strcpy(name, other.name);
    parent = NULL;
    totalItems++;
}

Item::~Item()
{
    totalItems--;
}

Item &Item::setName(const char *newName)
{
    if (newName == NULL || newName[0] == '\0')
    {
        throw FileSystemException("Invalid item name.");
    }
    if (parent != NULL)
    {
        Item *same = parent->findChild(newName);
        if (same != NULL && same != this)
        {
            throw DuplicateNameException("Name already exists in folder.");
        }
    }
    strncpy(name, newName, 49);
    name[49] = '\0';
    return *this;
}

const char *Item::getName() const
{
    return name;
}

DateTime Item::getDate() const
{
    return createdDate;
}

Folder *Item::getParent() const
{
    return parent;
}

const Item &Item::operator=(const Item &other)
{
    if (this != &other)
    {
        strcpy(name, other.name);
        createdDate = other.createdDate;
    }
    return *this;
}

bool Item::operator==(const Item &other) const
{
    return (strcmp(name, other.name) == 0 && strcmp(getType(), other.getType()) == 0 && getTotalSize() == other.getTotalSize());
}

int Item::getTotalItems()
{
    return totalItems;
}

ostream &operator<<(ostream &out, const Item &it)
{
    it.printDetails(out);
    return out;
}
