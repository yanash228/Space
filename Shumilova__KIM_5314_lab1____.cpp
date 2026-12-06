#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

const int M = 10;
inline int  f(char c) { return c - '0'; }
inline char g(int i) { return '0' + i; }

// ============================================================
// 1. Set as a character array
// ============================================================
struct Arr {
    char d[M + 1]; int n;
    void set(const char* s) {
        n = 0;
        for (int i = 0; s[i]; ++i) {
            bool u = false;
            for (int j = 0; j < n; ++j)
                if (d[j] == s[i]) { u = true; break; }
            if (!u) d[n++] = s[i];
        }
        d[n] = 0;
    }
    bool has(char c) const {
        for (int i = 0; i < n; ++i)
            if (d[i] == c) return true;
        return false;
    }
    void get(char* o) const {
        for (int i = 0; i < n; ++i) o[i] = d[i];
        o[n] = 0;
    }
};

// ============================================================
// 2. Set as a singly linked list
// ============================================================
struct Node {
    char e; Node* nx;
    Node(char c, Node* p = 0) : e(c), nx(p) {}
    ~Node() { delete nx; }
};
struct Lst {
    Node* h;
    Lst() : h(0) {}
    ~Lst() { delete h; }
    void clear() { delete h; h = 0; }
    void set(const char* s) {
        clear();
        Node** t = &h;
        for (int i = 0; s[i]; ++i) {
            bool u = false;
            for (Node* p = h; p; p = p->nx)
                if (p->e == s[i]) { u = true; break; }
            if (!u) { *t = new Node(s[i]); t = &((*t)->nx); }
        }
    }
    bool has(char c) const {
        for (Node* p = h; p; p = p->nx)
            if (p->e == c) return true;
        return false;
    }
    void get(char* o) const {
        int k = 0;
        for (Node* p = h; p; p = p->nx) o[k++] = p->e;
        o[k] = 0;
    }
};

// ============================================================
// 3. Set as a bit array
// ============================================================
struct Bit {
    bool b[M];
    void set(const char* s) {
        for (int i = 0; i < M; ++i) b[i] = false;
        for (int i = 0; s[i]; ++i) b[f(s[i])] = true;
    }
    bool has(char c) const { return b[f(c)]; }
    void get(char* o) const {
        int k = 0;
        for (int i = 0; i < M; ++i)
            if (b[i]) o[k++] = g(i);
        o[k] = 0;
    }
};

// ============================================================
// 4. Set as a machine word
// ============================================================
struct Wrd {
    unsigned short w;
    void set(const char* s) {
        w = 0;
        for (int i = 0; s[i]; ++i)
            w |= (unsigned short)(1u << f(s[i]));
    }
    bool has(char c) const { return (w >> f(c)) & 1; }
    void get(char* o) const {
        int k = 0;
        for (int i = 0; i < M; ++i)
            if ((w >> i) & 1) o[k++] = g(i);
        o[k] = 0;
    }
};

// ============================================================
// Operation E = A & B & C & D
// ============================================================
Arr opArr(const Arr& A, const Arr& B, const Arr& C, const Arr& D) {
    Arr E; E.n = 0;
    for (int i = 0; i < M; ++i) {
        char c = g(i);
        if (A.has(c) && B.has(c) && C.has(c) && D.has(c)) E.d[E.n++] = c;
    }
    E.d[E.n] = 0;
    return E;
}
Lst opLst(const Lst& A, const Lst& B, const Lst& C, const Lst& D) {
    Lst E;
    Node** t = &E.h;
    for (int i = 0; i < M; ++i) {
        char c = g(i);
        if (A.has(c) && B.has(c) && C.has(c) && D.has(c)) {
            *t = new Node(c);
            t = &((*t)->nx);
        }
    }
    return E;
}
Bit opBit(const Bit& A, const Bit& B, const Bit& C, const Bit& D) {
    Bit E;
    for (int i = 0; i < M; ++i)
        E.b[i] = A.b[i] && B.b[i] && C.b[i] && D.b[i];
    return E;
}
Wrd opWrd(const Wrd& A, const Wrd& B, const Wrd& C, const Wrd& D) {
    Wrd E;
    E.w = A.w & B.w & C.w & D.w;
    return E;
}

//============================================================
// Generators
// ============================================================
void genRand(char* o) {
    int k = 0;
    for (int i = 0; i < M; ++i)
        if (rand() % 2) o[k++] = g(i);
    o[k] = 0;
}
void genK(char* o, int k) {
    char X[M];
    for (int i = 0; i < M; ++i) X[i] = g(i);
    for (int i = 0; i < k; ++i) {
        int p = rand() % (M - i);
        if (p) { char t = X[i]; X[i] = X[i + p]; X[i + p] = t; }
    }
    for (int i = 0; i < k; ++i) o[i] = X[i];
    o[k] = 0;
}

void printFormatted(const char* o) {
    cout << "{";
    for (int i = 0; o[i]; ++i) {
        if (i) cout << "; ";
        cout << o[i];
    }
    cout << "}";
}


