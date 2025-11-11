#define ERROR 1
#define SUCCESS 0

#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

struct Node
{
    int value;
    Node* prev;
    Node* next;
};

void addElement(Node*& start, Node*& finish, int value, int listType)
{
    Node* newNode = new Node{value, nullptr, nullptr};

    if (start == nullptr)
    {
        start = newNode;
        finish = newNode;

        switch (listType)
        {
            case 3:
            case 4:
                newNode->next = start;
                if (listType == 4)
                {
                    newNode->prev = start;
                }
                break;
        }
        return;
    }

    switch (listType)
    {
        case 1:
            finish->next = newNode;
            finish = newNode;
            break;

        case 2:
            finish->next = newNode;
            newNode->prev = finish;
            finish = newNode;
            break;

        case 3:
            finish->next = newNode;
            newNode->next = start;
            finish = newNode;
            break;

        case 4:
            finish->next = newNode;
            newNode->prev = finish;
            newNode->next = start;
            start->prev = newNode;
            finish = newNode;
            break;
    }
}

void printList(Node* start, int listType)
{
    switch (listType)
    {
        case 1: std::cout << " > "; break;
        case 2: std::cout << " <> "; break;
        case 3: std::cout << " >0 "; break;
        case 4: std::cout << " <>0 "; break;
    }

    if (start == nullptr)
    {
        std::cout << "No elements in this list to print!" << std::endl;
        return;
    }

    Node* current = start;
    do
    {
        std::cout << current->value;
        current = current->next;
        if (current != nullptr && current != start)
        {
            std::cout << " ";
        }
    } while (current != nullptr && current != start);

    std::cout << std::endl;
}

bool checkElementExists(Node* start, int value)
{
    if (start == nullptr) return false;

    Node* current = start;
    do
    {
        if (current->value == value) return true;
        current = current->next;
    } while (current != nullptr && current != start);

    return false;
}

bool locateElement(Node* start, int value, int listType)
{
    if (start == nullptr) return false;

    int position = 0;
    bool found = false;
    Node* current = start;

    std::cout << "Found at positions: ";

    do
    {
        if (current->value == value)
        {
            std::cout << position << " ";
            found = true;
        }
        position++;
        current = current->next;
    } while (current != nullptr && current != start);

    if (!found)
    {
        std::cout << "none";
    }

    std::cout << std::endl;
    return found;
}

bool removeElement(Node*& start, Node*& finish, int value, int listType)
{
    if (start == nullptr) return false;

    Node* current = start;
    Node* toDelete = nullptr;

    switch (listType)
    {
        case 1:
            if (start->value == value)
            {
                toDelete = start;
                start = start->next;
                if (start == nullptr) finish = nullptr;
                delete toDelete;
                return true;
            }

            while (current->next != nullptr)
            {
                if (current->next->value == value)
                {
                    toDelete = current->next;
                    current->next = toDelete->next;
                    if (toDelete == finish) finish = current;
                    delete toDelete;
                    return true;
                }
                current = current->next;
            }
            break;

        case 2:
            if (start->value == value)
            {
                toDelete = start;
                start = start->next;
                if (start != nullptr) start->prev = nullptr;
                else finish = nullptr;
                delete toDelete;
                return true;
            }

            while (current != nullptr)
            {
                if (current->value == value)
                {
                    toDelete = current;
                    if (current->prev != nullptr) current->prev->next = current->next;
                    if (current->next != nullptr) current->next->prev = current->prev;
                    if (current == finish) finish = current->prev;
                    delete toDelete;
                    return true;
                }
                current = current->next;
            }
            break;

        case 3:
            if (start->value == value)
            {
                toDelete = start;
                if (start->next == start)
                {
                    start = nullptr;
                    finish = nullptr;
                }
                else
                {
                    start = start->next;
                    finish->next = start;
                }
                delete toDelete;
                return true;
            }

            while (current->next != start)
            {
                if (current->next->value == value)
                {
                    toDelete = current->next;
                    current->next = toDelete->next;
                    if (toDelete == finish) finish = current;
                    delete toDelete;
                    return true;
                }
                current = current->next;
            }
            break;

        case 4:
            if (start->value == value)
            {
                toDelete = start;
                if (start->next == start)
                {
                    start = nullptr;
                    finish = nullptr;
                }
                else
                {
                    start = start->next;
                    start->prev = finish;
                    finish->next = start;
                }
                delete toDelete;
                return true;
            }

            while (current != nullptr)
            {
                if (current->value == value)
                {
                    toDelete = current;
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                    if (current == finish) finish = current->prev;
                    delete toDelete;
                    return true;
                }
                current = current->next;
                if (current == start) break;
            }
            break;
    }

    return false;
}

