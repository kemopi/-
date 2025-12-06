#define NULL 0;
#include "gdt.h"
#include "types.h"
// 这里是自己实现的printf函数,这是一个及其精简的版本
// 其原理是将字符复制到显示器地址,这个地址是0xb8000
// 从0xb8001处开始，字符以两个字节的空间被复制并显现在显示器上，低位字节存储字符，高位字节存储颜色
// 这个版本的函数没有实现颜色
void printf(int8_t *str) {
  static uint16_t *VideoMemory = (uint16_t *)0xb8000;
  int32_t i = 0;
  for (i = 0; str[i] != '\0'; i++) // 遇到终止符后中断
    VideoMemory[i] = (VideoMemory[i] & 0xFF00) |
                     str[i]; // 防止覆盖0xb80000地址处数据的一个诡异实现
                             // 保留高位字节，然后用字符覆盖低位字节
                             // V[0]处，高位字节为0xb80000处的数据，低位处为字符
}

typedef void (*constructor)(); // 定义函数指针类型，其不接受不返回任何内容；
extern "C" constructor start_ctors; // start_ctors的具体地址将由链接器确定
extern "C" constructor end_ctors;

extern "C" void callConstructors() {
  constructor *i = NULL;
  for (i = &start_ctors; i != &end_ctors;
       i++) // 遍历调用start~end之间所有构造函数/指令
  {
    (*i)();
  }
}

// extren "C" 告诉编译器以C语言的链接方式处理函数变量，避免其函数重载更改函数名
extern "C" void kernelMain(const void *multiboot_strtucture,
                           uint32_t /*multiboot_magic*/) {
  printf("Hello World!");

  GlobalDescriptorTable gdt;

  while (1) // 内核不能退出
    ;
}
