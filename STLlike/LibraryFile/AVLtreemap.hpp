#ifndef AVL_TREE_HPP
#define AVL_TREE_HPP

#include <iostream> // for size_t
#include <cstdint> // for uint8_t
#include <algorithm> // for std::max, std::min
#include <exception> // for throw exception

#include "map_interface.hpp"

namespace STLlike {
    namespace AVLTree {
        template <typename Key, typename Type>
        struct Node {
            Element<Key, Type> info;

            Node* left;
            Node* right;
            Node* parent;

            int8_t balance_factor;

            Node(const Key& _key) : info(_key), left(NULL), right(NULL), parent(NULL), balance_factor(0) {}
            Node(const Type& _record) : info(_record), left(NULL), right(NULL), parent(NULL), balance_factor(0) {}
            Node(const Element<Key, Type>& _element) : info(_element), left(NULL), right(NULL), parent(NULL), balance_factor(0) {}
        };

        template <typename Key, typename Type>
        struct Iterator {
            // Tag
            using iterator_category = std::bidirectional_iterator_tag;

            typedef Node<Key, Type> Node;

            Node* position;

            Iterator(Node* node) : position(node) {};

            Type& operator*() {
                return *(this->position->info.record);
            }
            Type* operator->() {
                return this->position->info.record;
            }

            Iterator& operator++() {
                if (position->right != NULL) {
                    position = position->right;
                    while (position->left != NULL) {
                        position = position->left;
                    }
                }
                else {
                    while (position->parent != NULL && position == position->parent->right) {
                        position = position->parent;
                    }
                    if (position->parent == NULL) { position = NULL; }
                    else { position = position->parent; }
                }
                return *this;
            }

            Iterator& operator--() {
                if (position->left != NULL) {
                    position = position->left;
                    while (position->right != NULL) {
                        position = position->right;
                    }
                }
                else {
                    while (position->parent != NULL && position == position->parent->left) {
                        position = position->parent;
                    }
                    if (position->parent == NULL) { position = NULL; }
                    else { position = position->parent; }
                }
                return *this;
            }

            bool operator==(const Iterator& other) const { return position == other.position; }
            bool operator!=(const Iterator& other) const { return position != other.position; }
        };
    } // namespace AVLTree

    template <typename Key, typename Type>
    class AVLTreeMap : public _map<Key, Type, AVLTree::Iterator<Key, Type>> {
        typedef Element<Key, Type> Element;
        typedef AVLTree::Node<Key, Type> Node;
        typedef AVLTree::Iterator<Key, Type> Iterator;

    private:
        Node* root_pointer;
        size_t current_size;
        bool balance_factor_changed = false;

        Node* create_node(const Element& _element) {
            Node* node = new Node(_element);
            return node;
        }

        Node* get_min() const {
            Node* current_node = root_pointer;
            while (current_node->left != NULL) {
                current_node = current_node->left;
            }
            return current_node;
        }

        virtual Node* get_node(const Key& _key, Node* start_point) const {
            Node* current_node = start_point;
            while (current_node != NULL && *(current_node->info.key) != _key) {
                if (_key < *(current_node->info.key)) { current_node = current_node->left; }
                else { current_node = current_node->right; }
            }
            return current_node;
        }

        virtual void state_copy(Node* node, const Node* origin) {
            node->left = origin->left;
            node->right = origin->right;
            node->parent = origin->parent;
            node->balance_factor = origin->balance_factor;
            if (node->left != NULL) {
                node->left->parent = node;
            }
            if (node->right != NULL) {
                node->right->parent = node;
            }
        }

        virtual Node* left_rotation(Node* parent, Node* right_child) {
            if (right_child->left != NULL) {
                right_child->left->parent = parent;
            }
            parent->right = right_child->left;
            right_child->left = parent;
            right_child->parent = parent->parent;
            parent->parent = right_child;

            // Update balance_factor
            parent->balance_factor += -1 - ::std::max<int8_t>(right_child->balance_factor, 0);
            right_child->balance_factor += -1 + ::std::min<int8_t>(parent->balance_factor, 0);
            return right_child;
        }

