/***********************************************************************************************************************
* @file: AutoHash.hpp
* @brief: 计算不同类型的哈希值, std::hash作为通用类型兜底
* @date: 2026-11-24
* @update: 2026-11-26
* @author: lightningLW
***********************************************************************************************************************/
#ifndef __AUTOHASH_HPP__
#define __AUTOHASH_HPP__

#include <functional>

template <typename T, typename = void>
struct AutoHash {
    size_t operator()(const T& key) const
    {
        return std::hash<T>{}(key);
    }
}; //!struct AutoHash 主模板

//偏特化: 整数类型
template <typename T>
struct AutoHash<T, typename std::enable_if<std::is_integral<T>::value>::type> {
    size_t operator()(const T key, uint64_t mod = 131) const
    {
        return std::abs(key) % mod;
    }
}; //!struct AutoHash 整数类型

//偏特化: 浮点数类型
template <typename T>
struct AutoHash<T, typename std::enable_if<std::is_floating_point<T>::value>::type> {
    size_t operator()(const T key, uint64_t mod = 131) const
    {
        if (key == static_cast<T>(0.0))
        {
            return 0;
        }
        uint64_t bits = 0;
        std::memcpy(&bits, &key, sizeof(T) <= sizeof(uint64_t) ? sizeof(T) : sizeof(uint64_t));
        return AutoHash<T>{}(key, mod);
    }
}; //!struct AutoHash 浮点类型

//偏特化: 字符串类型
template <typename T>
struct AutoHash<T, typename std::enable_if<std::is_same<T, std::string>::value || std::is_same<T, const char*>::value>::type> {
    size_t operator()(const T& key, uint64_t BASE = 31, uint64_t MOD = 131) const
    {
        size_t hash_val = 0;
        for (char c : key)
        {
            hash_val = (hash_val * BASE + static_cast<uint64_t>(c)) % MOD;
        }
        return hash_val;
    }
}; //struct AutoHash 字符串类型

#endif //!__AUTOHASH_HPP__
