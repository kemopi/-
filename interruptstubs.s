.set IRQ_BASE, 0x20

.section .text

.extern _ZN16InterruptManager15handleInterruptEhj   #拓展InterruptManager::handleinterrupt 这是从符号表中得到的

.global _ZN16InterruptManager22IgnoreInterruptRequestEv  #IgnoreInterruptRequest


.macro HandleException num
.global _ZN16InterruptManager16HandleException\num\()Ev
_ZN16InterruptManager16HandleException\num\()Ev:
  movb $\num, (interruptnumber)
  jmp int_bottom
.endm


.macro HandleInterruptRequest num
.global _ZN16InterruptManager26HandleInterruptRequest\num\()Ev   #HandleInterruptRequest定义部分
_ZN16InterruptManager26HandleInterruptRequest\num\()Ev:
  movb $\num + IRQ_BASE, (interruptnumber)
  jmp int_bottom
.endm

HandleInterruptRequest 0x00
HandleInterruptRequest 0x01

int_bottom:

  pusha                    #将段压入段寄存器
  pushl %ds 
  pushl %es
  pushl %fs
  pushl %gs

  pushl %esp
  push (interruptnumber)
  call _ZN16InterruptManager15handleInterruptEhj
  # addl $5, %esp 
  movl %eax, %esp

  popl %gs 
  popl %fs
  popl %es
  popl %ds
  popa

_ZN16InterruptManager22IgnoreInterruptRequestEv:

  iret 
  
.data 
  interruptnumber: .byte 0



