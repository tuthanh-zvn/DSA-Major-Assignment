#ifndef MAP_INTERFACE_HPP
#define MAP_INTERFACE_HPP

#include <iostream> // for size_t

namespace STLlike {
    template <typename Key, typename Type>
    struct defaultTakeKeyAddressFunc {
        Key* operator()(Type* object) const { return (Key*)object; }
    };

    template <typename Key, typename Type, typename TakeKeyAddressFunc = defaultTakeKeyAddressFunc<Key, Type>>
    struct Element {
        Key* key;
        Type* record;

        TakeKeyAddressFunc take_key_address_func;

        Element() : key(NULL), record(NULL) {};

        Element(const Key& _key) : key(NULL), record(NULL) {
            record = new Type();
            key = take_key_address_func(record);
            *key = _key;
        }

        Element(const Type& _record) : key(NULL), record(NULL) {
            record = new Type(_record);
            key = take_key_address_func(record);
        }

        virtual ~Element() {
            delete record;
        }

        Element(Element&& other) {
            record = other.record;
            key = other.key;

            other.record = NULL;
            other.key = NULL;
        }

        Element& operator=(Element&& other) {
            if (this != &other) {
                delete record;
                record = other.record;
                key = other.key;

                other.record = NULL;
                other.key = NULL;
            }
            return *this;
        }

        Element(const Element& other) {
            record = new Type(*(other.record));
            key = take_key_address_func(record);
        }

        Element& operator=(const Element& other) {
            delete record;
            record = new Type(*(other.record));
            key = take_key_address_func(record);
            return *this;
        }
    };

    // Just to unify the interface of all implementations
    template <typename Key, typename Type, typename iterator>
    class _map {
    public:
        _map() = default;
        virtual ~_map() = default;

        // This data structure does not support copy and move
        _map(const _map&) = delete;
        _map& operator=(const _map&) = delete;
        _map(_map&&) = delete;
        _map& operator=(_map&&) = delete;

        virtual void clear() = 0;
        virtual bool empty() const = 0;
        virtual size_t size() const = 0;

        virtual iterator insert(const Type& _record) = 0;
        virtual size_t erase(const Key& _key) = 0;
        virtual iterator find(const Key& _key) const = 0;

        virtual Type& at(const Key& _key) = 0;
        virtual Type& operator[](const Key& _key) = 0;

        virtual iterator begin() const = 0;
        virtual iterator end() const = 0;
    };
}

#endif // MAP_INTERFACE_HPP