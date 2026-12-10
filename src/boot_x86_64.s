.section .multiboot2,"a"
.align 8
multiboot2_header_start:
    .long 0xe85250d6
    .long 0
    .long multiboot2_header_end - multiboot2_header_start
    .long -(0xe85250d6 + (multiboot2_header_end - multiboot2_header_start))
    .short 0
    .short 0
    .long 8
multiboot2_header_end:

.section .note.Xen,"a",@note
.align 4
    .long 4
    .long 4
    .long 18
    .asciz "Xen"
    .align 4
    .long _start

.section .text.boot,"ax"
.code32
.global _start
_start:
    cli
    movl $stack_top, %esp

    movl %eax, saved_multiboot_magic
    movl %ebx, saved_multiboot_info

    movl $pdpt_table, %eax
    orl $0x03, %eax
    movl %eax, pml4_table

    movl $page_directory, %eax
    orl $0x03, %eax
    movl %eax, pdpt_table

    movl $page_directory, %edi
    movl $0x00000083, %eax
    movl $512, %ecx
page_directory_init:
    movl %eax, (%edi)
    movl $0, 4(%edi)
    addl $0x00200000, %eax
    addl $8, %edi
    loop page_directory_init

    movl %cr4, %eax
    orl $0x620, %eax
    movl %eax, %cr4

    movl $pml4_table, %eax
    movl %eax, %cr3

    movl $0xc0000080, %ecx
    rdmsr
    orl $0x00000100, %eax
    wrmsr

    lgdt gdt64_pointer
    movl %cr0, %eax
    andl $0xfffffff3, %eax
    orl $0x00000022, %eax
    orl $0x80000000, %eax
    movl %eax, %cr0
    ljmp $0x08, $long_mode_start

.code64
long_mode_start:
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    movabsq $stack_top, %rsp
    xorq %rbp, %rbp
    movl saved_multiboot_magic(%rip), %edi
    movl saved_multiboot_info(%rip), %esi
    call kernel_pre
    call kernel_main

halt:
    hlt
    jmp halt

.align 8
gdt64:
    .quad 0
    .quad 0x00af9a000000ffff
    .quad 0x00cf92000000ffff
gdt64_end:
gdt64_pointer:
    .word gdt64_end - gdt64 - 1
    .long gdt64

.section .bss
.align 4096
pml4_table:
    .skip 4096
pdpt_table:
    .skip 4096
page_directory:
    .skip 4096
.align 4
saved_multiboot_magic:
    .long 0
saved_multiboot_info:
    .long 0
.align 16
stack_bottom:
    .skip 16384
stack_top:
