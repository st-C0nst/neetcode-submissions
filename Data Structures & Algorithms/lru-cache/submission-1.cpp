class LRUCache {
public:
    LRUCache(int capacity) : m_capacity{capacity} {  }
    
    int get(int key) {
        if (auto res = find_node(key); res) {
            return (*res)->value;
        }
        return -1;
    }
    
    void put(int key, int value) {
        if (auto res = find_node(key); res) {
            auto node = *res;
            node->value = value;
            return;
        }

        m_lru_queue.push_front({key,value});
        m_entries[key] = m_lru_queue.begin();
        ++m_size;
        shrink_to_capacity();
    }
private:
    const int m_capacity{};
    int m_size{};
    using Key = int;
    using Value = int;
    struct Entry {
        Key key;
        Value value;
    };
    using LRUQueue = std::list<Entry>;
    LRUQueue m_lru_queue;
    std::unordered_map<Key, LRUQueue::iterator> m_entries;

    std::optional<LRUQueue::iterator> find_node(Key key) {
        if (auto it = m_entries.find(key); it != m_entries.end()) {
            auto node = it->second;
            m_lru_queue.splice(m_lru_queue.begin(), m_lru_queue, node);
            return it->second;
        }
        return {};
    }

    void shrink_to_capacity() {
        if (m_size <= m_capacity) return;

        auto node = m_lru_queue.back();
        m_entries.erase(node.key);
        m_lru_queue.pop_back();
    }

};
