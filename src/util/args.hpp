#pragma once

#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace gravecover::util {

class args {
public:
    args(int argc, char** argv) {
        for (int i = 1; i < argc; ++i) {
            const std::string_view k = argv[i];
            if (!k.starts_with("--")) {
                pos_.push_back(std::string{k});
                continue;
            }
            if (i + 1 >= argc) {
                throw std::invalid_argument("missing value for argument: " + std::string{k});
            }
            kv_.emplace(std::string{k.substr(2)}, std::string{argv[++i]});
        }
    }

    [[nodiscard]] bool has(const std::string& key) const {
        return kv_.contains(key);
    }

    [[nodiscard]] const std::string& get(const std::string& key) const {
        const auto it = kv_.find(key);
        if (it == kv_.end()) {
            throw std::invalid_argument("missing required argument --" + key);
        }
        return it->second;
    }

private:
    std::unordered_map<std::string, std::string> kv_;
    std::vector<std::string> pos_;
};

} // namespace gravecover::util
