#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void gadget_helper1() __attribute__((naked));
void gadget_helper1() {
    __asm__(
        "pop %rcx;\n"
        "pop %rsi;\n"
        "ret;\n"
    );
}

void gadget_helper2() __attribute__((naked));
void gadget_helper2() {
    __asm__(
        "movabs $0x414d41444f544f4b, %rdi;\n"  // "KOTODAMA" in little endian
        "xor %rcx, %rdi;\n"
        "mov %rsi, %rax;\n"
        "test %rax, %rax;\n"
        "jz 1f;\n"
        "call %rax;\n"
        "1:\n"
        "mov %rbx, %rdi;\n"   
        "shr $32, %rdi;\n"    
        "xor %ebx, %edi;\n"  
        "ret;\n"
    );
}


void init() {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}

void banner() {
    puts("====================================");
    puts("  Welcome to the KOTODAMA Service!    ");
    puts("====================================");
}

void xor_encode(char *data, int len) {
    char key[] = "KOTODAMA";
    int keylen = 8;
    
    for (int i = 0; i < len; i++) {
        data[i] ^= key[i % keylen];
    }
}

void vuln() {
    char buf[100] = {0}; 
    
    puts("Enter your KOTODAMA:");
    int n = read(0, buf, 0x100);  // Buffer overflow vulnerability 0x100 and 100 miss
    
    xor_encode(buf, n < 100 ? n : 100);
    
    puts("Your KOTODAMA:");
    write(1, buf, n < 100 ? n : 100);
    puts("");
}

int main() {
    init();
    banner();
    
    vuln();
    
    puts("\nThanks for using our KOTODAMA Service!");
    return 0;
}
