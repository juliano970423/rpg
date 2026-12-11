#pragma once

#include <stdexcept>
#include <string>

namespace rpg {

// 劇本檔解析錯誤：一定要帶檔名與行號，否則寫手會找不到錯在哪。
class ScriptError : public std::runtime_error {
public:
    ScriptError(const std::string& file, int line, const std::string& message)
        : std::runtime_error(file + ":" + std::to_string(line) + ": " + message),
          file_(file), line_(line) {}

    const std::string& file() const noexcept { return file_; }
    int line() const noexcept { return line_; }

private:
    std::string file_;
    int line_;
};

class SaveError : public std::runtime_error {
public:
    explicit SaveError(const std::string& what) : std::runtime_error(what) {}
};

class BalanceError : public std::runtime_error {
public:
    explicit BalanceError(const std::string& key)
        : std::runtime_error("balance.txt 缺少數值: " + key) {}
};

class UnknownKey : public std::runtime_error {
public:
    explicit UnknownKey(const std::string& key)
        : std::runtime_error("未知的指令或效果: " + key) {}
};

} // namespace rpg
