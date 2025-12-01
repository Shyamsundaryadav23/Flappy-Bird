#include <iostream>

template <typename Item>
class LinkedList
{
private:
    // 🔹 Internal node structure representing each element in the list
    class Node
    {
    public:
        Item data;  // Stores the actual data
        Node *next; // Pointer to the next node in the list

        // 🔹 Constructor for creating a new node with given data
        Node(const Item &item) : data(item), next(NULL) {}
    };

    Node *head; // Pointer to the first node in the list (NULL if empty)

public:
    // 🔹 Constructor initializes an empty list
    LinkedList() : head(NULL) {}

    // 🔹 Destructor calls clear() to free all nodes
    ~LinkedList()
    {
        clear();
    }

    // 🔹 Adds a new item to the end of the list (enqueue operation for a queue)
    void enqueue(const Item &item)
    {
        Node *newNode = new Node(item);
        if (!head)
        {
            // If the list is empty, the new node becomes the head
            head = newNode;
        }
        else
        {
            // Otherwise, traverse to the end and append
            Node *current = head;
            while (current->next)
            {
                current = current->next;
            }
            current->next = newNode;
        }
    }

    // 🔹 Removes the first item from the list and stores it in 'item'
    // Returns false if the list is empty, true otherwise
    bool dequeue(Item &item)
    {
        if (!head)
        {
            return false; // Nothing to dequeue
        }

        Node *temp = head; // Store the current head
        item = temp->data; // Copy the data
        head = head->next; // Move head to the next node
        delete temp;       // Free memory of the removed node

        return true;
    }

    // 🔹 Clears the entire list, deleting all nodes
    void clear()
    {
        while (head)
        {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
    }

    // 🔹 Iterator class for traversing the linked list with range-based loops
    class Iterator
    {
    private:
        Node *current; // Pointer to the current node

    public:
        Iterator(Node *node) : current(node) {}

        // Dereference operator to access the data in the current node
        Item &operator*() const
        {
            return current->data;
        }

        // Prefix increment to move to the next node
        Iterator &operator++()
        {
            current = current->next;
            return *this;
        }

        // Inequality comparison to check if two iterators are different
        bool operator!=(const Iterator &other) const
        {
            return current != other.current;
        }
    };

    // 🔹 Returns an iterator pointing to the beginning of the list
    Iterator begin() const
    {
        return Iterator(head);
    }

    // 🔹 Returns an iterator representing the end of the list (NULL)
    Iterator end() const
    {
        return Iterator(NULL);
    }

    // 🔹 Calls drawPipe() for every element in the list.
    // Used for rendering graphics objects like pipes in your game.
    void drawList(float decremento, bool lavenderHaze) const
    {
        Node *current = head;
        while (current)
        {
            current->data.drawPipe(decremento, lavenderHaze); // Draw each pipe
            current = current->next;
        }
        std::cout << std::endl; // Add a newline after drawing all pipes
    }
};
