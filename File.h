#ifndef FILE_H
#define FILE_H

#include "Item.h"

class File : public Item
{
    friend class Explorer;
    friend istream &operator>>(istream &in, File &f);

private:
    char content[200];
    int version;

public:
    File(const char *n = "newfile", const char *txt = "");
    File(const File &other);
    virtual ~File();

    const File &operator=(const File &other);

    File &setContent(const char *newText);
    const char *getContent() const;
    int getVersion() const;

    File &operator++();
    File operator++(int);

    virtual int getTotalSize() const;
    virtual void printDetails(ostream &out) const;
    virtual Item *clone() const;
    virtual const char *getType() const;
};

#endif
