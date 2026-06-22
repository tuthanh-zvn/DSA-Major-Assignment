#ifndef IMPLEMENTATION_CONFIG_HPP
#define IMPLEMENTATION_CONFIG_HPP

#include <chrono>
#include <fstream>
#include <type_traits> // for std::conditional
#include <string>

#include "Sequentialmap.hpp"
#include "Linkedmap.hpp"
#include "AVLtreemap.hpp"

// Define Implementation in compile

#define STR(x) #x
#define REF(x) STR(x)
#define RREF(x) REF(x)

constexpr bool compile_time_strcmp(const char* a, const char* b) {
    return *a == *b && (*a == '\0' || *b == '\0' || compile_time_strcmp(a + 1, b + 1));
}

namespace STLlike {
#if TIMING==1
    std::string file_path = []() -> std::string {
        if (compile_time_strcmp(REF(Implementation), STR(SequentialMap)))
            return "SequentialMap-Log.txt";
        else if (compile_time_strcmp(REF(Implementation), STR(LinkedMap)))
            return "LinkedMap-Log.txt";
        else if (compile_time_strcmp(REF(Implementation), STR(AVLTreeMap)))
            return "AVLTreeMap-Log.txt";
        else return "";
        }();

    std::ofstream file(RREF(LogDir) + file_path, std::ios::out);

    template <typename Key, typename Type> class MapTimer {
    public:
        using Implementation = Implementation<Key, Type>;
        using ImplIterator = typename std::conditional <compile_time_strcmp(REF(Implementation), STR(SequentialMap)), SSS::Iterator<Key, Type>, typename std::conditional<compile_time_strcmp(REF(Implementation), STR(LinkedMap)), LSS::Iterator<Key, Type>, typename std::conditional<compile_time_strcmp(REF(Implementation), STR(AVLTreeMap)), AVLTree::Iterator<Key, Type>, SSS::Iterator<Key, Type>>::type>::type>::type;

        struct TimingLog {
            std::string function;

        private:
            std::chrono::time_point<std::chrono::steady_clock> start, end;
            std::chrono::duration<int64_t, std::nano> duration;

        public:
            TimingLog(std::string _function) : function(_function) {
                start = std::chrono::steady_clock::now();
            }

            ~TimingLog() {
                end = std::chrono::steady_clock::now();
                duration = std::chrono::duration_cast<std::chrono::duration<int64_t, std::nano>>(end - start);

                if (file.is_open()) {
                    file << function << "," << duration.count() << "\n";
                }
            }
        };

        Implementation Map;

        MapTimer() : Map() {};
        ~MapTimer() {
            file.close();
        }

        MapTimer(const MapTimer&) = delete;
        MapTimer& operator=(const MapTimer&) = delete;
        MapTimer(MapTimer&&) = delete;
        MapTimer& operator=(MapTimer&&) = delete;

        void clear() {
            Map.clear();
        }

        bool empty() const {
            return Map.empty();
        }

        size_t size() const {
            return Map.size();
        }

        ImplIterator insert(const Type& _record) {
            TimingLog timer("insert");
            return Map.insert(_record);
        }

        size_t erase(const Key& _key) {
            TimingLog timer("erase");
            return Map.erase(_key);
        }

        ImplIterator find(const Key& _key) const {
            TimingLog timer("find");
            return Map.find(_key);
        }

        Type& at(const Key& _key) {
            TimingLog timer("at");
            return Map.at(_key);
        }

        Type& operator[](const Key& _key) {
            TimingLog timer("[]");
            return Map[_key];
        }

        ImplIterator begin() const {
            return Map.begin();
        }

        ImplIterator end() const {
            return Map.end();
        }
    };
#endif // TIMING==1

    // Choose implementation for this demo:
    template <typename Key, typename Type> using Map =
#if TIMING==0
        Implementation<Key, Type>
#elif TIMING==1
        MapTimer<Key, Type>
#endif
        ;

}

#endif // IMPLEMENTATION_CONFIG_HPP