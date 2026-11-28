//TODO: 怎么调整拉链法中数组的大小, 以保证链表的长度在2~8
//TODO: 线性探测法, 要求数组使用率在[1/8, 1/2] 
//TODO: 插入/删除 --> 查找

#include <iostream>
#include "AutoHash.hpp"
#include "HashTable_linked.hpp"

int main()
{
    // AutoHash<std::string> a;
    // std::cout << a("abc") << std::endl;
    // std::cout << a("aac") << std::endl;
    // std::cout << a("cba") << std::endl;
    //
    // std::cout << AutoHash<int>{}(123) << std::endl;

    HashTable_linked<int, std::string> hash0;
    hash0.insert(12, "abc");
    hash0.insert(1212, "abc");
    hash0.insert(12, "cba");

    return 0;
}
