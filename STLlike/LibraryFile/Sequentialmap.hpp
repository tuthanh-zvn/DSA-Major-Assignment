#ifndef SEQUENTIAL_MAP_HPP 
#define SEQUENTIAL_MAP_HPP 

#include <iostream> 
#include <stdexcept> 

#include "map_interface.hpp"

namespace STLlike {
    namespace SSS {
        template <typename Key, typename Type>
        struct Iterator {
            // Tag
            using iterator_category = std::bidirectional_iterator_tag;

            Element<Key, Type>* position;

            Iterator(Element<Key, Type>* ptr) : position(ptr) {}

            Type& operator*() { return *(position->record); }
            Type* operator->() { return position->record; }

            Iterator& operator++() { ++position; return *this; }
            Iterator& operator--() { --position; return *this; }

            bool operator==(const Iterator& other) const { return position == other.position; }
            bool operator!=(const Iterator& other) const { return position != other.position; }
        };
    }

    template <typename Key, typename Type>
    class SequentialMap : public _map<Key, Type, SSS::Iterator<Key, Type>> {
        typedef Element<Key, Type> Element;
        typedef SSS::Iterator<Key, Type> Iterator;
    private:
        Element* data_array;
        size_t max_capacity;
        size_t current_size;

        void reallocate() {
            max_capacity = (max_capacity == 0) ? 4 : max_capacity * 2;
            Element* new_array = new Element[max_capacity];
            for (size_t i = 0; i < current_size; ++i) {
                new_array[i] = std::move(data_array[i]);
            }
            delete[] data_array;
            data_array = new_array;
        }

        Iterator get_node(const Key& key) const {
            for (size_t i = 0; i < current_size; ++i) {
                if (*(data_array[i].key) == key) {
                    return Iterator(&data_array[i]);
                }
            }
            return end();
        }

        Iterator insert_node(const Element& element, bool assign = false) {
            for (size_t i = 0; i < current_size; ++i) {
                if (*(data_array[i].key) == *(element.key)) {
                    if (assign) {
                        data_array[i] = element;
                        return Iterator(&data_array[i]);
                    }
                    else { return end(); }
                }
            }

            if (current_size >= max_capacity) reallocate();

            data_array[current_size] = Element(element);
            ++current_size;
            return Iterator(&data_array[current_size - 1]);
        }

    public:
        SequentialMap() : data_array(nullptr), max_capacity(0), current_size(0) {}

        ~SequentialMap() {
            clear();
        }

        void clear() {
            delete[] data_array;
            data_array = nullptr;
            max_capacity = current_size = 0;
        }

        bool empty() const { return current_size == 0; }
        size_t size() const { return current_size; }

        Iterator insert(const Type& _record) {
            return insert_node(Element(_record));
        }

        size_t erase(const Key& _key) {
            for (size_t i = 0; i < current_size; ++i) {
                if (*(data_array[i].key) == _key) {
                    for (size_t j = i; j < current_size - 1; ++j) {
                        data_array[j] = std::move(data_array[j + 1]);
                    }
                    --current_size;
                    return 1;
                }
            }
            return 0;
        }

        Iterator find(const Key& _key) const {
            return get_node(_key);
        }

        Type& at(const Key& _key) {
            Element* result = get_node(_key).position;
            if (result == NULL) {
                throw std::out_of_range("Key not found");
            }
            return *(result->record);
        }

        Type& operator[](const Key& _key) {
            return *(insert_node(Element(_key), true));
        }

        Iterator begin() const { return Iterator(data_array); }
        Iterator end() const { return Iterator(data_array + current_size); }
    };

} // namespace STLlike 

#endif // SEQUENTIAL_MAP_HPP 