#ifndef FOLDER_H
#define FOLDER_H

#include "Item.h"
#include "DynamicArray.h"

class Folder : public Item
{
    friend class Explorer;

private:
    DynamicArray<Item *> children;

public:
    Folder(const char *n = "folder");
    Folder(const Folder &other);
    virtual ~Folder();

    const Folder &operator=(const Folder &other);

    void addChild(Item *child);
    Item *findChild(const char *childName) const;
    Item *removeChild(const char *childName);
    void deleteChild(const char *childName);

    int getChildCount() const;
    Item *operator[](int index) const;
    Folder &operator+=(Item *child);

    virtual int getTotalSize() const;
    virtual void printDetails(ostream &out) const;
    virtual Item *clone() const;
    virtual const char *getType() const;
};

#endif
