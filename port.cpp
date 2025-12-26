#include "port.h"
Port::Port(uint16_t portnumber) { this->portnumber = portnumber; }
Port::~Port() {}

Port8Bit::Port8Bit(uint16_t portnumber) : Port(portnumber) {}
Port8Bit::~Port8Bit() {}
void Port8Bit::Write(uint8_t data) {
  // 8bit(byte)写入,以下插入的汇编代码几乎没有区别，只是操作数大小不同   8bit-b
  // 16bit-w 32bit-l
  __asm__ volatile("outb %0, %1" : : "a"(data), "Nd"(portnumber));
}
uint8_t Port8Bit::Read() {
  // 读取的值存放在result中
  uint8_t result;
  // 8bit(byte)读,以下插入的汇编代码几乎没有区别，只是操作数大小不同   8bit-b
  // 16bit-w 32bit-l
  __asm__ volatile("inb %1, %0" : "=a"(result) : "Nd"(portnumber));
  return result;
}

Port8BitSlow::Port8BitSlow(uint16_t portnumber) : Port8Bit(portnumber) {}
Port8BitSlow::~Port8BitSlow() {}
// 8bit慢写，其区别是加入了一些无用的指令来消耗时钟周期，为指令执行添加一些延迟
void Port8BitSlow::Write(uint8_t data) {
  __asm__ volatile("outb %0, %1\njmp 1f\n1:jmp 1f\n1:"
                   :
                   : "a"(data), "Nd"(portnumber));
}

Port16Bit::Port16Bit(uint16_t portnumber) : Port(portnumber) {}
Port16Bit::~Port16Bit() {}
void Port16Bit::Write(uint16_t data) {
  // 16bit(字word)写
  __asm__ volatile("outw %0, %1" : : "a"(data), "Nd"(portnumber));
}
uint16_t Port16Bit::Read() {
  uint16_t result;
  // 16bit(字word)读
  __asm__ volatile("inw %1, %0" : "=a"(result) : "Nd"(portnumber));
  return result;
}

Port32Bit::Port32Bit(uint16_t portnumber) : Port(portnumber) {}
Port32Bit::~Port32Bit() {}
void Port32Bit::Write(uint32_t data) {
  // 32bit(双字double word)写
  __asm__ volatile("outl %0, %1" : : "a"(data), "Nd"(portnumber));
}
uint32_t Port32Bit::Read() {
  uint32_t result;
  // 32bit(双字double word)读
  __asm__ volatile("inl %1, %0" : "=a"(result) : "Nd"(portnumber));
  return result;
}
