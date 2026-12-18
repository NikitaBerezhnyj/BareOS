#include "../include/interrupts.h"
#include "../include/screen.h"
#include "../include/colors.h"
#include "../include/system.h"

typedef struct
{
    uint16 limit;
    uint32 base;
} __attribute__((packed)) TablePointer;

typedef struct
{
    uint16 offsetLow;
    uint16 selector;
    uint8 zero;
    uint8 flags;
    uint16 offsetHigh;
} __attribute__((packed)) IdtGate;

typedef struct
{
    uint32 edi, esi, ebp, espDummy, ebx, edx, ecx, eax;
    uint32 vector, error, eip, cs, eflags;
} ExceptionFrame;

extern uint32 isrTable[32];
extern void irq1();

static uint64 gdt[3] = {0, 0x00CF9A000000FFFFULL, 0x00CF92000000FFFFULL};
static IdtGate idt[0x22];

static const string names[32] = {
    "Divide Error", "Debug", "NMI", "Breakpoint", "Overflow", "Bound Range Exceeded",
    "Invalid Opcode", "Device Not Available", "Double Fault", "Coprocessor Segment Overrun",
    "Invalid TSS", "Segment Not Present", "Stack-Segment Fault", "General Protection Fault",
    "Page Fault", "Reserved", "x87 Floating-Point", "Alignment Check", "Machine Check",
    "SIMD Floating-Point", "Virtualization", "Control Protection", "Reserved", "Reserved",
    "Reserved", "Reserved", "Reserved", "Reserved", "Hypervisor Injection",
    "VMM Communication", "Security Exception", "Reserved"};

static void printHex(uint32 value)
{
    print("0x");
    for (int shift = 28; shift >= 0; shift -= 4)
        printch("0123456789ABCDEF"[(value >> shift) & 0xF]);
}

static void printReg(string name, uint32 value)
{
    print(name);
    printHex(value);
    print("  ");
}

void exceptionHandler(ExceptionFrame *f)
{
    setTextColor(RED);
    print("\nEXCEPTION ");
    printInt(f->vector);
    print(": ");
    print(names[f->vector]);
    print("\n");
    printReg("EAX=", f->eax);
    printReg("EBX=", f->ebx);
    printReg("ECX=", f->ecx);
    printReg("EDX=", f->edx);
    print("\n");
    printReg("ESI=", f->esi);
    printReg("EDI=", f->edi);
    printReg("EBP=", f->ebp);
    printReg("ERR=", f->error);
    print("\n");
    printReg("EIP=", f->eip);
    printReg("CS=", f->cs);
    printReg("EFLAGS=", f->eflags);
    print("\nSystem halted.\n");
}

static void initPic()
{
    outportb(0x20, 0x11);
    outportb(0xA0, 0x11);
    outportb(0x21, 0x20);
    outportb(0xA1, 0x28);
    outportb(0x21, 0x04);
    outportb(0xA1, 0x02);
    outportb(0x21, 0x01);
    outportb(0xA1, 0x01);
    outportb(0x21, 0xFD);
    outportb(0xA1, 0xFF);
}

static void setGate(int vector, uint32 handler)
{
    idt[vector].offsetLow = handler & 0xFFFF;
    idt[vector].selector = 0x08;
    idt[vector].flags = 0x8E;
    idt[vector].offsetHigh = handler >> 16;
}

void initInterrupts()
{
    TablePointer gdtPtr = {sizeof(gdt) - 1, (uint32)gdt};
    __asm__ __volatile__(
        "lgdt %0\n"
        "mov $0x10, %%ax\n"
        "mov %%ax, %%ds\n"
        "mov %%ax, %%es\n"
        "mov %%ax, %%fs\n"
        "mov %%ax, %%gs\n"
        "mov %%ax, %%ss\n"
        "ljmp $0x08, $1f\n"
        "1:"
        : : "m"(gdtPtr) : "ax", "memory");

    for (int i = 0; i < 32; i++)
        setGate(i, isrTable[i]);
    setGate(0x21, (uint32)irq1);
    TablePointer idtPtr = {sizeof(idt) - 1, (uint32)idt};
    __asm__ __volatile__("lidt %0" : : "m"(idtPtr));

    initPic();
    __asm__ __volatile__("sti");
}
