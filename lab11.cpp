#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <clocale>
#include <windows.h>

using namespace std;

char* copyStr(const char* str)
{
    if (!str) return nullptr;
    char* res = new char[strlen(str) + 1];
    strcpy(res, str);
    return res;
}

struct node1
{
    char* value;
    node1* next = nullptr;
    node1(const char* val) : value(copyStr(val)) {}
    ~node1() { delete[] value; }
};

struct list1
{
    node1* head = nullptr;
    int size = 0;

    void AddBegin(const char* value)
    {
        node1* temp = new node1(value);
        temp->next = head;
        head = temp;
        size++;
    }

    void AddEnd(const char* value)
    {
        if (head == nullptr)
        {
            head = new node1(value);
        }
        else
        {
            node1* temp = head;
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = new node1(value);
        }
        size++;
    }

    void addKBegin(int k)
    {
        char buffer[256];
        for (int i = 0; i < k; i++)
        {
            cout << "В начало (" << i + 1 << "/" << k << "): ";
            cin >> buffer;
            AddBegin(buffer);
        }
    }

    void addKEnd(int k)
    {
        char buffer[256];
        for (int i = 0; i < k; i++)
        {
            cout << "В конец (" << i + 1 << "/" << k << "): ";
            cin >> buffer;
            AddEnd(buffer);
        }
    }

    void AddAfterInd(const char* value, int id)
    {
        if (id < 0 || id >= size) return;
        node1* temp = head;
        for (int i = 0; i < id; i++) temp = temp->next;
        node1* newNode = new node1(value);
        newNode->next = temp->next;
        temp->next = newNode;
        size++;
    }

    void AddAfterValue(const char* value, const char* valid)
    {
        node1* temp = head;
        while (temp != nullptr)
        {
            if (strcmp(temp->value, valid) == 0)
            {
                node1* newNode = new node1(value);
                newNode->next = temp->next;
                temp->next = newNode;
                size++;
                return;
            }
            temp = temp->next;
        }
    }

    void AddBeforeValue(const char* value, const char* valid)
    {
        if (head == nullptr) return;
        if (strcmp(head->value, valid) == 0)
        {
            AddBegin(value);
            return;
        }
        node1* temp = head;
        while (temp->next != nullptr)
        {
            if (strcmp(temp->next->value, valid) == 0)
            {
                node1* newNode = new node1(value);
                newNode->next = temp->next;
                temp->next = newNode;
                size++;
                return;
            }
            temp = temp->next;
        }
    }

    void popBeforeValue(const char* valid)
    {
        if (head == nullptr || head->next == nullptr) return;
        if (strcmp(head->next->value, valid) == 0)
        {
            node1* toDelete = head;
            head = head->next;
            delete toDelete;
            size--;
            return;
        }
        node1* temp = head;
        while (temp->next->next != nullptr)
        {
            if (strcmp(temp->next->next->value, valid) == 0)
            {
                node1* toDelete = temp->next;
                temp->next = toDelete->next;
                delete toDelete;
                size--;
                return;
            }
            temp = temp->next;
        }
    }

    void popAfterValue(const char* valid)
    {
        node1* temp = head;
        while (temp != nullptr && temp->next != nullptr)
        {
            if (strcmp(temp->value, valid) == 0)
            {
                node1* toDelete = temp->next;
                temp->next = toDelete->next;
                delete toDelete;
                size--;
                return;
            }
            temp = temp->next;
        }
    }

    void insertionSort()
    {
        if (head == nullptr || head->next == nullptr) return;
        node1* sorted = nullptr;
        node1* current = head;
        while (current != nullptr)
        {
            node1* nextNode = current->next;
            if (sorted == nullptr || strcmp(current->value, sorted->value) < 0)
            {
                current->next = sorted;
                sorted = current;
            }
            else
            {
                node1* temp = sorted;
                while (temp->next != nullptr && strcmp(temp->next->value, current->value) < 0)
                {
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }
            current = nextNode;
        }
        head = sorted;
    }

    void print()
    {
        node1* temp = head;
        while (temp != nullptr)
        {
            cout << temp->value << " -> ";
            temp = temp->next;
        }
        cout << "NULL (size: " << size << ")\n";
    }
};

struct node2
{
    char* value = nullptr;
    node2* next = nullptr;
    node2* previous = nullptr;
    node2(const char* val) : value(copyStr(val)) {}
    ~node2() { delete[] value; }
};

struct list2
{
    node2* head = nullptr;
    int size = 0;

