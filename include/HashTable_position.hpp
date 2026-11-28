/***********************************************************************************************************************
* @file: HashTable_linked.hpp
* @brief: 开放式定位法散列表
* @date: 2026-11-26
* @update: 
* @author: lightningLW
***********************************************************************************************************************/
#ifndef __HASHTABLE_POSITION_HPP__
#define __HASHTABLE_POSITION_HPP__

#include "AutoHash.hpp"
#include "iostream"

template <typename Key, typename Value, typename Hash = AutoHash<Key>>
class HashTable_position {
public:
    struct Node {
        Key key;
        Value value;
        Node(const Key& _key = Key{}, const Value& _value = Value{}) : key(_key), value(_value) {}
    }; //!struct Node
private:
    enum class SlotType : uint8_t {
        EMPTY,              //节点为空
        OCCUPIED,           //节点中存在值
        TOMBSONE,           //节点曾经存在值
    }; //!enum class SlotType Hash hasher;
    size_t m_size;
    size_t cnt;
    Hash hasher;
    std::pair<SlotType, Node>* data;

    /*
     * @brief: 查找节点
     * @param key: 键值
     * @return size_t: 节点索引, 释放返回-1
    */
    size_t _find(const Key& key) const;

    /*
     * @brief: 插入新节点
     * @param key: 键值
     * @param value: 值
     * return size_t: 数组索引
    */
    size_t _insert(const Key& key, const Value& value);

    /*
     * @brief: 扩容2倍
    */
    void _2Capacity();
public:
    /*
     * @brief: 构造函数
     * @param _size: 数组大小
    */
    HashTable_position(size_t _size = 31);

    /*
     * @brief: 析构函数
    */
    ~HashTable_position();

    /*
     * @brief: 元素数量
    */
    size_t elemCnt() const
    {
        return cnt;
    }

    /*
     * @brief: 插入新节点
     * @param key: 键值
     * @param value: 值
     * return Value&: 值
    */
    Value& insert(const Key& key, const Value& value);

    /*
     * @brief: 重载操作符[]
     * @param key: 键值
     * @return Value&: 键值key对应的value
     * @note: 若键key不存在, 插入
    */
    Value& operator[](const Key& key);

    /*
     * @brief: 删除节点
     * @param key: 键值
     * @return bool: 是否删除成功
    */
    bool remove(const Key& key);

    /*
     * @brief: 打印节点信息
    */
    void print() const;

}; //!class HashTable_linked

template <typename Key, typename Value, typename Hash>
HashTable_position<Key, Value, Hash>::HashTable_position(size_t _size) : m_size(_size)
{
    cnt = 0;
    data = new std::pair<SlotType, Node>[m_size]{std::make_pair(SlotType::EMPTY, Node{})};
}

template <typename Key, typename Value, typename Hash>
HashTable_position<Key, Value, Hash>::~HashTable_position()
{
    delete [] data;
}

template <typename Key, typename Value, typename Hash>
void HashTable_position<Key, Value, Hash>::print() const
{
    for(size_t idx = 0; idx != m_size; ++idx)
    {
        if (data[idx].first == SlotType::OCCUPIED)
        {
            std::cout << idx << ": " << data[idx].second.key << data[idx].second.value << std::endl;
        }
    }
}

template <typename Key, typename Value, typename Hash>
size_t HashTable_position<Key, Value, Hash>::_insert(const Key &key, const Value &value)
{
    size_t idx = hasher(key) % m_size;
    size_t _idx = idx;
    while (true)
    {
        // if ((data + idx) == nullptr)
        if (data[idx].first == SlotType::EMPTY || data[idx].first == SlotType::TOMBSONE)
        {
            data[idx].second.key = key;
            data[idx].second.value = value;
            data[idx].first = SlotType::OCCUPIED;
            ++cnt;
            break;
        }
        else if (data[idx].first == SlotType::OCCUPIED && data[idx].second.key == key)
        {
            data[idx].second.value = value;
            break;
        }
        ++idx;
        if (_idx == idx)
        {
            std::cerr << __FUNCTION__ << " 插入失败!\n";
            break;
        }
        if (idx == m_size)
        {
            idx = 0;
        }
    }

    double rate = (double)cnt / (double) m_size;
    if (rate > 0.5)
    {
        _2Capacity();
    }
    return idx;
}

template <typename Key, typename Value, typename Hash>
Value& HashTable_position<Key, Value, Hash>::insert(const Key &key, const Value &value)
{
    size_t idx = _insert(key, value);
    return data[idx].second.value;
}

template <typename Key, typename Value, typename Hash>
size_t HashTable_position<Key, Value, Hash>::_find(const Key &key) const
{
    size_t idx = hasher(key) % m_size;
    while (idx != m_size)
    {
        if (data[idx].first == SlotType::EMPTY)
        {
            idx = -1;
            break;
        }
        if (data[idx].first == SlotType::OCCUPIED && data[idx].second.key == key)
        {
            break;
        }
        ++idx;
    }
    if (idx == m_size)
    {
        return -1;
    }
    else
    {
        return idx;
    }
}


template <typename Key, typename Value, typename Hash>
Value& HashTable_position<Key, Value, Hash>::operator[](const Key &key)
{
    size_t idx = _find(key);
    if (idx == -1)      //查找失败
    {
        idx = _insert(key, Value{});
        return data[idx].second.value;
    }
    else                //查找成功
    {
        return data[idx].second.value;
    }
}

template <typename Key, typename Value, typename Hash>
bool HashTable_position<Key, Value, Hash>::remove(const Key &key)
{
    size_t idx = _find(key);
    if (idx == -1)
    {
        return false;
    }
    else
    {
        --cnt;
        data[idx].first = SlotType::TOMBSONE;
        return true;
    }
}

template <typename Key, typename Value, typename Hash>
void HashTable_position<Key, Value, Hash>::_2Capacity()
{
    auto _data = data;
    m_size *= 2;
    cnt = 0;
    data = new std::pair<SlotType, Node>[m_size]{std::make_pair(SlotType::EMPTY, Node{})};
    for (size_t _idx = 0; _idx != m_size / 2; ++_idx)
    {
        if (_data[_idx].first == SlotType::OCCUPIED)
        {
            // size_t idx = hasher(_data[_idx].second.key) % (size);
            _insert(_data[_idx].second.key, _data[_idx].second.value);
        }
    }
}
#endif //!__HASHTABLE_POSITION_HPP__
