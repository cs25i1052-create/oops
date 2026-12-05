#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <string>
using namespace std;

class FSException
{
protected:
    string message;

public:
    FSException(const string &msg = "File system error") : message(msg)
    {
    }

    virtual ~FSException()
    {
    }

    virtual const char *what() const
    {
        return message.c_str();
    }

    virtual const char *getType() const
    {
        return "FSException";
    }
};

class InvalidDateException : public FSException
{
public:
    InvalidDateException(const string &msg = "Invalid date") : FSException(msg)
    {
    }

    virtual const char *getType() const
    {
        return "InvalidDateException";
    }
};

class IndexOutOfRangeException : public FSException
{
public:
    IndexOutOfRangeException(const string &msg = "Index out of range") : FSException(msg)
    {
    }

    virtual const char *getType() const
    {
        return "IndexOutOfRangeException";
    }
};

class FileSystemException : public FSException
{
public:
    FileSystemException(const string &msg = "File system error") : FSException(msg)
    {
    }

    virtual const char *getType() const
    {
        return "FileSystemException";
    }
};

class DuplicateNameException : public FileSystemException
{
public:
    DuplicateNameException(const string &msg = "Duplicate name") : FileSystemException(msg)
    {
    }

    virtual const char *getType() const
    {
        return "DuplicateNameException";
    }
};

class ItemNotFoundException : public FileSystemException
{
public:
    ItemNotFoundException(const string &msg = "Item not found") : FileSystemException(msg)
    {
    }

    virtual const char *getType() const
    {
        return "ItemNotFoundException";
    }
};

#endif
