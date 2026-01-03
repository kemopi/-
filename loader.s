#Bootloader
#多引导项头
.set MAGIC, 0x1badb002          #使用grub引导内核，这里是grub的规定，将以下内容标记为内核
.set FLAGS, (1<<0 | 1<<1)       #标志块
.set CHECKSUM, -(MAGIC + FLAGS) #校验块，该算式结果应为0
#这里声明了Multiboot标准的多引导项头
.section .multiboot             #这里每个字段都是32位(4byte)的
    .long MAGIC
    .long FLAGS
    .long CHECKSUM

.section .text
.extern kernelMain              #拓展kernelMain 以调用 | 链接器
.extern callConstructors        #拓展callConstructors
.global loader                  #.global 使loader函数对外部可见

loader:
    mov  $kernel_stack, %esp   #初始化栈指针为内核栈的地址  该操作系统是32位的，故使用32位寄存器
    call callConstructors      #调用callConstructors函数初始化全局变量
                               #将%eax和%ebx压入栈中，其将作为kernelMain函数的参数 grub将其值分别更新为magic和multiboot地址
    push %eax                  #第二个参数 magic number 0x1badb002
    push %ebx                  #第一个参数 multiboot地址
    call kernelMain            #调用内核

#以上是内核引导部分

_stop:          #这是一个保护区，当%esp下降到该区块时会进入死循环，防止内核代码被push操作覆盖
    cli         #禁用中断
    hlt         #hlt指令暂停程序
    jmp _stop   #跳转到_stop



.section .bss       #声明内核栈空间
.space 2*1024*1024  #2 MiB 内核栈的空间,防止内核代码被push操作覆盖   |gurb|kernel bin| space 2MIB | stick poiter（栈底）
kernel_stack:       #内核栈底
