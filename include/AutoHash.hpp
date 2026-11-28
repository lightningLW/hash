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
    size_t operator()(const T& key) const
    {
        uint64_t x = static_cast<uint64_t>(key);
        x ^= x >> 30;
        x *= 0xbf58476d1ce4e5b9ULL;
        x ^= x >> 27;
        x *= 0x94d049bb133111ebULL;
        x ^= x >> 31;
        return static_cast<size_t>(x);
    }
}; //!struct AutoHash 整数类型

//偏特化: 浮点数类型
template <typename T>
struct AutoHash<T, typename std::enable_if<std::is_floating_point<T>::value>::type> {
    size_t operator()(const T& key) const
    {
        //统一正负零的哈希值
        if (key == static_cast<T>(0.0))
        {
            return  0;
        }
        //安全读取浮点的二进制位(避免严格别名违规)
        uint64_t bits = 0;
        std::memcpy(&bits, &key, sizeof(T) <= sizeof(uint64_t) ? sizeof(T) : sizeof(uint64_t));
        //复用整数哈希
        return AutoHash<uint64_t>{}(bits);
    }
}; //!struct AutoHash 浮点类型

//偏特化: 字符串类型
template <typename T>
struct AutoHash<T, typename std::enable_if<std::is_same<T, std::string>::value || std::is_same<T, const char*>::value>::type> {
    size_t operator()(const T& str) const
    {
        const size_t BASE = 911382629;
        const size_t MOD = 1e9 + 7;
        size_t hash_val = 0;
        for (char c : str)
        {
            hash_val = (hash_val * BASE + static_cast<size_t>(static_cast<unsigned char>(c))) % MOD;
        }
        return hash_val;
    }
}; //struct AutoHash 字符串类型

#endif //!__AUTOHASH_HPP__
