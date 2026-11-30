#pragma once

#include <cstddef>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <typename T> class PrefixTree {
private:
    struct Node {
        Node* children[256];
        bool hasValue;
        T value;

        Node() : hasValue(false), value() {
            for (int i = 0; i < 256; ++i) {
                children[i] = nullptr;
            }
        }
    };

    Node* root;
    std::size_t count;

    static Node* copyNode(const Node* source) {
        Node* result = new Node();
        result->hasValue = source->hasValue;
        result->value = source->value;
        for (int i = 0; i < 256; ++i) {
            if (source->children[i] != nullptr) {
                result->children[i] = copyNode(source->children[i]);
            }
        }
        return result;
    }

    static void destroyNode(Node* node) {
        if (node == nullptr) {
            return;
        }
        for (int i = 0; i < 256; ++i) {
            destroyNode(node->children[i]);
        }
        delete node;
    }

    Node* find(const std::string& key) const {
        Node* current = root;
        for (char c : key) {
            current = current->children[(unsigned char)c];
            if (current == nullptr) {
                return nullptr;
            }
        }
        return current->hasValue ? current : nullptr;
    }

    void collect(const Node* node, std::string& prefix,
                 std::vector<std::string>& result) const {
        if (node->hasValue) {
            result.push_back(prefix);
        }
        for (int i = 0; i < 256; ++i) {
            if (node->children[i] != nullptr) {
                prefix.push_back((char)i);
                collect(node->children[i], prefix, result);
                prefix.pop_back();
            }
        }
    }

public:
    PrefixTree() : root(new Node()), count(0) {
    }

    PrefixTree(const PrefixTree& other)
            : root(copyNode(other.root)), count(other.count) {
    }

    PrefixTree& operator=(const PrefixTree& other) {
        if (this != &other) {
            Node* newRoot = copyNode(other.root);
            destroyNode(root);
            root = newRoot;
            count = other.count;
        }
        return *this;
    }

    ~PrefixTree() {
        destroyNode(root);
    }

    bool add(const std::string& key, const T& value) {
        if (key.empty()) {
            throw std::invalid_argument("empty key");
        }

        Node* current = root;
        for (char c : key) {
            int index = (unsigned char)c;
            if (current->children[index] == nullptr) {
                current->children[index] = new Node();
            }
            current = current->children[index];
        }

        bool isNew = !current->hasValue;
        current->value = value;
        current->hasValue = true;
        if (isNew) {
            ++count;
        }
        return isNew;
    }

    PrefixTree& operator<<(const std::pair<std::string, T>& item) {
        add(item.first, item.second);
        return *this;
    }

    bool remove(const std::string& key) {
        Node* node = find(key);
        if (node == nullptr) {
            return false;
        }
        node->hasValue = false;
        node->value = T();
        --count;
        return true;
    }

    void clear() {
        destroyNode(root);
        root = new Node();
        count = 0;
    }

    std::size_t size() const {
        return count;
    }

    bool contains(const std::string& key) const {
        return find(key) != nullptr;
    }

    T& operator[](const std::string& key) {
        Node* node = find(key);
        if (node == nullptr) {
            throw std::out_of_range("key not found");
        }
        return node->value;
    }

    const T& operator[](const std::string& key) const {
        Node* node = find(key);
        if (node == nullptr) {
            throw std::out_of_range("key not found");
        }
        return node->value;
    }

    std::vector<std::string> keys() const {
        std::vector<std::string> result;
        std::string prefix;
        collect(root, prefix, result);
        return result;
    }

    bool operator==(const PrefixTree& other) const {
        if (count != other.count) {
            return false;
        }
        for (const std::string& key : keys()) {
            if (!other.contains(key) || !((*this)[key] == other[key])) {
                return false;
            }
        }
        return true;
    }

    PrefixTree operator&&(const PrefixTree& other) const {
        PrefixTree result;
        for (const std::string& key : keys()) {
            if (other.contains(key) && (*this)[key] == other[key]) {
                result.add(key, (*this)[key]);
            }
        }
        return result;
    }

    void saveToFile(const std::string& path) const {
        std::ofstream file(path);
        if (!file) {
            throw std::runtime_error("cannot open file");
        }
        file << std::setprecision(15);
        for (const std::string& key : keys()) {
            file << std::quoted(key) << ' ' << (*this)[key] << '\n';
        }
        if (!file) {
            throw std::runtime_error("write error");
        }
    }

    void loadFromFile(const std::string& path) {
        std::ifstream file(path);
        if (!file) {
            throw std::runtime_error("cannot open file");
        }

        PrefixTree loaded;
        std::string key;
        while (true) {
            file >> std::ws;
            if (file.eof()) {
                break;
            }
            T value;
            if (!(file >> std::quoted(key)) || !(file >> value)) {
                throw std::runtime_error("wrong file format");
            }
            loaded.add(key, value);
        }

        *this = loaded;
    }
};
