GPPPARAMS = -m32 -fno-use-cxa-atexit -nostdlib -fno-builtin -fno-rtti -fno-exceptions -fno-leading-underscore
ASPARAMS = --32
LDPARAMS = -melf_i386

objects = loader.o gdt.o port.o interruptstubs.o interrupts.o kernel.o

%.o: %.cpp       #make cpp文件
			g++ $(GPPPARAMS) -o $@ -c $<

%.o: %.s      #make 任意的.s文件(汇编部分)
			as $(ASPARAMS) -o $@ $<

mykernel.bin: linker.ld $(objects)         #mykernel.bin 使用链接器处理linker.ld 链接器链接所有.o文件
			ld $(LDPARAMS)  -T $<  -o $@ $(objects)

install: mykernel.bin
			sudo cp $< /boot/mykernel.bin

mykernel.iso: mykernel.bin
			mkdir iso 
			mkdir iso/boot
			mkdir iso/boot/grub
			cp $< iso/boot/
			echo 'set timeout=0'                  >> iso/boot/grub/grub.cfg  #跳过选择，因为我们只有一个选项
			echo 'set default=0'                  >> iso/boot/grub/grub.cfg  #默认跳过，直接启动
			echo ''                               >> iso/boot/grub/grub.cfg
			echo 'menuentry "My OS" {'            >> iso/boot/grub/grub.cfg   #添加选项
			echo '	multiboot /boot/mykernel.bin' >> iso/boot/grub/grub.cfg
			echo '	boot'                         >> iso/boot/grub/grub.cfg
			echo '}'                              >> iso/boot/grub/grub.cfg
			grub-mkrescue --output=$@ iso
			rm -rf iso

.PHONY: clean
clean:
	rm -f $(objects) mykernel.bin mykernel.iso
