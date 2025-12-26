#ifndef __INTERRUPTS_H
#define __INTERRUPTS_H
#include "gdt.h"
#include "port.h"
#include "types.h"

class InterruptManager;

class InterruptHandler {
protected:
  uint8_t interruptNumber;
  InterruptManager *interruptManager; // 链表

  InterruptHandler(uint8_t interruptNumber, InterruptManager *interruptManager);
  ~InterruptHandler();

public:
  uint32_t HandleInterrupt(int32_t esp);
};

class InterruptManager {
  friend class InterruptHandler;

protected:
  static InterruptManager *ActiveInterruptManager;
  InterruptHandler *handlers[256]; // 256个节点的链表

  struct GateDescriptor {
    uint16_t handlerAddressLowBits;
    uint16_t gdt_codeSegmentSelector;
    uint8_t reserved;
    uint8_t access;
    uint16_t handlerAddressHighBits;
  } __attribute__((packed));

  static GateDescriptor interruptDescriptorTable[256];

  struct InterruptDescriptorTablePointer {
    uint16_t size;
    uint32_t base;
  } __attribute__((packed));

  static void SetInterruptDescriptorTableEntry(
      uint8_t interruptNumber, uint16_t codeSegmentSelectorOffset,
      void (*handler)(), uint8_t DescriptorPrivilegeLevel,
      uint8_t DescriptorType);

  Port8BitSlow picMasterCommand;
  Port8BitSlow picMasterData;
  Port8BitSlow picSlaveCommand;
  Port8BitSlow picSlaveData;

public:
  InterruptManager(GlobalDescriptorTable *gdt);
  ~InterruptManager();

  void Activate();
  void Deactivate();

  static uint32_t handleInterrupt(uint8_t interruptNumnber, uint32_t esp);
  uint32_t DoHandleInterrupt(uint8_t interruptNumnber, uint32_t esp);

  // 下面这三个函数是在interruptstubs.s中定义的
  static void IgnoreInterruptRequest();
  static void HandleInterruptRequest0x00();
  static void HandleInterruptRequest0x01();
};

#endif