bool clearList(Node*& start, Node*& finish)
{
    if (start == nullptr) return false;
    Node* current = start;
    bool isCircular = (start->next == start) || (finish->next == start);
    if (isCircular)
    {
        finish->next = nullptr;
    }
    while (current != nullptr)
    {
        Node* next = current->next;
        delete current;
        current = next;
    }
    start = nullptr;
    finish = nullptr;
    return true;
}

void saveToFile(Node* start, int listType, const std::string& fileName)
{
    if (start == nullptr)
    {
        std::cout << "Cannot save empty list to file!" << std::endl;
        return;
    }

    std::ofstream file(fileName);
    if (!file.is_open())
    {
        std::cout << "File access denied" << std::endl;
        return;
    }

    switch (listType)
    {
        case 1: file << ">" << std::endl; break;
        case 2: file << "<>" << std::endl; break;
        case 3: file << ">0" << std::endl; break;
        case 4: file << "<>0" << std::endl; break;
    }

    Node* current = start;
    do
    {
        file << current->value << std::endl;
        current = current->next;
    } while (current != nullptr && current != start);

    file.close();
    std::cout << "Data successfully written to file!" << std::endl;
}

bool loadFromFile(Node*& start, Node*& finish, const std::string& fileName, int& listType)
{
    if (start != nullptr)
    {
        std::cout << "List must be empty before loading!" << std::endl;
        return false;
    }

    std::ifstream file(fileName);
    if (!file.is_open())
    {
        std::cout << "Cannot open specified file!" << std::endl;
        return false;
    }

    std::string line;
    if (!std::getline(file, line))
    {
        std::cout << "File contains no data!" << std::endl;
        return false;
    }

    switch(line[0])
    {
        case '>':
        {
            if (line == ">") listType = 1;
            else if (line == ">0") listType = 3;
            else
            {
                std::cout << "Unsupported file format!" << std::endl;
                return false;
            }
            break;
        }
        case '<':
        {
            if (line == "<>") listType = 2;
            else if (line == "<>0") listType = 4;
            else
            {
                std::cout << "Unsupported file format!" << std::endl;
                return false;
            }
            break;
        }
        default:
        {
            std::cout << "Unsupported file format!" << std::endl;
            return false;
        }
    }

    while (std::getline(file, line))
    {
        if (line.empty()) continue;

        try
        {
            int value = std::stoi(line);
            addElement(start, finish, value, listType);
        }
        catch (const std::exception& e)
        {
            std::cout << "Data conversion error: " << line << std::endl;
            clearList(start, finish);
            return false;
        }
    }

    file.close();
    return true;
}

void handleAddElement(Node*& start, Node*& finish, int listType)
{
    int value;
    std::cout << "Enter value: ";
    std::cin >> value;
    addElement(start, finish, value, listType);
}

void handleFindElement(Node* start, int listType)
{
    int value;
    std::cout << "Enter search value: ";
    std::cin >> value;
    if (!locateElement(start, value, listType))
    {
        std::cout << "Value not present" << std::endl;
    }
}

