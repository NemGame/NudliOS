pushd /mnt/d/MyApps/__LARGE/NudliOS

VERSION=$(tr -d '\r\n' < VERSION)

cp "build/bin/x86_64/kernel_v${VERSION}.elf" iso/boot/kernel.elf

grub-mkrescue -o "build/bin/x86_64/nudlios_v${VERSION}.iso" iso

popd