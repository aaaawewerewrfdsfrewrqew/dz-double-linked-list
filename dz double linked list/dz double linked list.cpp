#include <iostream>
#include <list>

using namespace std;

struct Vagon
{
    int number;
    int seats;
    int passengers;

    Vagon() : number(0), seats(0), passengers(0) {}

    Vagon(int n, int s, int p)
    {
        number = n;
        seats = s;
        passengers = p;
    }

    void Show() const
    {
        cout << "Вагон №" << number
            << " | Місць: " << seats
            << " | Пасажирів: " << passengers << endl;
    }
};

class Train
{
private:
    string model;
    list<Vagon> vagons;

public:
    Train()
    {
        model = "Невідомо";
    }

    Train(string m, list<Vagon> v)
    {
        model = m;
        vagons = v;
    }

    Train(const Train& other)
    {
        model = other.model;
        vagons = other.vagons;
    }

    void Show()
    {
        cout << "\n=== Потяг ===" << endl;
        cout << "Модель: " << model << endl;
        cout << "Кількість вагонів: " << vagons.size() << endl;

        for (auto& v : vagons)
            v.Show();
    }

    void AddToHead(Vagon v)
    {
        vagons.push_front(v);
    }

    void AddToTail(Vagon v)
    {
        vagons.push_back(v);
    }

    void DeleteFromHead()
    {
        if (!vagons.empty())
            vagons.pop_front();
    }

    void DeleteFromTail()
    {
        if (!vagons.empty())
            vagons.pop_back();
    }

    void AddAtPosition(int pos, Vagon v)
    {
        if (pos < 0 || pos > vagons.size()) return;

        auto it = vagons.begin();
        advance(it, pos);
        vagons.insert(it, v);
    }

    void DeleteAtPosition(int pos)
    {
        if (pos < 0 || pos >= vagons.size()) return;

        auto it = vagons.begin();
        advance(it, pos);
        vagons.erase(it);
    }
};

template<typename T>
struct Node
{
    T data;
    Node* next;
    Node* prev;

    Node(T d) : data(d), next(nullptr), prev(nullptr) {}
};

template<typename T>
class DoublyLinkedList
{
private:
    Node<T>* head;
    Node<T>* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    void AddToHead(T value)
    {
        Node<T>* node = new Node<T>(value);

        if (!head)
            head = tail = node;
        else
        {
            node->next = head;
            head->prev = node;
            head = node;
        }
    }

    void DeleteFromHead()
    {
        if (!head) return;

        Node<T>* temp = head;
        head = head->next;

        if (head)
            head->prev = nullptr;
        else
            tail = nullptr;

        delete temp;
    }

    void Show()
    {
        Node<T>* cur = head;
        while (cur)
        {
            cout << cur->data << " ";
            cur = cur->next;
        }
        cout << endl;
    }
};

int main()
{
    Train train;

    train.AddToTail(Vagon(1, 50, 40));
    train.AddToTail(Vagon(2, 40, 30));
    train.AddToHead(Vagon(0, 60, 55));

    train.Show();

    cout << "\nПісля DeleteFromHead:\n";
    train.DeleteFromHead();
    train.Show();

    cout << "\nДодавання по позиції 1:\n";
    train.AddAtPosition(1, Vagon(5, 70, 60));
    train.Show();

    cout << "\nВидалення по позиції 1:\n";
    train.DeleteAtPosition(1);
    train.Show();

    cout << "\n=== Двозв’язний список ===\n";
    DoublyLinkedList<int> list;

    list.AddToHead(10);
    list.AddToHead(20);
    list.AddToHead(30);

    list.Show();

    cout << "Після DeleteFromHead:\n";
    list.DeleteFromHead();
    list.Show();

    return 0;
}