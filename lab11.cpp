#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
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
~list1() { clear(); }
void clear()
{
while (head != nullptr)
{
node1* toDelete = head;
head = head->next;
delete toDelete;
}
size = 0;
}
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
if (k <= 0) return;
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
if (k <= 0) return;
char buffer[256];
for (int i = 0; i < k; i++)
{
cout << "В конец (" << i + 1 << "/" << k << "): ";
cin >> buffer;
AddEnd(buffer);
}
}
void AddAfterInd(int id, int k = 1)
{
if (id < 0 || id >= size || k <= 0) return;
node1* temp = head;
for (int i = 0; i < id; i++) temp = temp->next;
char s[256];
for (int i = 1; i <= k; i++)
{
cin >> s;
node1* newNode = new node1(s);
newNode->next = temp->next;
temp->next = newNode;
temp = temp->next;
size++;
}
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
void popId(int id, int k = 1)
{
if (id < 0 || id >= size - 1 || k <= 0) return;
node1* temp = head;
for (int i = 0; i < id && temp != nullptr; i++) temp = temp->next;
while (temp != nullptr && temp->next != nullptr && k > 0)
{
node1* toDelete = temp->next;
temp->next = toDelete->next;
delete toDelete;
size--;
k--;
}
}
void insertionSort()
{
if (head == nullptr || head->next == nullptr) return;
node1* sorted = nullptr;
node1* current = head;
int step = 1;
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
cout << "Шаг " << step++ << ": ";
node1* p = sorted;
while (p != nullptr)
{
cout << p->value << " -> ";
p = p->next;
}
cout << "| ";
p = current;
while (p != nullptr)
{
cout << p->value << " -> ";
p = p->next;
}
cout << "NULL\n";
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
~list2() { clear(); }
void clear()
{
while (head != nullptr)
{
node2* toDelete = head;
head = head->next;
delete toDelete;
}
size = 0;
}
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
if (k <= 0) return;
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
if (k <= 0) return;
char buffer[256];
for (int i = 0; i < k; i++)
{
cout << "В конец (" << i + 1 << "/" << k << "): ";
cin >> buffer;
AddEnd(buffer);
}
}
void AddAfterInd(int id, int k = 1)
{
if (id < 0 || id >= size || k <= 0) return;
node2* temp = head;
for (int i = 0; i < id; i++) temp = temp->next;
char s[256];
for (int i = 1; i <= k; i++)
{
cin >> s;
node2* newNode = new node2(s);
newNode->next = temp->next;
newNode->previous = temp;
if (temp->next != nullptr) temp->next->previous = newNode;
temp->next = newNode;
temp = temp->next;
size++;
}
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
void popId(int id, int k = 1)
{
if (id < 0 || id >= size - 1 || k <= 0) return;
node2* temp = head;
for (int i = 0; i < id && temp != nullptr; i++) temp = temp->next;
while (temp != nullptr && temp->next != nullptr && k > 0)
{
node2* toDelete = temp->next;
temp->next = toDelete->next;
if (toDelete->next != nullptr) toDelete->next->previous = temp;
delete toDelete;
size--;
k--;
}
}
void insertionSort()
{
if (head == nullptr || head->next == nullptr) return;
node2* sorted = nullptr;
node2* current = head;
int step = 1;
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
cout << "Шаг " << step++ << ": ";
node2* p = sorted;
while (p != nullptr)
{
cout << p->value << " <-> ";
p = p->next;
}
cout << "| ";
p = current;
while (p != nullptr)
{
cout << p->value << " <-> ";
p = p->next;
}
cout << "NULL\n";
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
~Stack() { clear(); }
void clear()
{
while (!isEmpty()) pop();
size = 0;
}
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
if (k <= 0) return;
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
if (k <= 0) return;
char buffer[256];
for (int i = 0; i < k; i++)
{
cout << "На дно (" << i + 1 << "/" << k << "): ";
cin >> buffer;
AddEnd(buffer);
}
}
void AddAfterInd(int id, int k = 1)
{
if (id < 0 || id >= size || k <= 0) return;
Stack temp;
for (int i = 0; i <= id; i++)
{
temp.push(peek());
pop();
}
char s[256];
for (int i = 0; i < k; i++)
{
cin >> s;
push(s);
}
while (!temp.isEmpty())
{
push(temp.peek());
temp.pop();
}
}
void AddAfterValue(const char* value, const char* valid)
{
Stack temp;
while (!isEmpty())
{
if (strcmp(peek(), valid) == 0)
{
temp.push(peek());
pop();
push(value);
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
void AddBeforeValue(const char* value, const char* valid)
{
Stack temp;
while (!isEmpty())
{
if (strcmp(peek(), valid) == 0)
{
push(value);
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
void popId(int id, int k = 1)
{
if (id < 0 || id >= size - 1 || k <= 0) return;
Stack temp;
for (int i = 0; i <= id; i++)
{
temp.push(peek());
pop();
}
for (int i = 0; i < k && !isEmpty(); i++)
{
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
if (size <= 1) return;
Stack tempStack;
int step = 1;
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
cout << "Шаг " << step++ << " буфер стек: ";
tempStack.print();
cout << "стек:";
print();
}
while (!tempStack.isEmpty())
{
push(tempStack.peek());
tempStack.pop();
}
cout << "Итог: ";
print();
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
~Queue() { clear(); }
void clear()
{
while (!isEmpty()) pop();
size = 0;
}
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
if (k <= 0) return;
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
if (k <= 0) return;
char buffer[256];
for (int i = 0; i < k; i++)
{
cout << "В конец (" << i + 1 << "/" << k << "): ";
cin >> buffer;
AddEnd(buffer);
}
}
void AddAfterInd(int id, int k = 1)
{
if (id < 0 || id >= size || k <= 0) return;
int n = size;
char val[256];
for (int i = 0; i < n; i++)
{
push(front());
pop();
if (i == id)
{
for (int m = 0; m < k; m++)
{
cin >> val;
push(val);
}
}
}
}
void AddAfterValue(const char* value, const char* valid)
{
int n = size;
bool inserted = false;
for (int i = 0; i < n; i++)
{
bool match = (!inserted && strcmp(front(), valid) == 0);
push(front());
pop();
if (match)
{
push(value);
inserted = true;
}
}
}
void AddBeforeValue(const char* value, const char* valid)
{
int n = size;
bool inserted = false;
for (int i = 0; i < n; i++)
{
if (!inserted && strcmp(front(), valid) == 0)
{
push(value);
inserted = true;
}
push(front());
pop();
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
void popId(int id, int k = 1)
{
if (id < 0 || id >= size - 1 || k <= 0) return;
int n = size;
for (int i = 0; i < n; i++)
{
if (i > id && k > 0)
{
pop();
k--;
}
else
{
push(front());
pop();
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
cout << "Шаг " << i << ": ";
print();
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
int main()
{
SetConsoleCP(1251);
SetConsoleOutputCP(1251);
int k, m;
char buffer[256], n[256];
list1 l1;
list2 l2;
Stack st;
Queue qu;
cout << "ОДНОНАПРАВЛЕННЫЙ СПИСОК\n";
cout << "Введите начальное количество элементов: ";
cin >> k;
for (int i = 0; i < k; i++)
{
cout << "Элемент " << i + 1 << ": ";
cin >> buffer;
l1.AddEnd(buffer);
}
cout << "\nИсходная структура:\n";
l1.print();
cout << "\nЭлемент в начало: ";
cin >> buffer;
l1.AddBegin(buffer);
l1.print();
cout << "\nЭлемент в конец: ";
cin >> buffer;
l1.AddEnd(buffer);
l1.print();
cout << "\nДобавить после индекса: ";
cin >> k;
l1.AddAfterInd(k);
l1.print();
cout << "\nВведите ключ, после и перед которым добавить элемент: ";
cin >> buffer;
cout << "\nВведите что добавить после ключа: ";
cin >> n;
l1.AddAfterValue(n, buffer);
cout << "\nВведите что добавить перед ключом: ";
cin >> n;
l1.AddBeforeValue(n, buffer);
l1.print();
cout << "\nДобавить после индекса в к количестве: ";
cin >> k >> m;
l1.AddAfterInd(k, m);
l1.print();
cout << "\nУдалить после индекса в к количестве: ";
cin >> k >> m;
l1.popId(k, m);
l1.print();
cout << "\nСортировка:\n";
l1.insertionSort();
cout << "\nОчистка структуры...\n";
l1.clear();
l1.print();
cout << "Введите начальное количество элементов: ";
cin >> k;
for (int i = 0; i < k; i++)
{
cout << "Элемент " << i + 1 << ": ";
cin >> buffer;
l1.AddEnd(buffer);
}
cout << "\nИсходная структура:\n";
l1.print();
cout << "Сколько удалить из конца: ";
cin >> k;
l1.popId(st.size - 2 - k, k);
cout << "\nВведите ключ после которого добавить элемент: ";
cin >> buffer;
cout << "\nВведите что добавить после ключа: ";
cin >> n;
l1.AddAfterValue(n, buffer);
l1.print();
cout << "ДВУПРАВЛЕННЫЙ СПИСОК\n";
cout << "Введите начальное количество элементов: ";
cin >> k;
for (int i = 0; i < k; i++)
{
cout << "Элемент " << i + 1 << ": ";
cin >> buffer;
l2.AddEnd(buffer);
}
cout << "\nИсходная структура:\n";
l2.print();
cout << "\nЭлемент в начало: ";
cin >> buffer;
l2.AddBegin(buffer);
l2.print();
cout << "\nЭлемент в конец: ";
cin >> buffer;
l2.AddEnd(buffer);
l2.print();
cout << "\nДобавить после индекса";
cin >> k;
l2.AddAfterInd(k);
l2.print();
cout << "\nВведите ключ, после и перед которым добавить элемент: ";
cin >> buffer;
cout << "\nВведите что добавить после ключа: ";
cin >> n;
l2.AddAfterValue(n, buffer);
cout << "\nВведите что добавить перед ключом: ";
cin >> n;
l2.AddBeforeValue(n, buffer);
l2.print();
cout << "\nДобавить после индекса в к количестве: ";
cin >> k >> m;
l2.AddAfterInd(k, m);
l2.print();
cout << "\nУдалить после индекса в к количестве: ";
cin >> k >> m;
l2.popId(k, m);
l2.print();
cout << "\nСортировка:\n";
l2.insertionSort();
cout << "\nОчистка структуры...\n";
l2.clear();
l2.print();
cout << "Введите начальное количество элементов: ";
cin >> k;
for (int i = 0; i < k; i++)
{
cout << "Элемент " << i + 1 << ": ";
cin >> buffer;
l2.AddEnd(buffer);
}
cout << "\nИсходная структура:\n";
l2.print();
cout << "Сколько удалить из конца: ";
cin >> k;
l2.popId(st.size - 2 - k, k);
cout << "\nВведите ключ после которого добавить элемент: ";
cin >> buffer;
cout << "\nВведите что добавить после ключа: ";
cin >> n;
l2.AddAfterValue(n, buffer);
l2.print();
cout << "СТЕК\n";
cout << "Введите начальное количество элементов: ";
cin >> k;
for (int i = 0; i < k; i++)
{
cout << "Элемент " << i + 1 << ": ";
cin >> buffer;
st.AddEnd(buffer);
}
cout << "\nИсходная структура:\n";
st.print();
cout << "\nЭлемент в начало: ";
cin >> buffer;
st.AddBegin(buffer);
st.print();
cout << "\nЭлемент в конец: ";
cin >> buffer;
st.AddEnd(buffer);
st.print();
cout << "\nДобавить после индекса: ";
cin >> k;
st.AddAfterInd(k);
st.print();
cout << "\nВведите ключ, после и перед которым добавить элемент: ";
cin >> buffer;
cout << "\nВведите что добавить после ключа: ";
cin >> n;
st.AddAfterValue(n, buffer);
cout << "\nВведите что добавить перед ключом: ";
cin >> n;
st.AddBeforeValue(n, buffer);
st.print();
cout << "\nДобавить после индекса в к количестве: ";
cin >> k >> m;
st.AddAfterInd(k, m);
st.print();
cout << "\nУдалить после индекса в к количестве: ";
cin >> k >> m;
st.popId(k, m);
st.print();
cout << "\nСортировка:\n";
st.insertionSort();
cout << "\nОчистка структуры...\n";
st.clear();
st.print();
cout << "Введите начальное количество элементов: ";
cin >> k;
for (int i = 0; i < k; i++)
{
cout << "Элемент " << i + 1 << ": ";
cin >> buffer;
st.AddEnd(buffer);
}
cout << "\nИсходная структура:\n";
st.print();
cout << "Сколько удалить из конца: ";
cin >> k;
st.popId(st.size - 2-k, k);
cout << "\nВведите ключ после которого добавить элемент: ";
cin >> buffer;
cout << "\nВведите что добавить после ключа: ";
cin >> n;
st.AddAfterValue(n, buffer);
st.print();
cout << "ОЧЕРЕДЬ\n";
cout << "Введите начальное количество элементов: ";
cin >> k;
for (int i = 0; i < k; i++)
{
cout << "Элемент " << i + 1 << ": ";
cin >> buffer;
qu.AddEnd(buffer);
}
cout << "\nИсходная структура:\n";
qu.print();
cout << "\nЭлемент в начало: ";
cin >> buffer;
qu.AddBegin(buffer);
qu.print();
cout << "\nЭлемент в конец: ";
cin >> buffer;
qu.AddEnd(buffer);
qu.print();
cout << "\nДобавить после индекса";
cin >> k;
qu.AddAfterInd(k);
qu.print();
cout << "\nВведите ключ, после и перед которым добавить элемент: ";
cin >> buffer;
cout << "\nВведите что добавить после ключа: ";
cin >> n;
qu.AddAfterValue(n, buffer);
cout << "\nВведите что добавить перед ключом: ";
cin >> n;
qu.AddBeforeValue(n, buffer);
qu.print();
cout << "\nДобавить после индекса в к количестве: ";
cin >> k >> m;
qu.AddAfterInd(k, m);
qu.print();
cout << "\nУдалить после индекса в к количестве: ";
cin >> k >> m;
qu.popId(k, m);
qu.print();
cout << "\nСортировка:\n";
qu.insertionSort();
cout << "\nОчистка структуры...\n";
qu.clear();
qu.print();
cout << "Введите начальное количество элементов: ";
cin >> k;
for (int i = 0; i < k; i++)
{
cout << "Элемент " << i + 1 << ": ";
cin >> buffer;
qu.AddEnd(buffer);
}
cout << "\nИсходная структура:\n";
qu.print();
cout << "Сколько удалить из конца: ";
cin >> k;
qu.popId(st.size - 2 - k, k);
cout << "\nВведите ключ после которого добавить элемент: ";
cin >> buffer;
cout << "\nВведите что добавить после ключа: ";
cin >> n;
qu.AddAfterValue(n, buffer);
qu.print();
return 0;
}
