#include "File.h"

File::File(const char *n, const char *txt) : Item(n)
{
    if (txt == NULL)
    {
        strcpy(content, "");
    }
    else
    {
        strncpy(content, txt, 199);
        content[199] = '\0';
    }
    version = 1;
}

File::File(const File &other) : Item(other)
{
    strcpy(content, other.content);
    version = other.version;
}

File::~File()
{
}

const File &File::operator=(const File &other)
{
    if (this != &other)
    {
        Item::operator=(other);
        strcpy(content, other.content);
        version = other.version;
    }
    return *this;
}

File &File::setContent(const char *newText)
{
    if (newText == NULL)
    {
        throw FileSystemException("Content cannot be null.");
    }
    strncpy(content, newText, 199);
    content[199] = '\0';
    return *this;
}

const char *File::getContent() const
{
    return content;
}

int File::getVersion() const
{
    return version;
}

File &File::operator++()
{
    ++version;
    return *this;
}

File File::operator++(int)
{
    File temp(*this);
    version++;
    return temp;
}

int File::getTotalSize() const
{
    return (int)strlen(content);
}

void File::printDetails(ostream &out) const
{
    out << "[FILE]   " << name << " | Size: " << getTotalSize()
        << " B | v" << version << " | Date: " << createdDate;
}

Item *File::clone() const
{
    return new File(*this);
}

const char *File::getType() const
{
    return "File";
}

istream &operator>>(istream &in, File &f)
{
    cout << "Enter content: ";
    in >> ws;
    in.getline(f.content, 200);
    if (in.fail())
    {
        in.clear();
        in.ignore(1000, '\n');
    }
    f.version++;
    return in;
}