    void AddBegin(const char* value)
    {
        node2* temp = new node2(value);
        if (head != nullptr)
        {
            temp->next = head;
            head->previous = temp;
        }
        head = temp;
        size++;
    }

    void AddEnd(const char* value)
    {
        if (head == nullptr)
        {
            head = new node2(value);
        }
        else
        {
            node2* temp = head;
            while (temp->next != nullptr) temp = temp->next;
            node2* newNode = new node2(value);
            temp->next = newNode;
            newNode->previous = temp;
        }
        size++;
    }

    void addKBegin(int k)
    {
        char buffer[256];
        for (int i = 0; i < k; i++)
        {
            cout << "В начало (" << i + 1 << "/" << k << "): ";
            cin >> buffer;
            AddBegin(buffer);
        }
    }

    void addKEnd(int k)
    {
        char buffer[256];
        for (int i = 0; i < k; i++)
        {
            cout << "В конец (" << i + 1 << "/" << k << "): ";
            cin >> buffer;
            AddEnd(buffer);
        }
    }

    void AddAfterInd(const char* value, int id)
    {
        if (id < 0 || id >= size) return;
        node2* temp = head;
        for (int i = 0; i < id; i++) temp = temp->next;
        node2* newNode = new node2(value);
        newNode->next = temp->next;
        newNode->previous = temp;
        if (temp->next != nullptr) temp->next->previous = newNode;
        temp->next = newNode;
        size++;
    }

    void AddAfterValue(const char* value, const char* valid)
    {
        node2* temp = head;
        while (temp != nullptr)
        {
            if (strcmp(temp->value, valid) == 0)
            {
                node2* newNode = new node2(value);
                newNode->next = temp->next;
                newNode->previous = temp;
                if (temp->next != nullptr) temp->next->previous = newNode;
                temp->next = newNode;
                size++;
                return;
            }
            temp = temp->next;
        }
    }

    void AddBeforeValue(const char* value, const char* valid)
    {
        node2* temp = head;
        while (temp != nullptr)
        {
            if (strcmp(temp->value, valid) == 0)
            {
                if (temp == head)
                {
                    AddBegin(value);
                    return;
                }
                node2* newNode = new node2(value);
                newNode->next = temp;
                newNode->previous = temp->previous;
                temp->previous->next = newNode;
                temp->previous = newNode;
                size++;
                return;
            }
            temp = temp->next;
        }
    }

    void popBeforeValue(const char* valid)
    {
        node2* temp = head;
        while (temp != nullptr)
        {
            if (strcmp(temp->value, valid) == 0)
            {
                if (temp->previous == nullptr) return;
                node2* toDelete = temp->previous;
                if (toDelete == head)
                {
                    head = temp;
                    temp->previous = nullptr;
                }
                else
                {
                    toDelete->previous->next = temp;
                    temp->previous = toDelete->previous;
                }
                delete toDelete;
                size--;
                return;
            }
            temp = temp->next;
        }
    }

    void popAfterValue(const char* valid)
    {
        node2* temp = head;
        while (temp != nullptr)
        {
            if (strcmp(temp->value, valid) == 0)
            {
                if (temp->next == nullptr) return;
                node2* toDelete = temp->next;
                temp->next = toDelete->next;
                if (toDelete->next != nullptr) toDelete->next->previous = temp;
                delete toDelete;
                size--;
                return;
            }
            temp = temp->next;
        }
    }

    void insertionSort()
    {
        if (head == nullptr || head->next == nullptr) return;
        node2* sorted = nullptr;
        node2* current = head;
        while (current != nullptr)
        {
            node2* nextNode = current->next;
            current->previous = nullptr;
            current->next = nullptr;
            if (sorted == nullptr || strcmp(current->value, sorted->value) < 0)
            {
                current->next = sorted;
                if (sorted != nullptr) sorted->previous = current;
                sorted = current;
            }
            else
            {
                node2* temp = sorted;
                while (temp->next != nullptr && strcmp(temp->next->value, current->value) < 0)
                {
                    temp = temp->next;
                }
                current->next = temp->next;
                if (temp->next != nullptr) temp->next->previous = current;
                temp->next = current;
                current->previous = temp;
            }
            current = nextNode;
        }
        head = sorted;
    }

