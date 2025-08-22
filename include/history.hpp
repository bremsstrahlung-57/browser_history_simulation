#ifndef BROWSER_HISTORY_SIMULATION
#define BROWSER_HISTORY_SIMULATION

#include <string>

struct Node {
    std::string url;
    Node* npx;
};

class XOR_LINKED_LIST {
private:
    Node* curr;
    Node* head;
    Node* tail;

    Node* XOR(Node* a, Node* b);
    void delete_forward_history();

public:
    XOR_LINKED_LIST();
    ~XOR_LINKED_LIST();

    void visit(const std::string& URL);
    bool back();
    bool forward();
    std::string current_url() const;
    void print_history();
};

#endif // BROWSER_HISTORY_SIMULATION