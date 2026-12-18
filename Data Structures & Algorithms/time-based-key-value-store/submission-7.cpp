#include <unordered_map>

namespace rg = std::ranges;
namespace vs = std::views;

class TimeMap {
public:
    TimeMap() {
        
    }
    
    void set(string key, string value, int timestamp) {
        lookup[key].emplace_back(timestamp, std::move(value));
    }
    
    string get(string key, int timestamp) {
        if (auto it = lookup.find(key); it != lookup.end()) {
            auto& values = it->second;
            auto res = rg::upper_bound(values, timestamp, {}, &Value::timestamp);
            if (res == values.begin()) return "";
            return (res-1)->value;
        }
        return "";
    }
    private:
    struct Value {
        int timestamp;
        string value;
    };
    struct TransHash {
        using is_transparent = void;

        std::size_t operator()(std::string_view a) const noexcept {
            return std::hash<std::string_view>{}(a);
        }
    };
    unordered_map<string, vector<Value>, TransHash, std::equal_to<>> lookup;
};
