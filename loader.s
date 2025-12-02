.set MAGIC, 0x1badb002           #使用grub引导内核，这里是grub的规定，将以下内容标记为内核
.set FLAGS, (1<<0 | 1<<1)
.set CHECKSUM, -(MAGIC + FLAGS)

.section .multiboot
    .long MAGIC
    .long FLAGS
    .long CHECKSUM

.section .text
.extern kernelMain   #拓展kernelMain 以便调用 | 链接器
.global loader

loader:
    mov  $kernel_stack, %esp   #初始化栈指针为内核栈的地址  该操作系统是32位的，故使用32位寄存器
    push %eax
    push %ebx
    call kernelMain            #调用内核

#以上是内核部分

_stop:          #这是一个保护区，当$esp下降到该区块时会进入死循环，防止内核代码被push操作覆盖
    cli
    hlt
    jmp _stop    #跳转到_stop



.section .bss    #声明内核栈空间
.space 2*1024*1024  #2 MiB 内核栈的空间,防止内核代码被push操作覆盖   |gurb|kernel bin| space 2MIB | stick poiter（栈底）
kernel_stack:            #内核栈底
