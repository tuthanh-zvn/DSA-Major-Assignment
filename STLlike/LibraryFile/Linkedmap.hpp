#ifndef LINKED_MAP_HPP 
#define LINKED_MAP_HPP 

#include <iostream> 
#include <stdexcept> 

#include "map_interface.hpp"

namespace STLlike {
    namespace LSS {
        template <typename Key, typename Type>
        struct Node {
            Element<Key, Type> info;
            Node* next;
            Node* prev;

            Node(const Key& _key) : info(_key), next(NULL), prev(NULL) {}
            Node(const Type& _record) : info(_record), next(NULL), prev(NULL) {}
            Node(const Element<Key, Type>& _element) : info(_element), next(NULL), prev(NULL) {}
        };

        template <typename Key, typename Type>
        struct Iterator {
            // Tag
            using iterator_category = std::bidirectional_iterator_tag;

            typedef Node<Key, Type> Node;

            Node* position;

            Iterator(Node* node) : position(node) {}

            Type& operator*() { return *(position->info.record); }
            Type* operator->() { return position->info.record; }

            Iterator& operator++() {
                if (position) position = position->next;
                return *this;
            }
            Iterator& operator--() {
                if (position) position = position->prev;
                return *this;
            }

            bool operator==(const Iterator& other) const { return position == other.position; }
            bool operator!=(const Iterator& other) const { return position != other.position; }
        };
    } // namespace LSS

    template <typename Key, typename Type>
    class LinkedMap : public _map<Key, Type, LSS::Iterator<Key, Type>> {
        typedef Element<Key, Type> Element;
        typedef LSS::Node<Key, Type> Node;
        typedef LSS::Iterator<Key, Type> Iterator;

    private:
        Node* head;
        Node* tail;
        size_t current_size;

        Iterator get_node(const Key& key) const {
            Node* current_node = head;
            while (current_node != NULL) {
                if (*(current_node->info.key) == key) {
                    return Iterator(current_node);
                }
                current_node = current_node->next;
            }
            return end();
        }

        Iterator insert_node(Element&& element, bool assign = false) {
            Node* current_node = head;
            while (current_node != NULL) {
                if (*(current_node->info.key) == *(element.key)) {
                    if (assign) {
                        current_node->info = std::move(element);
                    }
                    else { current_node = NULL; }
                    return Iterator(current_node);
                }
                current_node = current_node->next;
            }

            Node* new_node = new Node(element);
            if (head == NULL) {
                head = tail = new_node;
            }
            else {
                tail->next = new_node;
                new_node->prev = tail;
                tail = new_node;
            }
            ++current_size;
            return Iterator(new_node);
        }


    public:
        LinkedMap() : head(NULL), tail(NULL), current_size(0) {}

        ~LinkedMap() {
            clear();
        }

        void clear() {
            Node* current_node = head;
            while (current_node != NULL) {
                Node* next_node = current_node->next;
                delete current_node;
                current_node = next_node;
            }
            head = tail = NULL;
            current_size = 0;
        }

        bool empty() const { return current_size == 0; }
        size_t size() const { return current_size; }

        Iterator insert(const Type& _record) {
            return insert_node(Element(_record));
        }

        size_t erase(const Key& _key) {
            Node* current_node = head;
            while (current_node != NULL) {
                if (*(current_node->info.key) == _key) {
                    if (current_node->prev) { current_node->prev->next = current_node->next; }
                    else { head = current_node->next; }

                    if (current_node->next) { current_node->next->prev = current_node->prev; }
                    else { tail = current_node->prev; }

                    delete current_node;
                    --current_size;
                    return 1;
                }
                current_node = current_node->next;
            }
            return 0;
        }

        Iterator find(const Key& _key) const {
            return get_node(_key);
        }

        Type& at(const Key& _key) {
            Node* result = get_node(_key).position;
            if (result == NULL) {
                throw std::out_of_range("Key not found");
            }
            return *(result->info.record);
        }

        Type& operator[](const Key& _key) {
            return *(insert_node(Element(_key), true));
        }

        Iterator begin() const { return Iterator(head); }
        Iterator end() const { return Iterator(NULL); }
    };

} // namespace STLlike 

#endif // LINKED_MAP_HPP 