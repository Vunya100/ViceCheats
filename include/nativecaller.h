// Minimal native caller using the ViceHook export pointers resolved at runtime in main.cpp.
#pragma once
#include <cstdint>
#include <cstring>
#include <type_traits>
#include "types.h"

namespace vh {
extern void (*pNativeInit)(uint64_t);
extern void (*pNativePush64)(uint64_t);
extern uint64_t* (*pNativeCall)();

template <typename T>
inline void push(const T& v) {
    static_assert(sizeof(T) <= 16, "an argument is one or two cells");
    if constexpr (std::is_same_v<T, bool>) {
        pNativePush64(v ? 1 : 0);
    } else if constexpr (sizeof(T) <= 8) {
        uint64_t c = 0;
        std::memcpy(&c, &v, sizeof(T));
        pNativePush64(c);
    } else {
        uint64_t c[2] = {0, 0};
        std::memcpy(c, &v, sizeof(T));
        pNativePush64(c[0]);
        pNativePush64(c[1]);
    }
}

template <typename R, typename... A>
inline R invoke(uint64_t id, A... args) {
    pNativeInit(id);
    (push(args), ...);
    uint64_t* ret = pNativeCall();
    if constexpr (!std::is_void_v<R>) {
        R out{};
        if constexpr (std::is_same_v<R, bool>) {
            out = (ret[0] & 0xFF) != 0;
        } else {
            std::memcpy(&out, ret, sizeof(R));
        }
        return out;
    }
}
}  // namespace vh
