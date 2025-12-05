#include "gdt.h"

GlobalDescriptorTable::GlobalDescriptorTable()
    : nullSegmentSelector(0, 0, 0), unusedSegmentSelector(0, 0, 0),
      codeSegmentSelector(0, 64 * 1024 * 1024, 0x9A),
      dataSegmentSelector(0, 64 * 1024 * 1024, 0x9A) {
  uint32_t i[2];
  i[0] = (uint32_t)this; // 这个指针应为32位的,这里clangd出现错误是正常的
  i[1] = sizeof(GlobalDescriptorTable) << 16;
  asm volatile(
      "lgdt(%0)"
      :
      : "p"(
          ((uint8_t *)i) +
          2)); // 这里asm表示其后括号内的为内嵌汇编代码,volatile告诉编译器不要优化代码，而是直接保留源代码
               // 插入一行汇编指令告诉cpu使用该gpt表
               // lgdt指令将gdt的入口装入寄存器GDTR
}

GlobalDescriptorTable::~GlobalDescriptorTable() {}

uint16_t GlobalDescriptorTable::getDataSegmentSelector() {
  return (uint8_t *)&dataSegmentSelector - (uint8_t *)this;
}
uint16_t GlobalDescriptorTable::getCodeSegmentSelector() {
  return (uint8_t *)&codeSegmentSelector - (uint8_t *)this;
}

GlobalDescriptorTable::SegmentDescriptor::SegmentDescriptor(uint32_t base,
                                                            uint32_t limit,
                                                            uint8_t flags) {
  uint8_t *target = (uint8_t *)this;
  if (limit <= 65536) // 若是16位以下的
  {
    target[6] = 0x40;
  } else {
    if ((limit & 0xFFF) != 0xFFF)
      limit = (limit >> 12) - 1;
    else
      limit = limit >> 12;
    target[6] = 0xC0;
  }
  target[0] = limit & 0xFF;
  target[1] = (limit >> 8) & 0xFF;
  target[6] |= (limit >> 16) & 0xF;

  target[2] = base & 0xFF;
  target[3] = (base >> 8) & 0xFF;
  target[4] = (base >> 16) & 0xFF;
  target[7] = (base >> 24) & 0xFF;

  target[5] = flags;
}

uint32_t GlobalDescriptorTable::SegmentDescriptor::Base() {
  uint8_t *target = (uint8_t *)this;
  uint32_t result = target[7];
  result = (result << 8) + target[4];
  result = (result << 8) + target[3];
  result = (result << 8) + target[2];
}

uint32_t GlobalDescriptorTable::SegmentDescriptor::Limit() {
  uint8_t *target = (uint8_t *)this;
  uint32_t result = target[3];
}
