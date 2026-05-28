#include <iostream>
#include <cstring>
using namespace std;
template <typename T> T min(T A[], int n)
{
    T m = A[0];
    for (int i = 1; i < n; i++)
    {
        if (A[i] < m)
        {
            m = A[i];
        }
    }
    return m;
}
template <> char* min (char* A[],  int n)
{
    char* m = A[0];
    for (int i = 1; i < n; i++)
    {
        if (strcmp (A[i], m) < 0)
        {
            m = A[i];
        }
    }
    return m;
}
void Task1 ()
{
    cout << "test for char"<<endl;
    char ArrA[] = {'s', 'r', 'n', 'a', 'z'};
    char c = min(ArrA, 5);
    cout << "result for char  = " << c << endl;

    cout << "test int " << endl;
    int ArrB[] = {5, 13, 4, 1, 9};
    int k = min(ArrB, 5);
    cout << "result for int = " << k << endl;

}

template <typename T>
void bubbleSort(T A[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (A[j] > A[j + 1]) {
                T temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
            }
        }
    }
}


template <>
void bubbleSort<char*>(char* A[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(A[j], A[j + 1]) > 0) {
                char* temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
            }
        }
    }
}

template <typename T>
int binary(T arr[], int n, T k) {
    int l = 0;
    int r = n - 1;

    while (l <= r) {
        int m = l + (r - l) / 2;

        if (arr[m] == k) return m;
        if (arr[m] < k) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

template <>
int binary<char*>(char* arr[], int n, char* k) {
    int l = 0;
    int r = n - 1;

    while (l <= r) {
        int m = l + (r - l) / 2;
        int c = strcmp(arr[m], k);

        if (c == 0) return m;
        if (c < 0) l = m + 1;
        else r = m - 1;
    }
    return -1;
}


void Task2() {
    char* strArr[] = { (char*)"A para", (char*)"n ruri", (char*)"pari", (char*)"x ram" };
    int strSize = sizeof(strArr) / sizeof(strArr[0]);

    bubbleSort(strArr, strSize);

    cout << "Sorted array: \n";
    for (int i = 0; i < strSize; i++) {
        cout << strArr[i] << " ";
    }
    cout << "\n"<<endl;
    char* k = (char*)"na";
    int ind = binary(strArr, strSize, k);

    if (ind != -1) {
        cout << " index: " << ind << endl;
    } else {
        cout << "no element." << endl;
    }

}
template <typename T>class Matrix
{
    int r, c;
    T** data;
    public:
    Matrix() : r(0), c(0), data(nullptr){}
    Matrix(int r, int c) : r(r), c(c)
    {
        data = new T*[r];
        for (int i = 0; i < r; i++)
        {
            data[i] = new T[c];
        }
    }
    Matrix(const Matrix& other) : r(other.r), c(other.c) {
        data = new T*[r];
        for (int i = 0; i < r; ++i) {
            data[i] = new T[c];
            for (int j = 0; j < c; ++j) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    ~Matrix() {
        if (data != nullptr) {
            for (int i = 0; i < r; ++i) {
                delete[] data[i];
            }
            delete[] data;
        }
    }
    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            if (data != nullptr) {
                for (int i = 0; i < r; ++i) delete[] data[i];
                delete[] data;
            }
            r = other.r;
            c = other.c;
            data = new T*[r];
            for (int i = 0; i < r; ++i) {
                data[i] = new T[c];
                for (int j = 0; j < c; ++j) {
                    data[i][j] = other.data[i][j];
                }
            }
        }
        return *this;
    }
    T* operator[](int ind) { return data[ind]; }
    const T* operator[](int ind) const { return data[ind]; }

    Matrix& operator+=(const Matrix& other) {
        if (r != other.r || c != other.c) {
            cout << "no corect matrix" << endl;
        }
        for (int i = 0; i < r; ++i) {
            for (int j = 0; j < c; ++j) {
                data[i][j] += other.data[i][j];
            }
        }
        return *this;
    }

    Matrix operator+(const Matrix& other) const {
        Matrix result(*this);
        result += other;
        return result;
    }

    void print() const {
        for (int i = 0; i < r; ++i) {
            for (int j = 0; j < c; ++j) {
                cout << data[i][j] << "\t";
            }
            cout << endl;
        }
    }

};

void Task3()
{
    Matrix<int> M1(2, 2);
    M1[0][0] = 5; M1[0][1] = 10;
    M1[1][0] = 15; M1[1][1] = 20;

    cout << "Matrix 1:" << endl;
    M1.print();
cout << "Matrix 2=m1:" << endl;
    Matrix<int> M2;
    M2 = M1;
    M2.print();

    M1 += M2;
    cout <<"test m1+=m2" << endl;
    M1.print();


}
#include <iostream>

using namespace std;

template <typename T>
class List {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;
    Node* tail;

public:
    class Iterator {
    private:
        Node* current;

    public:
        Iterator(Node* node) : current(node) {}

        T& operator*() {
            return current->data;
        }

        Iterator& operator++() {
            if (current) {
                current = current->next;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            if (current) {
                current = current->next;
            }
            return temp;
        }

        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }

        bool operator==(const Iterator& other) const {
            return current == other.current;
        }
    };

    List() : head(nullptr), tail(nullptr) {}

    ~List() {
        clear();
    }

    void push_back(const T& value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void push_front(const T& value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head = newNode;
        }
    }

    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = tail = nullptr;
    }

    Iterator begin() {
        return Iterator(head);
    }

    Iterator end() {
        return Iterator(nullptr);
    }
};


void Task4()
{
    List<int> intList;
    intList.push_back(10);
    intList.push_back(20);
    intList.push_back(30);
    intList.push_front(5);

    cout << "element int: ";
    for (List<int>::Iterator it = intList.begin(); it != intList.end(); ++it) {
        cout << *it << " ";
    }

}
int main()
{
    int choice;

    do {
        cout << endl;
        cout << "MENU" << endl;
        cout << "1 - Task 1" << endl;
        cout << "2 - Task 2" << endl;
        cout << "3 - Task 3" << endl;
        cout << "4 - Task 4" << endl;

        cout << "0 - Exit" << endl;
        cout << "Choose: ";
        cin >> choice;

        switch (choice)
        {
        case 1: Task1(); break;
        case 2: Task2(); break;
        case 3: Task3();break;
        case 4: Task4(); break;

        case 0: cout << "Exit program" << endl; break;
        default: cout << "Wrong choice" << endl;
        }

    } while (choice != 0);

    return 0;
}