void printAll(const char* tag,
              const char* sA, const char* sB,
              const char* sC, const char* sD)
{
    char o[32];

    Arr aA, aB, aC, aD;
    aA.set(sA); aB.set(sB); aC.set(sC); aD.set(sD);
    Arr aE = opArr(aA, aB, aC, aD);
    aE.get(o);
    cout << tag << " Array: "; printFormatted(o); cout << "\n";

    Lst lA, lB, lC, lD;
    lA.set(sA); lB.set(sB); lC.set(sC); lD.set(sD);
    Lst lE = opLst(lA, lB, lC, lD);
    lE.get(o);
    cout << tag << " List : "; printFormatted(o); cout << "\n";

    Bit bA, bB, bC, bD;
    bA.set(sA); bB.set(sB); bC.set(sC); bD.set(sD);
    Bit bE = opBit(bA, bB, bC, bD);
    bE.get(o);
    cout << tag << " Bits : "; printFormatted(o); cout << "\n";

    Wrd wA, wB, wC, wD;
    wA.set(sA); wB.set(sB); wC.set(sC); wD.set(sD);
    Wrd wE = opWrd(wA, wB, wC, wD);
    wE.get(o);
    cout << tag << " Word : "; printFormatted(o); cout << "\n";
}

// ============================================================
int main() {
    srand((unsigned)time(0));

    // ===== item 3 of the workshop: constant test =====
    cout << "=== 1. Constant test (initialization) ===\n";
    cout << "A=" << "{6;7;8;9;9;6}"
         << "  B=" << "{9;8;7;6;6;7}"
         << "  C=" << "{7;8;9;6;6;5}"
         << "  D=" << "{9;8;8;9;7}" << "\n";
    printAll("", "678996", "987667", "789665", "98897");

    // ===== item 4 of the workshop: keyboard input =====
    cout << "\n=== 2. Keyboard input ===\n";
    char iA[80], iB[80], iC[80], iD[80];
    cout << "A= "; cin >> iA;
    cout << "B= "; cin >> iB;
    cout << "C= "; cin >> iC;
    cout << "D= "; cin >> iD;
    printAll("", iA, iB, iC, iD);

    // ===== item 1.3.5: automatic generation =====
    cout << "\n=== 3. Automatic generation (random subsets) ===\n";
    char rA[32], rB[32], rC[32], rD[32];
    genRand(rA); genRand(rB); genRand(rC); genRand(rD);
    cout << "A=" << rA << "  B=" << rB << "  C=" << rC << "  D=" << rD << "\n";
    printAll("rand :", rA, rB, rC, rD);

    // ===== item 1.4.2: time measurement =====
    cout << "\n=== 4. Time measurement (clock) ===\n";
    cout << "Len  Array       List        Bits        Word\n";

    clock_t t1, t2;
    const int ITER = 1000000;

    for (int len = 2; len <= M; len += 2) {
        char a[32], b[32], c[32], d[32];
        genK(a, len); genK(b, len); genK(c, len); genK(d, len);

        double tArr = 0, tLst = 0, tBit = 0, tWrd = 0;

        { // array
            Arr A, B, C, D;
            A.set(a); B.set(b); C.set(c); D.set(d);
            t1 = clock();
            for (int i = 0; i < ITER; ++i) {
                volatile int s = opArr(A, B, C, D).n;
                (void)s;
            }
            t2 = clock();
            tArr = double(t2 - t1) / CLOCKS_PER_SEC / ITER;
        }
        { // list
            Lst A, B, C, D;
            A.set(a); B.set(b); C.set(c); D.set(d);
            t1 = clock();
            for (int i = 0; i < ITER; ++i) {
                Lst E = opLst(A, B, C, D);
                (void)E;
            }
            t2 = clock();
            tLst = double(t2 - t1) / CLOCKS_PER_SEC / ITER;
        }
        { // bits
            Bit A, B, C, D;
            A.set(a); B.set(b); C.set(c); D.set(d);
            t1 = clock();
            for (int i = 0; i < ITER; ++i) {
                volatile bool s = opBit(A, B, C, D).b[0];
                (void)s;
            }
            t2 = clock();
            tBit = double(t2 - t1) / CLOCKS_PER_SEC / ITER;


}
        { // word
            Wrd A, B, C, D;
            A.set(a); B.set(b); C.set(c); D.set(d);
            t1 = clock();
            for (int i = 0; i < ITER; ++i) {
                volatile unsigned short s = opWrd(A, B, C, D).w;
                (void)s;
            }
            t2 = clock();
            tWrd = double(t2 - t1) / CLOCKS_PER_SEC / ITER;
        }

        cout << len << "    "
             << tArr << "    " << tLst << "    "
             << tBit << "    " << tWrd << "\n";
    }

    cout << "\nDone. Press Enter...\n";
    cin.get(); cin.get();
    return 0;
}