        virtual Node* right_rotation(Node* parent, Node* left_child) {
            if (left_child->right != NULL) {
                left_child->right->parent = parent;
            }
            parent->left = left_child->right;
            left_child->right = parent;
            left_child->parent = parent->parent;
            parent->parent = left_child;

            // Update balance_factor
            parent->balance_factor += 1 - ::std::min<int8_t>(left_child->balance_factor, 0);
            left_child->balance_factor += 1 + ::std::max<int8_t>(parent->balance_factor, 0);
            return left_child;
        }

        virtual Node* update_balance_factor_and_rebalance_for_left_child_insertation(Node* parent) {
            parent->balance_factor--;
            switch (parent->balance_factor) {
            case 0: // 1 -> 0
                this->balance_factor_changed = false;
                break;
            case -1: // 0 -> -1
                this->balance_factor_changed = true;
                break;
            case -2: // -1 -> -2
                this->balance_factor_changed = false;
                if (parent->left->balance_factor == 1) {
                    parent->left = left_rotation(parent->left, parent->left->right);
                }
                parent = right_rotation(parent, parent->left);
                if (parent == 0) { this->balance_factor_changed = true; }
                break;
            default:
                parent = NULL;
                break;
            }
            return parent;
        }

        virtual Node* update_balance_factor_and_rebalance_for_right_child_insertation(Node* parent) {
            parent->balance_factor++;
            switch (parent->balance_factor) {
            case 0: // -1 -> 0
                this->balance_factor_changed = false;
                break;
            case 1: // 0 -> 1
                this->balance_factor_changed = true;
                break;
            case 2: // 1 -> 2
                this->balance_factor_changed = false;
                if (parent->right->balance_factor == -1) {
                    parent->right = right_rotation(parent->right, parent->right->left);
                }
                parent = left_rotation(parent, parent->right);
                if (parent == 0) { this->balance_factor_changed = true; }
                break;
            default:
                parent = NULL;
                break;
            }
            return parent;
        }

        virtual Node* update_balance_factor_and_rebalance_for_left_child_deletion(Node* parent) {
            parent->balance_factor++;
            switch (parent->balance_factor) {
            case 0: // -1 -> 0 
                this->balance_factor_changed = true;
                break;
            case 1: // 0 -> 1
                this->balance_factor_changed = false;
                break;
            case 2: // 1 -> 2
                this->balance_factor_changed = false;
                if (parent->right->balance_factor == -1) {
                    parent->right = right_rotation(parent->right, parent->right->left);
                }
                parent = left_rotation(parent, parent->right);
                if (parent == 0) { this->balance_factor_changed = true; }
                break;
            default:
                parent = NULL;
                break;
            }
            return parent;
        }

        virtual Node* update_balance_factor_and_rebalance_for_right_child_deletion(Node* parent) {
            parent->balance_factor--;
            switch (parent->balance_factor) {
            case 0: // 1 -> 0
                this->balance_factor_changed = true;
                break;
            case -1: // 0 -> -1
                this->balance_factor_changed = false;
                break;
            case -2: // -1 -> -2
                this->balance_factor_changed = false;
                if (parent->left->balance_factor == 1) {
                    parent->left = left_rotation(parent->left, parent->left->right);
                }
                parent = right_rotation(parent, parent->left);
                if (parent == 0) { this->balance_factor_changed = true; }
                break;
            default:
                parent = NULL;
                break;
            }
            return parent;
        }

