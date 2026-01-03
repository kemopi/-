// 内核
#define NULL 0;
#include "gdt.h"
#include "interrupts.h"
#include "keyboard.h"
#include "types.h"
// 这里是自己实现的printf函数,这是一个及其精简的版本
// 其原理是将字符复制到显示器地址,这个地址是0xb8000
// 从0xb8001处开始，字符以两个字节的空间被复制并显现在显示器上，低位字节存储字符，高位字节存储颜色
// 这个版本的函数没有实现颜色
void printf(char *str) {
  static uint16_t *VideoMemory = (uint16_t *)0xb8000;
  // 显示器是 25(行) x 80(列)的
  static uint8_t
      x = 0,
      y = 0; // 声明为静态变量，退出函数时不会被销毁，保持其值到下一次调用
  int32_t i = 0;
  for (i = 0; str[i] != '\0'; i++) { // 遇到终止符后中断
    switch (str[i]) {
    // 为什么遇到\n不直接y++ ;x = 0呢？
    // 因为\n被复制到显示器上时实际是可见的 所以不能简单地复制\n
    case '\n': // 遇到换行符后换行
      y++;
      x = 0;
      break;
    default:
      VideoMemory[80 * y + x] = (VideoMemory[80 * y + x] & 0xFF00) | str[i];
      // 防止覆盖0xb80000地址处数据的一个实现
      // 保留高位字节，然后用字符覆盖低位字节
      // V[0]处，高位字节为0xb80000处的数据，低位处为字符
      x++; // 下一个字符
      if (x >= 80) {
        // 一行填满了，进行换行
        y++;
        x = 0;
      }
      if (y >= 25) {
        // 一块屏幕填满了，这里简单地清除整块屏幕的字符后重新从第一个字符开始
        for (y = 0; y < 25; y++)
          for (x = 0; x < 80; x++)
            VideoMemory[80 * y + x] = (VideoMemory[80 * y + x] & 0xFF00) |
                                      ' '; // 将所有字符覆盖为' '(空)
        // 从起始位置重新开始
        y = 0;
        x = 0;
      }
    }
  }
}

typedef void (*constructor)(); // 定义函数指针类型，其不接受不返回任何内容；
// extren "C"
// 告诉编译器以C语言的链接方式处理函数变量，避免其在更改函数名,在符号表中保持其原有名称以便调用
extern "C" constructor start_ctors;
// 之间存放的是所有consructor函数的地址
extern "C" constructor end_ctors;

extern "C" void callConstructors() {
  constructor *i = NULL;
  for (i = &start_ctors; i != &end_ctors; i++)
  // 遍历调用start~end之间所有构造函数/指令
  {
    (*i)();
  }
}

extern "C" void kernelMain(const void *multiboot_strtucture,
                           uint32_t /*multiboot_magic*/) {

  printf(" |_|  _  | |  _         .%*++             ***++      \n");
  printf(" | | (/_ | | (_)       %%%*++            %%##*++.    \n");
  printf("                      %%%%*+:            %%%#*+++    \n");
  printf("                     %%%%##*            +%%%%#+++    \n");
  printf("                     %%%%%##=#%%%%####  #%%%%#++#    \n");
  printf(".                    %%%#%%%%%%%%%%%%%###%%###++#    \n");
  printf(".                    ##    %%%%%%%%  -%%####*+**     \n");
  printf(" .                   %     %%%%%%      .####***+     \n");
  printf(" .                  %     -%%%%%        ***++##      \n");
  printf("  .                #+    .%%%%%.        *++++*       \n");
  printf("  .               %%.    %%%%%%         +++++*#      \n");
  printf("  .               %%.    %%%%%%         +++++*#      \n");
  printf("   .             -%#....%#####%        +++====+      \n");
  printf("   .             .%#************     -++++=====*     \n");
  printf("    .             %*+++++++++++++++++++========*     \n");
  printf("    .              %++====++++++++++===========+     \n");
  printf("     .              %*+======+==================     \n");
  printf("     .               %**+====================---     \n");
  printf("     ..              %%+==================------     \n");
  printf("      .             ####+===============--------     \n");
  printf("      .            ******==---------------------     \n");
  printf("       .          =****+++------------------:-:-     \n");
  printf("                 -+++++++===---------::-::::::-.     \n");
  printf("                :===+=+=====---:::::::::::::::-      \n");
  printf("               -=============---:::::::::::::-:        ");

  GlobalDescriptorTable gdt; // 创建gdt表并将寄存器GDTR更新为其地址

  // 以下部分在展示中均未提及
  // InterruptManager interrupts(&gdt); // 创建interrupt
  // KeyboardDriver keyboard(&interrupts);
  // interrupts.Activate(); // 激活interrupt

  while (1) // 内核不能退出
    ;
}
