#ifndef BROWSER_HISTORY_SIMULATION
#define BROWSER_HISTORY_SIMULATION

#include <string>
#include <vector>

void create_log_path();
void add_log(const std::string& action, const std::string& value);

class XOR_LINKED_LIST {
private:
    struct Node {
        std::string url;
        Node* npx;
    };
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
    std::vector<std::string> get_all();
};

#endif // BROWSER_HISTORY_SIMULATION