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
#include <functional>

template <typename Key, typename Value, typename Hash = AutoHash<Key>>
class HashTable_linked {
public:                                 //声明类型
    struct Node {
        Key key;
        Value value;
        Node* next;
        Node(const Key& _key = {}, const Value& _value = {}) : key(_key), value(_value), next(nullptr) {}
    }; //!struct Node
private:
    Hash hasher;
    size_t size;
    Node** data;

    //TODO: 重新调整数组长度
    size_t _resize(size_t new_size);
    //TODO: 删除
    bool _remove(const Key& key);
    /*
     * @brief: 遍历当前链表
     * @param fiirst: 链表的头
     * @param key: 输入的key, 用于与链表中元素比较
     * @func: 执行的操作
     * return std::pair: first: func返回的bool; second: 当前节点 
    */
    std::pair<bool, Node*> _traverseLink(Node* first, const Key& key, std::function<bool(const Key&, const Key&)> func = std::equal_to<Key>()) const;
public:
    /*
     * @brief: 默认构造函数
     * @param _size: 散列表的默认长度
    */
    HashTable_linked(size_t _size = 31);

    /*
     * @brief: 插入数据到哈希表
     * @param key: 键值
     * @param val: 值
    */
    void insert(const Key& key, const Value& val);
    
    /*
     * @brief: 根据键值查找
     * @param key: 键值
     * @return Node*: 返回对应键值key的节点, 失败返回nullptr;
    */
    Node* find(const Key& key) const;
}; //!class HashTable_linked

#endif //!__HASHTABLE_LINKED_HPP__

template <typename Key, typename Value, typename Hash>
HashTable_linked<Key, Value, Hash>::HashTable_linked(size_t _size) : size(_size)
{
    data = new Node*[size]{};
}

template <typename Key, typename Value, typename Hash>
void HashTable_linked<Key, Value, Hash>::insert(const Key& key, const Value& value)
{
    size_t idx = hasher(key) % size;
    if (data[idx] == nullptr)
    {
        data[idx] = new Node{key, value};
    }
    else
    {
        std::pair<bool, Node*>  res = _traverseLink(data[idx], key);
        if (res.first == true)
        {
            res.second->value = value;
        }
        else
        {
            Node* newNode = new Node{key, value};
            res.second->next = newNode;
        }
    }
}

template <typename Key, typename Value, typename Hash>
std::pair <bool, typename HashTable_linked<Key, Value, Hash>::Node*> HashTable_linked<Key, Value, Hash>::_traverseLink(Node* first, const Key& key, std::function<bool(const Key&, const Key&)> func) const
{
    Node* curNode = first;
    Node* preNode = first;
    while (curNode != nullptr)
    {
        if (func(curNode->key, key))
        {
            //找到键值相等的点
            return std::make_pair(true, curNode);
        }
        preNode = curNode;
        curNode = curNode->next;
    }
    return std::make_pair(false, preNode);
}

template <typename Key, typename Value, typename Hash>
typename HashTable_linked<Key, Value, Hash>::Node* HashTable_linked<Key, Value, Hash>::find(const Key& key) const
{
    size_t idx = hasher(key) % size;
    if (data[idx] == nullptr)
    {
        return nullptr;
    }
    else
    {
        auto res =  _traverseLink(data[idx], key);
       if (res.first == true)
       {
           return res.second;
       }
       else
       {
           return nullptr;
       }
    }
}
