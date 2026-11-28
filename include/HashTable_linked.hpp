/***********************************************************************************************************************
* @file: HashTable_linked.hpp
* @brief: 拉链法散列表
* @date: 2026-11-26
* @update: 
* @author: lightningLW
***********************************************************************************************************************/
#ifndef __HASHTABLE_LINKED_HPP__
#define __HASHTABLE_LINKED_HPP__

#include "AutoHash.hpp"

template <typename Key, typename Value, typename Hash = AutoHash<Key>>
class HashTable_linked {
public:                                 //声明类型
    struct Node {
        Key key;
        Value value;
        Node* next;
    }; //!struct Node
private:
    Hash hasher;
    size_t size;
    Node* data;

    /*
     * @brief: 插入数据到哈希表
     * @param key: 键值
     * @param val: 值
    */
    void _insert(const Key& key, const Value& val);
    //TODO: 重新调整数组长度
    size_t _resize(size_t new_size);
    //TODO: 查找
    Node* _find(const Key& key) const;
    //TODO: 删除
    bool _remove(const Key& key);
public:
    /*
     * @brief: 默认构造函数
     * @param _size: 散列表的默认长度
    */
    HashTable_linked(size_t _size = 31);
}; //!class HashTable_linked

#endif //!__HASHTABLE_LINKED_HPP__

template <typename Key, typename Value, typename Hash>
HashTable_linked<Key, Value, Hash>::HashTable_linked(size_t _size) : size(_size)
{
    data = new Node[size];
}
