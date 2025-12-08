#include "interrupts.h"

void printf(char *str);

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

InterruptManager::InterruptManager(GlobalDescriptorTable *gdt)
    : picMasterCommand(0x20), picMasterData(0x21), picSlaveCommand(0xA0),
      picSlaveData(0xA1) {

  uint16_t CodeSegment = gdt->getCodeSegmentSelector();
  const uint8_t IDT_INTERRUPT_GATE = 0xE;
  uint16_t i = 0;
  for (i = 0; i < 256; i++)
    SetInterruptDescriptorTableEntry(i, CodeSegment, &IgnoreInterruptRequest, 0,
                                     IDT_INTERRUPT_GATE);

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
  if (ActiveInterruptManager == 0)
    ActiveInterruptManager = 0;
  asm("cli");
} // Activate 激活整个interrupt系统

uint32_t InterruptManager::handleInterrupt(uint8_t interruptNumber,
                                           uint32_t esp) {
  if (ActiveInterruptManager != 0) {
    ActiveInterruptManager->DoHandleInterrupt(interruptNumber, esp);
  }
  printf(" INTERRUPT");
  return esp;
}

uint32_t InterruptManager::DoHandleInterrupt(uint8_t interruptNumber,
                                             uint32_t esp) {
  printf(" INTERRUPT");
  return esp;
}
