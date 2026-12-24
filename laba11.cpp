#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Node1 {
    int key;
    Node1 *next;
};

struct Node2 {
    int key;
    Node2 *next;
    Node2 *prev;
};

Node1* create1(int n) {
    Node1 *first = NULL;
    for (int i = 0; i < n; i++) {
        Node1 *p = new Node1;
        p->key = rand() % 20;
        p->next = first;
        first = p;
    }
    return first;
}

Node2* create2(int n) {
    Node2 *first = NULL;
    for (int i = 0; i < n; i++) {
        Node2 *p = new Node2;
        p->key = rand() % 20;
        p->next = first;
        p->prev = NULL;
        if (first != NULL) {
            first->prev = p;
        }
        first = p;
    }
    return first;
}

void print1(Node1 *first) {
    if (first == NULL) {
        cout << "Spisok pustoi" << endl;
        return;
    }
    Node1 *p = first;
    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void print2(Node2 *first) {
    if (first == NULL) {
        cout << "Spisok pustoi" << endl;
        return;
    }
    Node2 *p = first;
    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

Node1* add1_begin(Node1 *first, int val) {
    Node1 *p = new Node1;
    p->key = val;
    p->next = first;
    return p;
}

Node1* add1_end(Node1 *first, int val) {
    Node1 *p = new Node1;
    p->key = val;
    p->next = NULL;
    if (first == NULL) return p;
    Node1 *q = first;
    while (q->next != NULL) q = q->next;
    q->next = p;
    return first;
}

Node1* add1_index(Node1 *first, int idx, int val) {
    if (idx <= 0) return add1_begin(first, val);
    Node1 *q = first;
    int i = 0;
    while (q != NULL && i < idx - 1) {
        q = q->next;
        i++;
    }
    if (q == NULL) return add1_end(first, val);
    Node1 *p = new Node1;
    p->key = val;
    p->next = q->next;
    q->next = p;
    return first;
}

Node2* add2_begin(Node2 *first, int val) {
    Node2 *p = new Node2;
    p->key = val;
    p->next = first;
    p->prev = NULL;
    if (first != NULL) first->prev = p;
    return p;
}

Node2* add2_end(Node2 *first, int val) {
    Node2 *p = new Node2;
    p->key = val;
    p->next = NULL;
    p->prev = NULL;
    if (first == NULL) return p;
    Node2 *q = first;
    while (q->next != NULL) q = q->next;
    q->next = p;
    p->prev = q;
    return first;
}

Node2* add2_index(Node2 *first, int idx, int val) {
    if (idx <= 0) return add2_begin(first, val);
    Node2 *q = first;
    int i = 0;
    while (q != NULL && i < idx - 1) {
        q = q->next;
        i++;
    }
    if (q == NULL) return add2_end(first, val);
    Node2 *p = new Node2;
    p->key = val;
    p->next = q->next;
    p->prev = q;
    if (q->next != NULL) q->next->prev = p;
    q->next = p;
    return first;
}

Node1* add1_before(Node1 *first, int num, int val) {
    Node1 *q = first;
    int pos = 0;
    while (q != NULL && pos < num - 1) {
        q = q->next;
        pos++;
    }
    if (q == NULL) return add1_end(first, val);
    if (q == first) return add1_begin(first, val);
    Node1 *r = first;
    while (r->next != q) r = r->next;
    Node1 *p = new Node1;
    p->key = val;
    p->next = q;
    r->next = p;
    return first;
}

Node1* add1_after(Node1 *first, int num, int val) {
    Node1 *q = first;
    int pos = 0;
    while (q != NULL && pos < num - 1) {
        q = q->next;
        pos++;
    }
    if (q == NULL) return add1_end(first, val);
    Node1 *p = new Node1;
    p->key = val;
    p->next = q->next;
    q->next = p;
    return first;
}

Node2* add2_before(Node2 *first, int num, int val) {
    Node2 *q = first;
    int pos = 0;
    while (q != NULL && pos < num - 1) {
        q = q->next;
        pos++;
    }
    if (q == NULL) return add2_end(first, val);
    if (q == first) return add2_begin(first, val);
    Node2 *p = new Node2;
    p->key = val;
    p->next = q;
    p->prev = q->prev;
    q->prev->next = p;
    q->prev = p;
    return first;
}

Node2* add2_after(Node2 *first, int num, int val) {
    Node2 *q = first;
    int pos = 0;
    while (q != NULL && pos < num - 1) {
        q = q->next;
        pos++;
    }
    if (q == NULL) return add2_end(first, val);
    Node2 *p = new Node2;
    p->key = val;
    p->next = q->next;
    p->prev = q;
    if (q->next != NULL) q->next->prev = p;
    q->next = p;
    return first;
}

Node1* del_range1(Node1 *first, int idx, int k) {
    for (int j = 0; j < k; j++) {
        if (first == NULL) break;
        if (idx == 0) {
            Node1 *r = first;
            first = first->next;
            delete r;
            continue;
        }
        Node1 *q = first;
        int i = 0;
        while (q != NULL && i < idx - 1) {
            q = q->next;
            i++;
        }
        if (q == NULL || q->next == NULL) break;
        Node1 *r = q->next;
        q->next = r->next;
        delete r;
    }
    return first;
}

Node2* del_range2(Node2 *first, int idx, int k) {
    for (int j = 0; j < k; j++) {
        if (first == NULL) break;
        if (idx == 0) {
            Node2 *r = first;
            first = first->next;
            if (first != NULL) first->prev = NULL;
            delete r;
            continue;
        }
        Node2 *q = first;
        int i = 0;
        while (q != NULL && i < idx - 1) {
            q = q->next;
            i++;
        }
        if (q == NULL || q->next == NULL) break;
        Node2 *r = q->next;
        q->next = r->next;
        if (r->next != NULL) r->next->prev = q;
        delete r;
    }
    return first;
}

Node1* add_range1(Node1 *first, int idx, int k) {
    for (int j = 0; j < k; j++) {
        first = add1_index(first, idx + j, rand() % 20);
    }
    return first;
}

Node2* add_range2(Node2 *first, int idx, int k) {
    for (int j = 0; j < k; j++) {
        first = add2_index(first, idx + j, rand() % 20);
    }
    return first;
}

Node1* sort1(Node1 *first) {
    if (first == NULL) return NULL;
    cout << "Sortirovka odnonapravlennogo spiska:" << endl;
    Node1 *sorted = NULL;
    Node1 *p = first;
    int step = 1;
    while (p != NULL) {
        cout << "Shag " << step << ": berem element " << p->key << endl;
        cout << "Tekushii otsortirovannyi: ";
        print1(sorted);
        Node1 *next = p->next;
        if (sorted == NULL || p->key <= sorted->key) {
            p->next = sorted;
            sorted = p;
        } else {
            Node1 *q = sorted;
            while (q->next != NULL && q->next->key < p->key) q = q->next;
            p->next = q->next;
            q->next = p;
        }
        cout << "Posle vstavki: ";
        print1(sorted);
        cout << endl;
        p = next;
        step++;
    }
    return sorted;
}

Node2* sort2(Node2 *first) {
    if (first == NULL) return NULL;
    cout << "Sortirovka dvunapravlennogo spiska:" << endl;
    Node2 *sorted = NULL;
    Node2 *p = first;
    int step = 1;
    while (p != NULL) {
        cout << "Shag " << step << ": berem element " << p->key << endl;
        cout << "Tekushii otsortirovannyi: ";
        print2(sorted);
        Node2 *next = p->next;
        if (sorted == NULL || p->key <= sorted->key) {
            p->next = sorted;
            p->prev = NULL;
            if (sorted != NULL) sorted->prev = p;
            sorted = p;
        } else {
            Node2 *q = sorted;
            while (q->next != NULL && q->next->key < p->key) q = q->next;
            p->next = q->next;
            p->prev = q;
            if (q->next != NULL) q->next->prev = p;
            q->next = p;
        }
        cout << "Posle vstavki: ";
        print2(sorted);
        cout << endl;
        p = next;
        step++;
    }
    return sorted;
}

void destroy1(Node1 *first) {
    while (first != NULL) {
        Node1 *p = first;
        first = first->next;
        delete p;
    }
}

void destroy2(Node2 *first) {
    while (first != NULL) {
        Node2 *p = first;
        first = first->next;
        delete p;
    }
}

int main() {
    srand(time(0));

    Node1 *s1 = create1(5);
    Node2 *s2 = create2(5);

    cout << "Ishodnyi odnonapravlennyi:" << endl;
    print1(s1);
    cout << "Ishodnyi dvunapravlennyi:" << endl;
    print2(s2);

    s1 = add1_begin(s1, 99);
    s1 = add1_end(s1, 88);
    s1 = add1_index(s1, 2, 77);
    s2 = add2_begin(s2, 99);
    s2 = add2_end(s2, 88);
    s2 = add2_index(s2, 2, 77);

    cout << "Posle dobavleniya:" << endl;
    print1(s1);
    print2(s2);

    s1 = add1_before(s1, 3, 66);
    s1 = add1_after(s1, 3, 55);
    s2 = add2_before(s2, 3, 66);
    s2 = add2_after(s2, 3, 55);

    cout << "Posle dobavleniya pered i posle 3-go:" << endl;
    print1(s1);
    print2(s2);

    s1 = del_range1(s1, 2, 2);
    s2 = del_range2(s2, 2, 2);
    cout << "Posle udaleniya 2 elementov s indeksa 2:" << endl;
    print1(s1);
    print2(s2);

    s1 = add_range1(s1, 1, 2);
    s2 = add_range2(s2, 1, 2);
    cout << "Posle dobavleniya 2 elementov s indeksa 1:" << endl;
    print1(s1);
    print2(s2);

    s1 = sort1(s1);
    s2 = sort2(s2);
    cout << "Posle sortirovki:" << endl;
    print1(s1);
    print2(s2);

    destroy1(s1);
    destroy2(s2);
    cout << "Posle udaleniya spiskov:" << endl;
    print1(NULL);
    print2(NULL);

    return 0;
}
