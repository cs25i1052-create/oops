#ifndef EXPLORER_H
#define EXPLORER_H

#include "File.h"
#include "Folder.h"

bool compareByName(const Item *a, const Item *b);
bool compareBySize(const Item *a, const Item *b);
bool compareByDate(const Item *a, const Item *b);
bool compareByType(const Item *a, const Item *b);

class Explorer
{
private:
    static const int MAX_SEL = 100;
    static const int VIEW_ROWS = 5;

    static const int MSG_NONE = 0;
    static const int MSG_SUCCESS = 1;
    static const int MSG_ERROR = 2;
    static const int MSG_INFO = 3;

    Folder *root;
    Folder *currentFolder;
    Folder *trashFolder;

    Item *clipboardItems[MAX_SEL];
    int clipboardCount;
    bool isCutOperation;

    Item *selectedItems[MAX_SEL];
    int selectedCount;

    int scrollOffset;
    bool useColors;
    string currentSortLabel;
    string lastMessage;
    int lastMessageType;

    DynamicArray<string> historyText;
    DynamicArray<DateTime> historyTime;

    DateTime getCurrentDateTime() const;

    Folder *asFolder(Item *item) const;
    const Folder *asFolder(const Item *item) const;
    bool isValidName(const string &name) const;
    Item *resolvePath(const string &path) const;
    bool isSelfOrDescendant(const Item *ancestor, const Item *node) const;
    string intToString(int num) const;
    bool isAllDigits(const string &text) const;
    string getUniqueName(const Folder *folder, const string &baseName) const;

    void clearSelection();
    bool isItemSelected(const Item *item) const;
    void addSelection(Item *item);
    void removeSelection(const Item *item);
    Item *getPrimarySelected() const;
    void sanitizeClipboardAndSelection(const Item *deletedTarget);
    void clampScroll();
    void ensureVisible(int oneBasedIndex);

    void setMessage(const string &msg, int type);
    void printLastMessage() const;
    string color(const string &ansiCode) const;
    void printPadded(const string &text, int width) const;
    void printLine(const string &left, const string &fill, const string &right, int width) const;
    string getBreadcrumbPath() const;
    string getPreviewText(const Item *item) const;
    int getVisibleCount() const;
    Item *getVisibleItem(int oneBasedIndex) const;
    void waitForEnter() const;

    void renderDashboard() const;
    void handleSelectCommand(const string &args);
    void handleDashboardCopyOrMove(bool isMove);
    void handleDashboardDelete();
    void handleDashboardTrash();
    void handleDashboardSort();
    void showDashboardHelp() const;

    void printTreeRecursive(const Item *node, string prefix, bool isLast) const;
    void searchRecursive(const Folder *node, const string &target, string currentPath, int &foundCount) const;

public:
    Explorer();
    ~Explorer();

    string getCurrentPath() const;

    bool createFolder(const string &folderName);
    bool createFile(const string &fileName);
    bool createFile(const string &fileName, const string &initialContent);

    bool openFolder(const string &path);
    bool goBack();
    void listCurrentFolder() const;
    void listCurrentFolder(bool showDetails) const;
    void showFullTree() const;
    void searchItem(const string &name);
    bool renameItem(const string &oldName, const string &newName);
    bool copyItem(const string &sourceName, const string &destFolderPath);
    bool moveItem(const string &sourceName, const string &destFolderPath);
    bool deleteItem(const string &name);

    bool copyToClipboard(const string &name);
    bool cutToClipboard(const string &name);
    bool pasteClipboard();

    bool moveToTrash(const string &name);
    void listTrash() const;
    bool restoreFromTrash(const string &name);
    void emptyTrash();

    void editFileContent(const string &fileName);
    void readFileContent(const string &fileName) const;
    void showItemInfo(const string &name) const;
    void showHistory() const;
    void showHelp() const;

    void sortCurrentFolder(bool (*cmp)(const Item *, const Item *), bool descending = false);

    void runAutomatedDemo();
    void startMenu();
    void startShell();
    void startDashboard();
};

#endif