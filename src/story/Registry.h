#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <type_traits>

#include "core/Errors.h"

namespace rpg {

// 字串 → 物件 的通用工廠。Effect 與 Item 都用它，
// 讓劇本檔寫 "trust+1" 就能生出對應的行為物件。
template <typename T>
class Registry {
public:
    template <typename U>
    void reg(const std::string& key) {
        static_assert(std::is_base_of<T, U>::value, "U 必須繼承 T");
        makers_[key] = [](const std::string& arg) -> std::unique_ptr<T> {
            return std::make_unique<U>(arg);
        };
    }

    std::unique_ptr<T> make(const std::string& key,
                            const std::string& arg) const {
        auto it = makers_.find(key);
        if (it == makers_.end()) throw UnknownKey(key);
        return it->second(arg);
    }

    bool has(const std::string& key) const {
        return makers_.find(key) != makers_.end();
    }

private:
    using Maker = std::function<std::unique_ptr<T>(const std::string&)>;
    std::map<std::string, Maker> makers_;
};

} // namespace rpg
