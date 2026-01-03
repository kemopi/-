#include "interrupts.h"

void printf(char *str);

// InterruptHandler的构造函数
InterruptHandler::InterruptHandler(uint8_t interruptNumber,
                                   InterruptManager *interruptManager) {
  // 使用传入的interruptNumber和interruptManager来初始化节点
  this->interruptNumber = interruptNumber;
  this->interruptManager = interruptManager;
  interruptManager->handlers[interruptNumber] = this;
}
InterruptHandler::~InterruptHandler() {
  if (interruptManager->handlers[interruptNumber] == this)
    interruptManager->handlers[interruptNumber] = 0;
}
uint32_t InterruptHandler::HandleInterrupt(int32_t esp) { return esp; }

// InterruptManager的构造函数
InterruptManager::GateDescriptor
    InterruptManager::interruptDescriptorTable[256];

InterruptManager *InterruptManager::ActiveInterruptManager = 0; // 只有一个

void InterruptManager::SetInterruptDescriptorTableEntry(
    uint8_t interruptNumber, uint16_t codeSegmentSelectorOffset,
    void (*handler)(), uint8_t DescriptorPrivilegeLevel,
    uint8_t DescriptorType) {

  const uint8_t IDT_DESC_PRESENT = 0x80;
  interruptDescriptorTable[interruptNumber].handlerAddressLowBits =
      ((uint32_t)(uint64_t)handler) & 0xFFFF;
  interruptDescriptorTable[interruptNumber].handlerAddressHighBits =
      (((uint32_t)(uint64_t)handler) >> 16) & 0xFFFF;
  interruptDescriptorTable[interruptNumber].gdt_codeSegmentSelector =
      codeSegmentSelectorOffset;
  interruptDescriptorTable[interruptNumber].access =
      IDT_DESC_PRESENT | DescriptorType | ((DescriptorPrivilegeLevel & 3) << 5);
  interruptDescriptorTable[interruptNumber].reserved = 0;
}

// 构造函数
InterruptManager::InterruptManager(GlobalDescriptorTable *gdt)
    : picMasterCommand(0x20), picMasterData(0x21), picSlaveCommand(0xA0),
      picSlaveData(0xA1) {

  uint16_t CodeSegment = gdt->getCodeSegmentSelector();
  const uint8_t IDT_INTERRUPT_GATE = 0xE;
  uint16_t i = 0;
  for (i = 0; i < 256; i++) {
    handlers[i] = 0;
    SetInterruptDescriptorTableEntry(i, CodeSegment, &IgnoreInterruptRequest, 0,
                                     IDT_INTERRUPT_GATE);
  }
  SetInterruptDescriptorTableEntry(
      0x20, CodeSegment, &HandleInterruptRequest0x00, 0, IDT_INTERRUPT_GATE);
  SetInterruptDescriptorTableEntry(
      0x21, CodeSegment, &HandleInterruptRequest0x01, 0, IDT_INTERRUPT_GATE);

  picMasterCommand.Write(0x11);
  picSlaveCommand.Write(0x11);

  picMasterData.Write(0x20);
  picSlaveData.Write(0x28);

  picMasterData.Write(0x04);
  picMasterData.Write(0x02);

  picMasterData.Write(0x01);
  picSlaveData.Write(0x01);

  picSlaveData.Write(0x00);
  picSlaveData.Write(0x00);

  InterruptDescriptorTablePointer idt;
  idt.size = 256 * sizeof(GateDescriptor) - 1;
  idt.base = (uint32_t)(uint64_t)interruptDescriptorTable;
  asm volatile("lidt %0" : : "m"(idt));
}

InterruptManager::~InterruptManager() {}

void InterruptManager::Activate() {
  if (ActiveInterruptManager != 0)
    ActiveInterruptManager->Deactivate();
  ActiveInterruptManager = this;
  asm("sti");
} // Activate 激活整个interrupt系统

void InterruptManager::Deactivate() {
  if (ActiveInterruptManager == this) {
    ActiveInterruptManager = 0;
    asm("cli");
  }
}

uint32_t InterruptManager::handleInterrupt(uint8_t interruptNumber,
                                           uint32_t esp) {
  if (ActiveInterruptManager != 0)
    return ActiveInterruptManager->DoHandleInterrupt(interruptNumber, esp);
  return esp;
}

uint32_t InterruptManager::DoHandleInterrupt(uint8_t interruptNumber,
                                             uint32_t esp) {
  if (handlers[interruptNumber] != 0) {
    esp = handlers[interruptNumber]->HandleInterrupt(esp);
  } else if (interruptNumber != 0x20) {
    char *foo = "UNHANDLED INTERRUPT 0x00"; // 0x00中高位为foo[22] 低位为foo[23]
    char *hex = "0123456789ABCDEF";
    foo[22] = hex[(interruptNumber >> 4) & 0x0F]; // 获得interruptNumber的高位
    foo[23] = hex[interruptNumber & 0x0F]; //        获得interruptNumber的低位
    // printf(foo); // 这样就能简单地将interruptNmuber的值打印出来
  }

  if (0x20 <= interruptNumber && interruptNumber < 0x30) {
    picMasterCommand.Write(0x20);
    if (0x28 <= interruptNumber)
      picSlaveCommand.Write(0x20);
  }

  return esp;
}