    void print()
    {
        node2* temp = head;
        while (temp != nullptr)
        {
            cout << temp->value << " <-> ";
            temp = temp->next;
        }
        cout << "NULL (size: " << size << ")\n";
    }
};

struct Node
{
    char* value;
    Node* next = nullptr;
    Node(const char* val) : value(copyStr(val)) {}
    ~Node() { delete[] value; }
};

struct Stack
{
    Node* top = nullptr;
    int size = 0;

    bool isEmpty() { return top == nullptr; }

    void push(const char* value)
    {
        Node* newNode = new Node(value);
        newNode->next = top;
        top = newNode;
        size++;
    }

    void pop()
    {
        if (top == nullptr) return;
        Node* toDelete = top;
        top = top->next;
        delete toDelete;
        size--;
    }

    const char* peek()
    {
        if (top == nullptr) return "";
        return top->value;
    }

    void AddBegin(const char* value) { push(value); }

    void AddEnd(const char* value)
    {
        Stack temp;
        while (!isEmpty())
        {
            temp.push(peek());
            pop();
        }
        push(value);
        while (!temp.isEmpty())
        {
            push(temp.peek());
            temp.pop();
        }
    }

    void addKBegin(int k)
    {
        char buffer[256];
        for (int i = 0; i < k; i++)
        {
            cout << "На вершину (" << i + 1 << "/" << k << "): ";
            cin >> buffer;
            AddBegin(buffer);
        }
    }

    void addKEnd(int k)
    {
        char buffer[256];
        for (int i = 0; i < k; i++)
        {
            cout << "На дно (" << i + 1 << "/" << k << "): ";
            cin >> buffer;
            AddEnd(buffer);
        }
    }

    void popBeforeValue(const char* valid)
    {
        Stack temp;
        while (!isEmpty())
        {
            if (strcmp(peek(), valid) == 0)
            {
                if (!temp.isEmpty()) temp.pop();
                break;
            }
            temp.push(peek());
            pop();
        }
        while (!temp.isEmpty())
        {
            push(temp.peek());
            temp.pop();
        }
    }

    void popAfterValue(const char* valid)
    {
        Stack temp;
        while (!isEmpty())
        {
            if (strcmp(peek(), valid) == 0)
            {
                temp.push(peek());
                pop();
                if (!isEmpty()) pop();
                break;
            }
            temp.push(peek());
            pop();
        }
        while (!temp.isEmpty())
        {
            push(temp.peek());
            temp.pop();
        }
    }

    void insertionSort()
    {
        Stack tempStack;
        while (!isEmpty())
        {
            char* curr = copyStr(peek());
            pop();
            while (!tempStack.isEmpty() && strcmp(tempStack.peek(), curr) > 0)
            {
                push(tempStack.peek());
                tempStack.pop();
            }
            tempStack.push(curr);
            delete[] curr;
        }
        while (!tempStack.isEmpty())
        {
            push(tempStack.peek());
            tempStack.pop();
        }
    }

    void print()
    {
        Node* temp = top;
        cout << "TOP -> ";
        while (temp != nullptr)
        {
            cout << temp->value << " -> ";
            temp = temp->next;
        }
        cout << "NULL (size: " << size << ")\n";
    }
};

struct Queue
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

    bool isEmpty() { return head == nullptr; }

