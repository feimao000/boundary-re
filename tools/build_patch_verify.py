from keystone import Ks, KS_ARCH_X86, KS_MODE_64
B=0x140000000
SHA1=B+0x19A59D0
JMPTO=B+0x2F55CB0
asm = f"""
    mov  rcx, qword ptr [rbx+0x40]
    movsxd rdx, dword ptr [rbx+0x48]
    shl  rdx, 2
    lea  r8, [rbx+0x18]
    mov  rax, 0x{SHA1:x}
    call rax
    mov  rax, 0x{JMPTO:x}
    jmp  rax
"""
ks=Ks(KS_ARCH_X86,KS_MODE_64)
enc,cnt=ks.asm(asm)
code=bytes(enc)
print("替换代码 %d 字节 (区域 0x2F55C33..0x2F55CB0 = %d 字节)" % (len(code), 0x2F55CB0-0x2F55C33))
print(code.hex(' '))
open("tools/patch_verify.bin","wb").write(code)