        virtual Iterator insert_node(Element&& element, Node* start_point, bool assign = false) {
            Node* current_node = start_point;
            Node* result = NULL;

            if (root_pointer == NULL) {
                Node* node = create_node(element);
                root_pointer = node;
                result = node;
                this->current_size++;
            }
            else {
                while (*(element.key) != *(current_node->info.key)) {
                    if (*(element.key) < *(current_node->info.key)) {
                        if (current_node->left == NULL) {
                            Node* node = create_node(element);
                            current_node->left = node;
                            node->parent = current_node;
                            result = node;
                            this->current_size++;
                            this->balance_factor_changed = true;
                            break;
                        }
                        else {
                            current_node = current_node->left;
                        }
                    }
                    else /*(*(element.key) > *(current_node->info.key))*/ {
                        if (current_node->right == NULL) {
                            Node* node = create_node(element);
                            current_node->right = node;
                            node->parent = current_node;
                            result = node;
                            this->current_size++;
                            this->balance_factor_changed = true;
                            break;
                        }
                        else {
                            current_node = current_node->right;
                        }
                    }
                }
                if (*(element.key) == *(current_node->info.key)) {
                    if (assign) {
                        current_node->info = std::move(element);
                    }
                    else { current_node = NULL; }
                    result = current_node;
                }
                current_node = result;
                while (this->balance_factor_changed) {
                    if (current_node->parent->left == current_node) {
                        if (current_node->parent->parent == NULL) {
                            root_pointer = update_balance_factor_and_rebalance_for_left_child_insertation(current_node->parent);
                            this->balance_factor_changed = false;
                            break;
                        }
                        else if (current_node->parent->parent->left == current_node->parent) {
                            current_node->parent->parent->left = update_balance_factor_and_rebalance_for_left_child_insertation(current_node->parent);
                        }
                        else {
                            current_node->parent->parent->right = update_balance_factor_and_rebalance_for_left_child_insertation(current_node->parent);
                        }
                    }
                    else /*(current_node->parent->right == current_node)*/ {
                        if (current_node->parent->parent == NULL) {
                            root_pointer = update_balance_factor_and_rebalance_for_right_child_insertation(current_node->parent);
                            this->balance_factor_changed = false;
                            break;
                        }
                        else if (current_node->parent->parent->left == current_node->parent) {
                            current_node->parent->parent->left = update_balance_factor_and_rebalance_for_right_child_insertation(current_node->parent);
                        }
                        else {
                            current_node->parent->parent->right = update_balance_factor_and_rebalance_for_right_child_insertation(current_node->parent);
                        }
                    }
                    current_node = current_node->parent;
                }
            }
            return Iterator(result);
        }

