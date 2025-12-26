#ifndef __PORT_H
#define __PORT_H

#include "types.h"
// Port类用于管理8bit，16bit,和32bit的端口
class Port {
protected:
  uint16_t portnumber; //  一个16位无符号整型存放端口数
  Port(uint16_t portnumber);
  ~Port();
};
// 不同类型的端口操作中，汇编指令是不同(主要在于操作数大小的不同)的，故要采用公有继承的方式

// 8bit
class Port8Bit : public Port {
public:
  Port8Bit(uint16_t portnumber);
  ~Port8Bit();
  virtual void Write(uint8_t data);
  virtual uint8_t Read();
};

// 8bitSlow 慢写操作在于减缓I/O次数
class Port8BitSlow : public Port8Bit {
public:
  Port8BitSlow(uint16_t portnumber);
  ~Port8BitSlow();
  virtual void Write(uint8_t data);
};

// 16bit
class Port16Bit : public Port {
public:
  Port16Bit(uint16_t portnumber);
  ~Port16Bit();
  virtual void Write(uint16_t data);
  virtual uint16_t Read();
};

// 32bit
class Port32Bit : public Port {
public:
  Port32Bit(uint16_t portnumber);
  ~Port32Bit();
  virtual void Write(uint32_t data);
  virtual uint32_t Read();
};

#endif
