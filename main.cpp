//TODO: 怎么调整拉链法中数组的大小, 以保证链表的长度在2~8
//TODO: 线性探测法, 要求数组使用率在[1/8, 1/2] 
//TODO: 插入/删除 --> 查找

#include <iostream>
#include "AutoHash.hpp"
#include "HashTable_linked.hpp"
#include "HashTable_position.hpp"

int main()
{

#if 0 //拉链法
    HashTable_linked<int, std::string> hash0(11);
    hash0.insert(12, "abc");
    hash0.insert(1212, "abc");
    hash0.insert(13, "vba");
    hash0.insert(15, "aba");
    hash0.insert(23, "iba");

    hash0.print();
    hash0.remove(23);
    hash0.print();
#endif //!@拉链法

    //开放式定位法
    HashTable_position<int, std::string> hash1(11);
    hash1.insert(1, "liwei1");
    hash1.insert(2, "liwei2");
    hash1.insert(2, "liwei_");

    // hash1[2] = "text";
    std::cout << hash1[1] << std::endl;

    hash1.print();

    return 0;
}