void handleRemoveElement(Node*& start, Node*& finish, int value, int listType)
{
    int mode;
    std::cout << "1 - Remove first, 2 - Remove all: ";
    std::cin >> mode;

    switch (mode)
    {
        case 1:
            if (removeElement(start, finish, value, listType))
            {
                std::cout << "Element removed" << std::endl;
            }
            else
            {
                std::cout << "Element not found" << std::endl;
            }
            break;

        case 2:
        {
            bool removed = false;
            while (removeElement(start, finish, value, listType))
            {
                removed = true;
            }
            if (removed)
            {
                std::cout << "All instances removed" << std::endl;
            }
            else
            {
                std::cout << "No elements found" << std::endl;
            }
            break;
        }

        default:
            std::cout << "Invalid selection" << std::endl;
            break;
    }
}

void runMenu(Node*& start, Node*& finish, int& listType)
{
    int choice;
    do
    {
        std::cout << "\n=== PROGRAM Menu ===" << std::endl;
        std::cout << "1. Add element" << std::endl;
        std::cout << "2. Print list" << std::endl;
        std::cout << "3. Find element" << std::endl;
        std::cout << "4. Remove element" << std::endl;
        std::cout << "5. Clear list" << std::endl;
        std::cout << "6. Save to file" << std::endl;
        std::cout << "7. Load from file" << std::endl;
        std::cout << "0. Terminate program" << std::endl;
        std::cout << "Select operation: ";
        std::cin >> choice;

        switch (choice)
        {
            case 1:
                handleAddElement(start, finish, listType);
                break;

            case 2:
                printList(start, listType);
                break;

            case 3:
                handleFindElement(start, listType);
                break;

            case 4:
            {
                int value;
                std::cout << "Enter value to remove: ";
                std::cin >> value;
                handleRemoveElement(start, finish, value, listType);
                break;
            }

            case 5:
                if (clearList(start, finish))
                {
                    std::cout << "List emptied" << std::endl;
                }
                break;

            case 6:
            {
                std::string fileName;
                std::cout << "Enter file name: ";
                std::cin >> fileName;
                saveToFile(start, listType, fileName);
                break;
            }

            case 7:
            {
                std::string fileName;
                std::cout << "Enter file name: ";
                std::cin >> fileName;
                if (loadFromFile(start, finish, fileName, listType))
                {
                    std::cout << "File loaded successfully" << std::endl;
                }
                break;
            }

            case 0:
                std::cout << "Program ended" << std::endl;
                break;

            default:
                std::cout << "Invalid operation" << std::endl;
                break;
        }
    } while (choice != 0);
}

bool initializeListFromArguments(int argc, char* argv[], Node*& start, Node*& finish, int& listType)
{
    if (argc != 6 && argc != 7)
    {
        std::cout << "Incorrect parameter count" << std::endl;
        return false;
    }

    std::string typeFlag = argv[1];
    std::string countFlag = argv[3];
    std::string elementsFlag = argv[5];

    if (typeFlag != "-t" || countFlag != "-c" || elementsFlag != "-e")
    {
        std::cout << "Invalid parameter syntax" << std::endl;
        return false;
    }

    listType = std::stoi(argv[2]);
    if (listType < 1 || listType > 4)
    {
        std::cout << "List type out of range" << std::endl;
        return false;
    }

    int count = std::stoi(argv[4]);

    if (argc == 7)
    {
        std::vector<int> elements;
        std::stringstream ss(argv[6]);
        std::string token;

        while (std::getline(ss, token, ','))
        {
            try
            {
                elements.push_back(std::stoi(token));
            }
            catch (const std::exception& e)
            {
                std::cout << "Invalid element format: " << token << std::endl;
                return false;
            }
        }

        if (elements.size() != count)
        {
            std::cout << "Element count mismatch" << std::endl;
            return false;
        }

        for (int elem : elements)
        {
            addElement(start, finish, elem, listType);
        }
    }
    else if (count != 0)
    {
        std::cout << "Missing elements data" << std::endl;
        return false;
    }

    return true;
}

int main(int argc, char* argv[])
{
    Node* start = nullptr;
    Node* finish = nullptr;
    int listType;

    if (!initializeListFromArguments(argc, argv, start, finish, listType))
    {
        return ERROR;
    }

    runMenu(start, finish, listType);

    if (start != nullptr)
    {
        clearList(start, finish);
    }

    return SUCCESS;
}
