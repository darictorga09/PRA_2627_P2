#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <list>
#include <string>
#include "Dict.h"
#include "TableEntry.h"

template <typename V>
class HashTable : public Dict<V> {

    private:
        int n;
        int max;
        std::list<TableEntry<V>>* table;

        int h(std::string key) {
            int sum = 0;
            for (size_t i = 0; i < key.size(); ++i) {
                sum += int(key.at(i));
            }
            return sum % max;
        }

    public:
        HashTable(int size) {
            table = new std::list<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        ~HashTable() {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        void insert(std::string key, V value) override {
            int pos = h(key);
            for (const auto& entry : table[pos]) {
                if (entry.key == key) {
                    throw std::runtime_error("Key '" + key + "' already exists!");
                }
            }
            table[pos].push_front(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int pos = h(key);
            for (const auto& entry : table[pos]) {
                if (entry.key == key) {
                    return entry.value;
                }
            }
            throw std::runtime_error("Key '" + key + "' not found!");
        }

        V remove(std::string key) override {
            int pos = h(key);
            for (auto it = table[pos].begin(); it != table[pos].end(); ++it) {
                if (it->key == key) {
                    V val = it->value;
                    table[pos].erase(it);
                    n--;
                    return val;
                }
            }
            throw std::runtime_error("Key '" + key + "' not found!");
        }

        int entries() override {
            return n;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            out << "==============\n\n";
            for (int i = 0; i < th.max; ++i) {
                out << "== Cubeta " << i << " ==\n\n";
                out << "List => [";
                if (!th.table[i].empty()) {
                    out << "\n";
                    for (const auto& entry : th.table[i]) {
                        out << "  " << entry << "\n";
                    }
                }
                out << "]\n\n";
            }
            out << "==============\n";
            return out;
        }
};

#endif
