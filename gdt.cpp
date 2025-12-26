#include "gdt.h"

GlobalDescriptorTable::GlobalDescriptorTable()
    : nullSegmentSelector(0, 0, 0),
      unusedSegmentSelector(0, 0, 0), // 空段和未使用段都传入空值
      codeSegmentSelector(0, 64 * 1024 * 1024,
                          0x9A), // 代码段段大小为64M type=0x9A= 1001 1010
      dataSegmentSelector(0, 64 * 1024 * 1024,
                          0x92) // 数据段段大小为64M type=0x92= 1001 0010
{
  uint32_t i[2];
  i[1] = (uint32_t)(uint64_t)this;            // i[1]存放GDT的首地址
  i[0] = sizeof(GlobalDescriptorTable) << 16; // i[0]的高16位存放GDT的大小
  asm volatile("lgdt (%0)" : : "p"(((uint8_t *)i) + 2));
  // 以GDT的大小和GDT的首地址的低16位作为GDT的地址
  // 这里asm表示其后括号内的为内嵌汇编代码,volatile告诉编译器不要优化代码，而是直接保留源代码
  // 插入一行汇编指令告诉cpu使用该gpt表
  // lgdt指令将gdt的入口装入寄存器GDTR
}

GlobalDescriptorTable::~GlobalDescriptorTable() {}

// 获取以字节为单位的偏移量
uint16_t GlobalDescriptorTable::getDataSegmentSelector() {
  return (uint8_t *)&dataSegmentSelector - (uint8_t *)this;
}
uint16_t GlobalDescriptorTable::getCodeSegmentSelector() {
  return (uint8_t *)&codeSegmentSelector - (uint8_t *)this;
}

// SegmentDescriptor初始化段描述符号
// 接受三个参数   高位<-------------------------------------------------低位
// 32位的base                  base_vhi 8 |    base_hi 8 |  base_lo 16 |
// 32位的limit    (低4位)flags_limit_hi 4 |  limit_lo 16 |          12 |
// 8位的flags                                                   type 8 |
GlobalDescriptorTable::SegmentDescriptor::SegmentDescriptor(uint32_t base,
                                                            uint32_t limit,
                                                            uint8_t flags) {
  // 获取描述符首地址
  uint8_t *target = (uint8_t *)this;
  // 如果段的字节数字小于这个值，则最小单位是字节，否则为页
  if (limit <= 65536) {
    // 设置flags_limit_hi字段
    // 最小单位为字节 G=0
    target[6] = 0x40;
    // 设置(G=0)(D/B=1)0100 0000
    // 低4位是limit的部分，这里先要设置的是高4位,这里关键是设置了G为0,D/B设置为1即设置32位段

  } else {
    // 最小单位设置为页 G=1
    target[6] = 0xC0; // 设置(G=1)(D/B=1)1100 0000 ,这里关键是设置了G为1
    // 如果最后4KB不足则需要缺失一页
    // 将limit转化为4KB的页面数
    if ((limit & 0xFFF) != 0xFFF)
      limit = (limit >> 12) - 1;
    else
      limit = limit >> 12;
  }
  // limit右移12位后得到20位的limit
  // limit字段低8位取limit的后8位

  target[0] = limit & 0xFF;        // 取低8位(第一个字节) limit_io的低8位
  target[1] = (limit >> 8) & 0xFF; // 取9～16位(第二个字节) limit_io的高8位
  target[6] |= (limit >> 16) &
               0xF; // 取limit的第17~20位(半字节) 设置flags_limit_hi中limit部分

  target[2] = base & 0xFF;         // 取base的低8位(第一个字节) base_io的低8位
  target[3] = (base >> 8) & 0xFF;  // 取base的9~16位(第二个字节) base_io的高8位
  target[4] = (base >> 16) & 0xFF; // 取base的17~24位(第三个字节) base_hi
  target[7] = (base >> 24) & 0xFF; // base_vhi 8位(1字节)

  target[5] = flags; //               type 8位
}

uint32_t GlobalDescriptorTable::SegmentDescriptor::Base() {
  // 获取当前对象的首地址
  uint8_t *target = (uint8_t *)this;
  // 从最高位开始获取，并进行左移,获得整个base
  uint32_t result = target[7];
  result = (result << 8) + target[4];
  result = (result << 8) + target[3];
  result = (result << 8) + target[2];
  return result;
}

uint32_t GlobalDescriptorTable::SegmentDescriptor::Limit() {
  // 这里原理与上面相同，返回的是Limit
  uint8_t *target = (uint8_t *)this;
  uint32_t result = target[6] & 0xF;
  result = (result << 8) + target[1];
  result = (result << 8) + target[0];
  if ((target[6] & 0xC0) == 0xC0)
    result = (result << 12) | 0xFFF;
  return result;
}
