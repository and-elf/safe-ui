#ifndef SAFE_UI_HPP
#define SAFE_UI_HPP

#include <cstdint>
#include <cstddef>
#include <type_traits>

namespace safe_ui {

// Simple ParamRange for numeric types
struct ParamRange {
    int64_t min = 0;
    int64_t max = 0;
    int64_t step = 1;
    ParamRange() {}
    ParamRange(int64_t a, int64_t b, int64_t s) : min(a), max(b), step(s) {}
};

enum class ItemKind : uint8_t { Menu, Submenu, Param };

struct MenuItem {
    ItemKind kind;
    const char* label;
    // For params
    size_t offset = 0;
    size_t size = 0;
    ParamRange range;
};

// Factory helpers (minimal, header-only)
inline MenuItem menu(const char* label) {
    MenuItem m; m.kind = ItemKind::Menu; m.label = label; return m;
}
inline MenuItem submenu(const char* label) {
    MenuItem m; m.kind = ItemKind::Submenu; m.label = label; return m;
}

// param helper that accepts pointer-to-member and computes offset and size
template <typename T, typename MemberT>
inline MenuItem param(const char* label, MemberT T::*member, ParamRange range = ParamRange{}) {
    MenuItem m;
    m.kind = ItemKind::Param;
    m.label = label;
    // Compute offset of member within T using pointer-to-member.
    // This pattern is used for embedded projects; it yields a byte offset.
    const T* tnull = reinterpret_cast<const T*>(0);
    const MemberT* member_addr = &(tnull->*member);
    m.offset = reinterpret_cast<std::uintptr_t>(member_addr) - reinterpret_cast<std::uintptr_t>(tnull);
    m.size = sizeof(MemberT);
    m.range = range;
    return m;
}

// Utility to write a value into the config base pointer at offset
template <typename MemberT>
inline void write_member(void* base, size_t offset, MemberT value) {
    uint8_t* ptr = reinterpret_cast<uint8_t*>(base) + offset;
    MemberT* dst = reinterpret_cast<MemberT*>(ptr);
    *dst = value;
}

// Utility to read a value
template <typename MemberT>
inline MemberT read_member(void* base, size_t offset) {
    uint8_t* ptr = reinterpret_cast<uint8_t*>(base) + offset;
    MemberT* src = reinterpret_cast<MemberT*>(ptr);
    return *src;
}

} // namespace safe_ui

#endif // SAFE_UI_HPP
