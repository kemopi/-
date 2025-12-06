#include "types.h"
#ifndef __GDT_H
#define __GDT_H

class GlobalDescriptorTable {
public:
  // 段描述符
  class SegmentDescriptor {
    // limit 20位  base 32位  type 4位
  private:                  // 总大小64位 8字节
    uint16_t limit_lo;      // limit   0~15部分 16位
    uint16_t base_lo;       // base   16~31部分 16位
    uint8_t base_hi;        // base   32~39部分  8位
    uint8_t type;           // type   40~43      4位
                            // C中没有半字节的整型,这里剩下的4位分别是
                            // 44:S(1位) 45~46:DPL(2位) 47:P(1位)
    uint8_t flags_limit_hi; // limit  48~51部分  4位  limit限高 剩下4位是
                            // 52:AVL(1位) 53:L(1位) 54:D/B(1位) 55:G(1位)
    uint8_t base_vhi;       // base   56~63部分  8位

  public:
    // 构造函数部分
    SegmentDescriptor(uint32_t base, uint32_t limit, uint8_t type);
    // 传入的两个方法
    uint32_t Base();
    uint32_t Limit();

  } __attribute__((
      packed)); // 使用gcc的__attribute__特性 packed
                // 告诉编译器按实际占用字节数字进行对齐,不进行优化,这保证的结构体按预期排列gdt表,以满足x86格式.我们需要手动访问内存，因而要严格按照规定的顺序定义变量
  SegmentDescriptor nullSegmentSelector;   // 空段
  SegmentDescriptor unusedSegmentSelector; // 未使用段
  SegmentDescriptor codeSegmentSelector;   // 代码段
  SegmentDescriptor dataSegmentSelector;   // 数据段

public:
  GlobalDescriptorTable();
  ~GlobalDescriptorTable();

  // 两个get函数返回代码段(Code)和数据段(Data)相对于GDT表地址的偏移量
  uint16_t getCodeSegmentSelector();
  uint16_t getDataSegmentSelector();
};

#endif
