#pragma once

#include <safe-ui/safe_ui.hpp>
#include <iostream>

template <typename T>
class NativeNvm {
public:
    explicit NativeNvm(std::iostream &file_stream) : s_(file_stream) {}

    bool load(T &config) {
        s_.clear();
        s_.seekg(0, std::ios::beg);
        if (!s_) return false;
        s_.read(reinterpret_cast<char *>(&config), static_cast<std::streamsize>(sizeof(T)));
        return s_.gcount() == static_cast<std::streamsize>(sizeof(T)) && s_.good();
    }

    bool save(const T &config) {
        s_.clear();
        s_.seekp(0, std::ios::beg);
        if (!s_) return false;
        s_.write(reinterpret_cast<const char *>(&config), static_cast<std::streamsize>(sizeof(T)));
        s_.flush();
        return s_.good();
    }

private:
    std::iostream &s_;
};