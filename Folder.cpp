#include "Folder.h"

Folder::Folder(const char *n) : Item(n)
{
}

Folder::Folder(const Folder &other) : Item(other)
{
    for (int i = 0; i < other.children.getSize(); i++)
    {
        Item *copyChild = other.children[i]->clone();
        copyChild->parent = this;
        children.pushBack(copyChild);
    }
}

Folder::~Folder()
{
    for (int i = 0; i < children.getSize(); i++)
    {
        delete children[i];
    }
}

const Folder &Folder::operator=(const Folder &other)
{
    if (this != &other)
    {
        DynamicArray<Item *> fresh;
        for (int i = 0; i < other.children.getSize(); i++)
        {
            Item *copyChild = other.children[i]->clone();
            copyChild->parent = this;
            fresh.pushBack(copyChild);
        }

        for (int i = 0; i < children.getSize(); i++)
        {
            delete children[i];
        }
        children = fresh;
        Item::operator=(other);
    }
    return *this;
}

void Folder::addChild(Item *child)
{
    if (child == NULL)
    {
        throw FileSystemException("Cannot add null item!");
    }
    if (child == this)
    {
        throw FileSystemException("Cannot add folder inside itself!");
    }
    if (child->parent != NULL)
    {
        throw FileSystemException("Item already belongs to another folder!");
    }
    for (Folder *p = parent; p != NULL; p = p->parent)
    {
        if (p == child)
        {
            throw FileSystemException("Cannot add folder inside its own sub-folder!");
        }
    }
    if (findChild(child->name) != NULL)
    {
        throw DuplicateNameException("Name already exists in folder.");
    }

    child->parent = this;
    children.pushBack(child);
}

Item *Folder::findChild(const char *childName) const
{
    if (childName == NULL)
    {
        return NULL;
    }
    for (int i = 0; i < children.getSize(); i++)
    {
        if (strcmp(children[i]->getName(), childName) == 0)
        {
            return children[i];
        }
    }
    return NULL;
}

Item *Folder::removeChild(const char *childName)
{
    if (childName == NULL)
    {
        throw ItemNotFoundException("Item not found.");
    }
    for (int i = 0; i < children.getSize(); i++)
    {
        if (strcmp(children[i]->getName(), childName) == 0)
        {
            Item *removed = children[i];
            children.removeAt(i);
            removed->parent = NULL;
            return removed;
        }
    }
    throw ItemNotFoundException("Item not found.");
}

void Folder::deleteChild(const char *childName)
{
    Item *target = removeChild(childName);
    delete target;
}

int Folder::getChildCount() const
{
    return children.getSize();
}

Item *Folder::operator[](int index) const
{
    if (index >= 0 && index < children.getSize())
    {
        return children[index];
    }
    return NULL;
}

Folder &Folder::operator+=(Item *child)
{
    addChild(child);
    return *this;
}

int Folder::getTotalSize() const
{
    int total = 0;
    for (int i = 0; i < children.getSize(); i++)
    {
        total += children[i]->getTotalSize();
    }
    return total;
}

void Folder::printDetails(ostream &out) const
{
    out << "[FOLDER] " << name << " | Size: " << getTotalSize()
        << " B | Date: " << createdDate;
}

Item *Folder::clone() const
{
    return new Folder(*this);
}

const char *Folder::getType() const
{
    return "Folder";
}
