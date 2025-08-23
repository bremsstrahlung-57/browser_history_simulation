#include "../include/history.hpp"
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace fs = std::filesystem;

/**
 * @brief Make path to new log file according to date.
 * @return path of log file. Format: `<present_data>.log`.
 */
fs::path get_log_path() {
    fs::path dir_path = "../var";

    std::time_t now = std::time(nullptr);
    char date[20];
    std::strftime(date, sizeof(date), "%Y-%m-%d", std::localtime(&now));

    return dir_path / (std::string(date) + ".log");
}

/**
 * @brief Initializes/Creates `var` folder and log files(path from `get_log_file()`) for logging. Called from constructor of `XOR_LINKED_LIST`
 */
void create_log_path() {
    fs::path dir_path = "../var";
    fs::path log_path = get_log_path();
    try {
        if (!fs::exists(dir_path)) {
            fs::create_directories(dir_path);
        }

        if (!fs::exists(log_path)) {
            std::ofstream file(log_path, std::ios::app);
            file.close();
        }
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Error creating log path: " << e.what() << std::endl;
        exit(EXIT_FAILURE);
    }
}

/**
 * @brief Adds logs to file.
 * @param action The action that has happened (VISITS,FORWARD, BACK GET HISTORY, CURRENT URL, CLEARING, DELETING).
 * @param value The value on which action has happened. Generally will be node/websites.
 */
void add_log(const std::string& action, const std::string& value) {
    fs::path log_path = get_log_path();
    std::time_t now = std::time(nullptr);
    char buffer[100];
    std::strftime(buffer, sizeof(buffer), "[%Y-%m-%d] %H:%M:%S\t", std::localtime(&now));

    std::ofstream out(log_path, std::ios::app);
    out << buffer << "[" << action << "] " << value << "\n";
}

/**
 * @brief Constructor for XOR_LINKED_LIST
 * Sets `head`(start of the XOR Linked List), `tail`(end of XOR Linked List) and `curr`(current node of the XOR Linked List) to `nullptr`.
 */
XOR_LINKED_LIST::XOR_LINKED_LIST()
    : head(nullptr)
    , tail(nullptr)
    , curr(nullptr) {
    create_log_path();
}

/**
 * @brief Deconstructor for XOR_LINKED_LIST
 */
XOR_LINKED_LIST::~XOR_LINKED_LIST() {
    Node* current_node = head;
    Node* prev_node = nullptr;

    while (current_node != nullptr) {
        Node* next_node = XOR(current_node->npx, prev_node);
        // std::cout << "\033[1;31m[deleting " << current_node->url << "]\033[0m\n";
        add_log("DELETING", current_node->url);
        Node* to_Delete = current_node;
        prev_node = current_node;
        current_node = next_node;
        delete to_Delete;
    }
    add_log("PROGRAM COMPLETED", "Finished");
}

/**
 * @brief Performs XOR operation between memory addresses of two nodes
 * @param a First node pointer
 * @param b Second node pointer
 * @return Node pointer representing XOR of input addresses
 *
 */
XOR_LINKED_LIST::Node* XOR_LINKED_LIST::XOR(XOR_LINKED_LIST::Node* a, XOR_LINKED_LIST::Node* b) {
    return reinterpret_cast<XOR_LINKED_LIST::Node*>(
        (uintptr_t)(a) ^ (uintptr_t)(b));
}

/**
 * @brief Helper function used for clearing the nodes if new site is visited not after visiting last site i.e., going back.
 *
 */
void XOR_LINKED_LIST::delete_forward_history() {
    if (!curr || curr == tail) {
        return;
    }
    Node* prev_node = curr;
    Node* node_to_delete = XOR(curr->npx, nullptr);
    Node* tail_prev = XOR(tail->npx, nullptr);

    while (tail != curr) {
        Node* temp_tail = tail;
        tail = tail_prev;
        tail_prev = XOR(temp_tail, tail->npx);
        delete temp_tail;
    }

    tail = curr;
    tail->npx = XOR(XOR(tail->npx, node_to_delete), nullptr);
}

/**
 * @brief It works as creating/appending/adding new nodes to XOR linked list.
 * @param URL Address pointer of `const std::string` of URL to be added (visited).
 */
