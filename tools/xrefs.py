# -*- coding: utf-8 -*-
"""xrefs.py - 全量扫描 RIP 相对数据引用，建立 xref 库"""
import pefile, time, io
from capstone import Cs, CS_ARCH_X86, CS_MODE_64, CS_OP_MEM
from capstone.x86_const import X86_REG_RIP
EXE=r"_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe"
d=open(EXE,'rb').read(); pe=pefile.PE(EXE,fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase
S=[(s.Name.rstrip(b'\0').decode(),s.PointerToRawData,s.SizeOfRawData,B+s.VirtualAddress,B+s.VirtualAddress+s.SizeOfRawData) for s in pe.sections]
raw,size,lo,hi=next((r,s,l,h) for nm,r,s,l,h in S if nm=='.text')
code=d[raw:raw+size]
md=Cs(CS_ARCH_X86,CS_MODE_64); md.detail=True
t0=time.time(); pos=0; n=0; refs=0
out=io.open('out/xrefs.tsv','w',encoding='utf-8',newline='\n')
out.write('insn_rva\tmnemonic\ttarget_rva\n')
while pos < len(code):
    last=None
    for ins in md.disasm(code[pos:], lo+pos):
        n+=1
        if ins.operands:
            for op in ins.operands:
                if op.type==CS_OP_MEM and op.mem.base==X86_REG_RIP:
                    tgt=ins.address+ins.size+op.mem.disp
                    out.write('0x%X\t%s\t0x%X\n' % (ins.address-B, ins.mnemonic, tgt-B)); refs+=1
        last=ins.address+ins.size
    pos=(last-lo)+1 if last else pos+1
out.close()
print("instructions=%d  riprefs=%d  %.1fs -> out/xrefs.tsv" % (n,refs,time.time()-t0))