        virtual void delete_node(const Key& _key, Node* start_point) {
            Node* current_node = start_point;
            while (current_node != NULL && *(current_node->info.key) != _key) {
                if (_key < *(current_node->info.key)) {
                    current_node = current_node->left;
                }
                else {
                    current_node = current_node->right;
                }
            }
            Node* deleted_node = current_node;
            if (current_node == NULL) {
                return;
            }
            else /*(*(current_node->info.key) == _key)*/ {
                this->current_size--;
                Node* substitute;
                if (current_node->left == NULL || current_node->right == NULL) {
                    Node* remained_child = (current_node->left != NULL) ? current_node->left : current_node->right;
                    if (remained_child != NULL) {
                        remained_child->parent = current_node->parent;
                    }
                    substitute = remained_child;
                    this->balance_factor_changed = true;
                }
                else {
                    Node* left_most_node = current_node->right;
                    while (left_most_node->left != NULL) {
                        left_most_node = left_most_node->left;
                    }
                    if (left_most_node->parent->left == left_most_node) {
                        Node* balanced_node = left_most_node;
                        this->balance_factor_changed = true;
                        while (this->balance_factor_changed && balanced_node->parent != current_node) {
                            if (balanced_node->parent->parent->left == balanced_node->parent) {
                                balanced_node->parent->parent->left = update_balance_factor_and_rebalance_for_left_child_deletion(balanced_node->parent);
                            }
                            else {
                                balanced_node->parent->parent->right = update_balance_factor_and_rebalance_for_left_child_deletion(balanced_node->parent);
                            }
                            balanced_node = balanced_node->parent;
                        }
                        if (balanced_node->parent == current_node) {
                            if (current_node->parent == NULL) {
                                root_pointer = update_balance_factor_and_rebalance_for_right_child_deletion(balanced_node->parent);
                                this->balance_factor_changed = false;
                            }
                            else if (balanced_node->parent->parent->left == balanced_node->parent) {
                                balanced_node->parent->parent->left = update_balance_factor_and_rebalance_for_right_child_deletion(balanced_node->parent);
                            }
                            else {
                                balanced_node->parent->parent->right = update_balance_factor_and_rebalance_for_right_child_deletion(balanced_node->parent);
                            }
                        }
                        left_most_node->parent->left = left_most_node->right;
                        if (left_most_node->right != NULL) {
                            left_most_node->right->parent = left_most_node->parent;
                        }
                    }
                    else /*(left_most_node->parent->right == left_most_node) */ {
                        current_node->right = NULL;
                    }
                    state_copy(left_most_node, current_node);
                    substitute = left_most_node;
                }

                while (this->balance_factor_changed) {
                    if (current_node->parent->left == current_node) {
                        if (current_node->parent->parent == NULL) {
                            root_pointer = update_balance_factor_and_rebalance_for_left_child_deletion(current_node->parent);
                            this->balance_factor_changed = false;
                            break;
                        }
                        else if (current_node->parent->parent->left == current_node->parent) {
                            current_node->parent->parent->left = update_balance_factor_and_rebalance_for_left_child_deletion(current_node->parent);
                        }
                        else {
                            current_node->parent->parent->right = update_balance_factor_and_rebalance_for_left_child_deletion(current_node->parent);
                        }
                    }
                    else /*(current_node->parent->right == current_node)*/ {
                        if (current_node->parent->parent == NULL) {
                            root_pointer = update_balance_factor_and_rebalance_for_right_child_deletion(current_node->parent);
                            this->balance_factor_changed = false;
                            break;
                        }
                        else if (current_node->parent->parent->left == current_node->parent) {
                            current_node->parent->parent->left = update_balance_factor_and_rebalance_for_right_child_deletion(current_node->parent);
                        }
                        else {
                            current_node->parent->parent->right = update_balance_factor_and_rebalance_for_right_child_deletion(current_node->parent);
                        }
                    }
                    current_node = current_node->parent;
                }
                if (deleted_node->parent != NULL) {
                    if (deleted_node->parent->left == deleted_node) {
                        deleted_node->parent->left = substitute;
                    }
                    else /*(current_node->parent->right == current_node)*/ {
                        deleted_node->parent->right = substitute;
                    }
                }
                else {
                    root_pointer = substitute;
                }
                delete deleted_node;
            }
            if (current_node == NULL) { this->balance_factor_changed = false; }
        }

        void reset() {
            root_pointer = NULL;
            current_size = 0;
            balance_factor_changed = false;
        }

        void deallocate_tree(Node* node) {
            // Because all nodes are deallocated and this feature isn't used frequently, using recursion is logically simple to understand
            if (node) {
                deallocate_tree(node->left);
                deallocate_tree(node->right);
                delete node;
            }
        }

    public:
        AVLTreeMap() : root_pointer(NULL), current_size(0) {};

        ~AVLTreeMap() {
            clear();
        }

        AVLTreeMap(const AVLTreeMap&) = delete;
        AVLTreeMap& operator=(const AVLTreeMap&) = delete;
        AVLTreeMap(AVLTreeMap&&) = delete;
        AVLTreeMap& operator=(AVLTreeMap&&) = delete;

        void clear() {
            deallocate_tree(root_pointer);
            reset();
        }

        bool empty() const {
            if (this->current_size == 0) {
                return true;
            }
            else { return false; }
        }

        size_t size() const {
            return this->current_size;
        }

        Iterator find(const Key& _key) const {
            return Iterator(get_node(_key, root_pointer));
        }

        Type& at(const Key& _key) {
            Node* result = get_node(_key, root_pointer);
            if (result == NULL) {
                throw std::out_of_range("Key not found");
            }
            return *(result->info.record);
        }

        Type& operator[](const Key& _key) {
            return *(insert_node(Element(_key), root_pointer, true));
        }

        Iterator insert(const Type& _record) {
            return insert_node(Element(_record), root_pointer);
        }

        size_t erase(const Key& _key) {
            size_t old_size = size();
            delete_node(_key, root_pointer);
            return old_size - size();
        }

        Iterator begin() const { return Iterator(get_min()); }
        Iterator end() const { return Iterator(NULL); }
    };
} // namespace STLlike

#endif  // AVL_TREE_HPP