void XOR_LINKED_LIST::visit(const std::string& URL) {
    if (URL.empty()) {
        // std::cout << "\033[1;31m[Enter Valid URL]\033[0m\\n";
        add_log("VISITS", "Wrong URL. Enter Valid URL");
        return;
    }

    if (curr != tail) {
        // std::cout << "\033[1;33m[clearing forward history]\033[0m\n";
        add_log("CLEARING", "Forward History");
        Node* p = head;
        Node* prev_p = nullptr;
        while (p != curr) {
            Node* next_p = XOR(prev_p, p->npx);
            prev_p = p;
            p = next_p;
        }

        Node* node_to_delete = XOR(prev_p, curr->npx);
        curr->npx = XOR(prev_p, nullptr);
        tail = curr;

        Node* prev_del = curr;
        while (node_to_delete) {
            // std::cout << "\033[1;31m[deleting " << node_to_delete->url << "]\033[0m\n";
            add_log("DELETING", node_to_delete->url);
            Node* next_del = XOR(prev_del, node_to_delete->npx);
            delete node_to_delete;
            prev_del = node_to_delete;
            node_to_delete = next_del;
        }
    }

    Node* new_node = new Node { URL, nullptr };
    // std::cout << "\033[1;32m[visits " << URL << "]\033[0m\n";
    add_log("VISITS", URL);

    if (!head) {
        head = tail = curr = new_node;
        new_node->npx = XOR(nullptr, nullptr);
    } else {
        new_node->npx = XOR(tail, nullptr);
        tail->npx = XOR(XOR(tail->npx, nullptr), new_node);
        tail = new_node;
        curr = new_node;
    }
};

/**
 * @brief Goes back to Previous Node/Link/Website. It moves `curr` to previous Node.
 * @return If successful/can go back, returns `true` otherwise `false`.
 */
bool XOR_LINKED_LIST::back() {
    if (!curr || curr == head) {
        // std::cout << "\033[1;31m[cannot go back]\033[0m\n";
        if (!curr) {
            add_log("BACK", "Cannot go back, empty history");
        } else {
            add_log("BACK", "Cannot go back, at home or first website/node");
        }
        return false;
    }
    Node* p = tail;
    Node* prev_p = nullptr;
    while (p != curr) {
        Node* next_p = XOR(prev_p, p->npx);
        prev_p = p;
        p = next_p;
    }
    curr = XOR(prev_p, curr->npx);
    return true;
};

/**
 * @brief Goes to Next Node/Website. It moves `curr` to Next Node.
 * @return If successful/can go forward, returns `true` otherwise `false`.
 */
bool XOR_LINKED_LIST::forward() {
    if (!curr || curr == tail) {
        // std::cout << "\033[1;31m[cannot go forward]\033[0m\n";
        if (!curr) {
            add_log("FORWARD", "Cannot go forward, empty history");
        } else {
            add_log("FORWARD", "Cannot go forward, at the latest or newest website/node");
        }
        return false;
    }

    Node* p = head;
    Node* prev_p = nullptr;
    while (p != curr) {
        Node* next_p = XOR(prev_p, p->npx);
        prev_p = p;
        p = next_p;
    }
    curr = XOR(prev_p, curr->npx);
    return true;
};

/**
 * @brief Get the current (where you at) Node/Website.
 * @return Returns std::string of URL if there is history otherwise `"[History is empty]"`
 */
std::string XOR_LINKED_LIST::current_url() const {
    if (!head) {
        return "[History is empty]";
    }
    return curr->url;
};

/**
 * @brief Prints the whole list of history. All the nodes/websites visited. Also tells where you currently at.
 */
void XOR_LINKED_LIST::print_history() {
    if (!head) {
        // std::cout << "[History is empty]\n";
        add_log("PRINT HISTORY", "History is empty");
        return;
    }

    Node* current_node = head;
    Node* prev_node = nullptr;
    std::cout << "\n=== History ===" << std::endl;
    while (current_node != nullptr) {
        if (current_node == curr) {
            std::cout << "-> " << current_node->url << " <-- [YOU ARE HERE]" << std::endl;
        } else {
            std::cout << "   " << current_node->url << std::endl;
        }
        Node* next_node = XOR(prev_node, current_node->npx);
        prev_node = current_node;
        current_node = next_node;
    }
    std::cout << "===============\n"
              << std::endl;
    add_log("PRINT HISTORY", "History printed");
};

std::vector<std::string> XOR_LINKED_LIST::get_all() {
    std::vector<std::string> full_history;

    if (!head) {
        add_log("GET HISTORY", "History is empty");
        return full_history;
    }

    Node* current_node = head;
    Node* prev_node = nullptr;

    while (current_node != nullptr) {
        if (current_node == curr) {
            full_history.push_back(" >[" + current_node->url + "]< ");
        } else {
            full_history.push_back("   " + current_node->url + "   ");
        }
        Node* next_node = XOR(prev_node, current_node->npx);
        prev_node = current_node;
        current_node = next_node;
    }
    add_log("GET HISTORY", "History given");
    return full_history;
}