    void push(const char* value)
    {
        Node* newNode = new Node(value);
        if (tail == nullptr)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    void pop()
    {
        if (head == nullptr) return;
        Node* toDelete = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete toDelete;
        size--;
    }

    const char* front()
    {
        if (head == nullptr) return "";
        return head->value;
    }

    void AddEnd(const char* value) { push(value); }

    void AddBegin(const char* value)
    {
        int n = size;
        push(value);
        for (int i = 0; i < n; i++)
        {
            push(front());
            pop();
        }
    }

    void addKBegin(int k)
    {
        char buffer[256];
        for (int i = 0; i < k; i++)
        {
            cout << "В начало (" << i + 1 << "/" << k << "): ";
            cin >> buffer;
            AddBegin(buffer);
        }
    }

    void addKEnd(int k)
    {
        char buffer[256];
        for (int i = 0; i < k; i++)
        {
            cout << "В конец (" << i + 1 << "/" << k << "): ";
            cin >> buffer;
            AddEnd(buffer);
        }
    }

    void popBeforeValue(const char* valid)
    {
        if (size <= 1) return;
        int n = size;
        bool deleted = false;
        for (int i = 0; i < n; i++)
        {
            char* curr = copyStr(front());
            pop();
            if (!deleted && i < n - 1 && strcmp(front(), valid) == 0)
            {
                deleted = true;
            }
            else
            {
                push(curr);
            }
            delete[] curr;
        }
    }

    void popAfterValue(const char* valid)
    {
        if (size <= 1) return;
        int n = size;
        bool deleted = false;
        for (int i = 0; i < n; i++)
        {
            bool match = (!deleted && i < n - 1 && strcmp(front(), valid) == 0);
            push(front());
            pop();
            if (match)
            {
                pop();
                i++;
                deleted = true;
            }
        }
    }

    void insertionSort()
    {
        if (size <= 1) return;
        int n = size;
        for (int i = 1; i < n; i++)
        {
            for (int j = 0; j < i; j++)
            {
                push(front());
                pop();
            }
            char* curr = copyStr(front());
            pop();
            for (int j = 0; j < n - 1 - i; j++)
            {
                push(front());
                pop();
            }
            bool inserted = false;
            for (int j = 0; j < i; j++)
            {
                if (!inserted && strcmp(front(), curr) > 0)
                {
                    push(curr);
                    inserted = true;
                }
                push(front());
                pop();
            }
            if (!inserted) push(curr);
            delete[] curr;
            for (int j = 0; j < n - 1 - i; j++)
            {
                push(front());
                pop();
            }
        }
    }

    void print()
    {
        Node* temp = head;
        cout << "HEAD -> ";
        while (temp != nullptr)
        {
            cout << temp->value << " -> ";
            temp = temp->next;
        }
        cout << "TAIL (size: " << size << ")\n";
    }
};

template <typename T>
void runTask(T& container)
{
    int n, k;
    char buffer[256], key[256];

    cout << "Введите начальное количество элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cout << "Элемент " << i + 1 << ": ";
        cin >> buffer;
        container.AddEnd(buffer);
    }
    cout << "\nСформированная структура:\n";
    container.print();

    cout << "\nВведите ключ, вокруг которого нужно удалить элементы: ";
    cin >> key;
    container.popBeforeValue(key);
    container.popAfterValue(key);
    cout << "\nПосле удаления элементов перед и после '" << key << "':\n";
    container.print();

    cout << "\nВведите K (сколько элементов добавить в начало и конец): ";
    cin >> k;
    cout << "--- Добавление в начало ---\n";
    container.addKBegin(k);
    cout << "--- Добавление в конец ---\n";
    container.addKEnd(k);
    cout << "\nПосле добавления K элементов:\n";
    container.print();

    container.insertionSort();
    cout << "\nПосле сортировки методом вставки:\n";
    container.print();
}

int main()
{
    setlocale(LC_ALL,"ru_RU.UTF-8");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int choice;
    cout << "Выберите структуру данных:\n";
    cout << "1. Односвязный список (list1)\n";
    cout << "2. Двусвязный список (list2)\n";
    cout << "3. Стек (Stack)\n";
    cout << "4. Очередь (Queue)\n";
    cout << "Ваш выбор: ";
    cin >> choice;

    cout << "\n";
    switch (choice)
    {
        case 1: {
            list1 l1;
            runTask(l1);
            break;
        }
        case 2: {
            list2 l2;
            runTask(l2);
            break;
        }
        case 3: {
            Stack st;
            runTask(st);
            break;
        }
        case 4: {
            Queue q;
            runTask(q);
            break;
        }
        default:
            cout << "Неверный выбор.\n";
    }

    return 0;
}
