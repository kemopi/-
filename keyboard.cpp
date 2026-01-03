#include "keyboard.h"

KeyboardDriver::KeyboardDriver(InterruptManager *manager)
    : InterruptHandler(0x21, manager), dataport(0x60), commandport(0x64) {
  while (commandport.Read() & 0x1)
    dataport.Read();
  commandport.Write(0xAE); // activate interrutps
  commandport.Write(0x20); // get current state
  uint8_t status = (dataport.Read() | 1) & ~0x10;
  commandport.Write(0x60); // set state
  dataport.Write(status);
  dataport.Write(0xF4);
}
KeyboardDriver::~KeyboardDriver() {}

void printf(char *str);

uint32_t KeyboardDriver::HandleInterrupt(uint32_t esp) {
  uint8_t key = dataport.Read(); // 读取dataport

  char *foo = "KEYBOARD 0x00"; // 0x00中高位为foo[11] 低位为foo[12]
  char *hex = "0123456789ABCDEF";
  foo[11] = hex[(key >> 4) & 0x0F]; // 获得key的高位
  foo[12] = hex[key & 0x0F];        //        获得key的低位
  // printf(foo); // 这样就能简单地将interruptNmuber的值打印出来
  return esp;
}
