#g++的选项，主要包括32位编译，不使用系统库等
GPPPARAMS = -m32 -fno-use-cxa-atexit -nostdlib -fno-builtin -fno-rtti -fno-exceptions -fno-leading-underscore 
#汇编器选项
ASPARAMS = --32
#链接器选项
LDPARAMS = -melf_i386

#所有目标文件
objects = loader.o gdt.o port.o interruptstubs.o interrupts.o keyboard.o kernel.o

#编译.cpp文件
%.o: %.cpp       
			g++ $(GPPPARAMS) -o $@ -c $<

#汇编.s文件
%.o: %.s     
			as $(ASPARAMS) -o $@ $<

#mykernel.bin 使用链接器处理linker.ld(链接脚本) 链接器链接所有.o文件
mykernel.bin: linker.ld $(objects)         
			ld $(LDPARAMS)  -T $<  -o $@ $(objects)

#install将其装载到物理机的grub的启动选项中 还需要修改grub的配置文件
install: mykernel.bin  
			sudo cp $< /boot/mykernel.bin

#make mykernel.iso镜像文件，可用于启动虚拟机
mykernel.iso: mykernel.bin
			mkdir iso 
			mkdir iso/boot
			mkdir iso/boot/grub
			cp $< iso/boot/
			echo 'set timeout=0'                  > iso/boot/grub/grub.cfg   #跳过选择，因为我们只有一个选项
			echo 'set default=0'                  >> iso/boot/grub/grub.cfg  #默认跳过，直接启动
			echo ''                               >> iso/boot/grub/grub.cfg
			echo 'menuentry "My OS" {'            >> iso/boot/grub/grub.cfg  #添加选项
			echo '	multiboot /boot/mykernel.bin' >> iso/boot/grub/grub.cfg
			echo '	boot'                         >> iso/boot/grub/grub.cfg
			echo '}'                              >> iso/boot/grub/grub.cfg
			grub-mkrescue --output=$@ iso
			rm -rf iso

#clean
.PHONY: clean
clean:
	rm -f $(objects) mykernel.bin mykernel.iso
