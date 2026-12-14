from keystone import Ks, KS_ARCH_X86, KS_MODE_64
B=0x140000000
ORIG=B+0x131B120; GROW=B+0x8BE5A0; SHA1=B+0x19A59D0; MEMCPY=B+0x40D9895
body = f"""
    push rbx
    push rsi
    push rdi
    sub  rsp, 0x30
    mov  rsi, rcx
    mov  rbx, r8
    mov  rdi, r9
    mov  rcx, rsi
    mov  r8,  rbx
    mov  r9,  rdi
    mov  rax, 0x{ORIG:x}
    call rax
    mov  dword ptr [rbx+8], 501
    cmp  dword ptr [rbx+0xC], 501
    jge  have_cap
    mov  rcx, rbx
    xor  edx, edx
    mov  rax, 0x{GROW:x}
    call rax
have_cap:
    mov  rcx, [rbx+0x10]
    movsxd rdx, dword ptr [rbx+0x18]
    shl  rdx, 2
    lea  r8,  [rsp+0x20]
    mov  rax, 0x{SHA1:x}
    call rax
    mov  rcx, [rbx]
    add  rcx, 481
    lea  rdx, [rsp+0x20]
    mov  r8d, 20
    mov  rax, 0x{MEMCPY:x}
    call rax
    mov  eax, 501
    add  rsp, 0x30
    pop  rdi
    pop  rsi
    pop  rbx
    ret
"""
ks = Ks(KS_ARCH_X86, KS_MODE_64)
try:
    enc,cnt = ks.asm(body)
    code=bytes(enc)
    print("OK size=%d insns=%d" % (len(code),cnt))
    print(code.hex(' '))
    open("tools/stub.bin","wb").write(code)
except Exception as e:
    print("FAIL:", e)
    # 逐行二分
    lines=[l for l in body.splitlines() if l.strip()]
    for i in range(1,len(lines)+1):
        sub="\n".join(lines[:i])+"\n"
        try: ks.asm(sub)
        except Exception as e2:
            print("首个失败行 #%d: %r -> %s" % (i, lines[i-1].strip(), e2)); break
