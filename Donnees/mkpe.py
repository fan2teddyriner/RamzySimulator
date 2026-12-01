#!/usr/bin/env python3
"""Fabrique RamzySimulatorGUI.exe (PE x86-64) a partir de ramzy.c avec gcc + ld (sans clang / mingw).
 1. gcc -mabi=ms : code a la convention d'appel Windows, objet ELF
 2. stubs : un 'jmp *__imp_X' par fonction Windows + tables d'import (IAT) groupees par DLL
 3. ld : edition de liens a plat a l'adresse 0x400000
 4. ce script : en-tetes PE, sections, table d'imports"""
import subprocess, struct, re, sys, os
SRC = sys.argv[1]; OUT = sys.argv[2]; W = sys.argv[3] if len(sys.argv) > 3 else "/tmp/w"; MAIN = sys.argv[4] if len(sys.argv) > 4 else "ramzy.c"
os.makedirs(W, exist_ok=True)
BASE = 0x140000000   # base habituelle des exe 64 bits ; ASLR + table de relocations comme un exe "normal"
def run(*a):
    r = subprocess.run(a, capture_output=True, text=True)
    if r.returncode: sys.exit("ERREUR %s\n%s%s" % (a[0], r.stdout, r.stderr))
    return r.stdout
FL = ["-O2","-mabi=ms","-ffreestanding","-fno-builtin","-fno-stack-protector","-mno-red-zone","-fno-asynchronous-unwind-tables","-fno-ident",
      "-fwrapv","-fPIE","-fstack-clash-protection","-w","-D_WIN32","-D_WIN64","-DGUI_BUILD","-D__declspec(x)="]
run("gcc", *FL, "-c", os.path.join(SRC, MAIN), "-I", SRC, "-o", W + "/ramzy.o")
undef = [l.split()[-1] for l in run("nm", "-u", W + "/ramzy.o").splitlines() if l.strip()]
dlls = {}
for d in ("kernel32", "user32", "gdi32", "msimg32", "gdiplus", "winmm"):
    names = [l.strip() for l in open(os.path.join(SRC, "build", d + ".def")) if l.strip() and not l.startswith(("LIBRARY", "EXPORTS"))]
    dlls[d + ".dll"] = names
groups = {}
for u in undef:
    for dn, names in dlls.items():
        if u in names: groups.setdefault(dn, []).append(u); break
    else: sys.exit("symbole non resolu : " + u)
asm = [".text"]
for dn, fns in groups.items():
    for f in fns: asm += [".globl %s" % f, "%s: jmp *__imp_%s(%%rip)" % (f, f)]
asm += [".section .idata,\"aw\",@progbits", ".balign 8"]
for dn, fns in groups.items():
    asm.append(".globl __iat_%s\n__iat_%s:" % (dn.split(".")[0], dn.split(".")[0]))
    for f in fns: asm += [".globl __imp_%s" % f, "__imp_%s: .quad 0" % f]
    asm.append(".quad 0")
open(W + "/stubs.s", "w").write("\n".join(asm) + "\n")
run("as", "--64", W + "/stubs.s", "-o", W + "/stubs.o")
open(W + "/link.ld", "w").write("""ENTRY(mainCRTStartup)
SECTIONS {
 . = 0x140001000;
 .text : { *(.text .text.*) }
 . = ALIGN(0x1000);
 .rdata : { BYTE(0) *(.rodata .rodata.*) }
 . = ALIGN(0x1000);
 .data : { BYTE(0) *(.data .data.*) }
 .idata : { *(.idata) }
 .bss : { . = . + 16; *(.bss .bss.* COMMON) }
 . = ALIGN(0x1000);
 /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.gnu*) }
}
""")
run("ld", "-m", "elf_x86_64", "-static", "-nostdlib", "-q", "-T", W + "/link.ld", "-o", W + "/flat.elf", W + "/ramzy.o", W + "/stubs.o")
syms = {}
for l in run("nm", W + "/flat.elf").splitlines():
    p = l.split()
    if len(p) == 3: syms[p[2]] = int(p[0], 16)
elf = open(W + "/flat.elf", "rb").read()
shoff, = struct.unpack_from("<Q", elf, 0x28); shentsize, shnum, shstrndx = struct.unpack_from("<HHH", elf, 0x3A)
secs = {}
sh = [struct.unpack_from("<IIQQQQIIQQ", elf, shoff + i * shentsize) for i in range(shnum)]
stab = sh[shstrndx][4]
for s in sh:
    nm = elf[stab + s[0]: elf.index(b"\0", stab + s[0])].decode()
    secs[nm] = dict(addr=s[3], off=s[4], size=s[5], type=s[1])
def rva(a): return a - BASE
text, rdata, data, idata, bss = (secs[n] for n in (".text", ".rdata", ".data", ".idata", ".bss"))
def align(v, a): return (v + a - 1) // a * a
# ---- relocations de base : chaque pointeur absolu 64 bits (R_X86_64_64) ----
relocs = []
for s_ in sh:
    if s_[1] == 4:   # SHT_RELA
        for k in range(s_[5] // 24):
            off, info, add = struct.unpack_from("<QQq", elf, s_[4] + k * 24)
            if (info & 0xFFFFFFFF) == 1 and off >= data["addr"] - 0x100000 and BASE <= off < BASE + 0x10000000: relocs.append(off - BASE)
relocs = sorted(set(relocs))
rel = bytearray(); i = 0
while i < len(relocs):
    page = relocs[i] & ~0xFFF; ents = []
    while i < len(relocs) and (relocs[i] & ~0xFFF) == page: ents.append(0xA000 | (relocs[i] & 0xFFF)); i += 1
    if len(ents) % 2: ents.append(0)
    rel += struct.pack("<II", page, 8 + 2 * len(ents)) + b"".join(struct.pack("<H", e) for e in ents)
# ---- table d'imports ----
imp_rva = align(rva(bss["addr"] + bss["size"]), 0x1000)
blob = bytearray(); nd = len(groups)
desc_size = (nd + 1) * 20
pos = desc_size; ent = []
for dn, fns in groups.items():
    ilt = pos; pos += (len(fns) + 1) * 8
    hn = []
    for f in fns:
        hn.append(pos); pos += align(2 + len(f) + 1, 2)
    nmo = pos; pos += len(dn) + 1; pos = align(pos, 2)
    ent.append((dn, fns, ilt, hn, nmo))
blob = bytearray(pos)
for i, (dn, fns, ilt, hn, nmo) in enumerate(ent):
    iat = syms["__iat_" + dn.split(".")[0]] - BASE
    struct.pack_into("<IIIII", blob, i * 20, imp_rva + ilt, 0, 0, imp_rva + nmo, iat)
    for k, f in enumerate(fns):
        struct.pack_into("<Q", blob, ilt + k * 8, imp_rva + hn[k])
        blob[hn[k] + 2: hn[k] + 2 + len(f)] = f.encode()
    blob[nmo: nmo + len(dn)] = dn.encode()
# ---- sections PE ----
FA, SA = 0x200, 0x1000
file = bytearray()
sections = []
def add(name, rv, vsize, raw, ch):
    sections.append(dict(name=name, rva=rv, vsize=vsize, raw=bytes(raw), ch=ch))
add(".text", rva(text["addr"]), text["size"], elf[text["off"]: text["off"] + text["size"]], 0x60000020)
add(".rdata", rva(rdata["addr"]), rdata["size"], elf[rdata["off"]: rdata["off"] + rdata["size"]], 0x40000040)
d0 = data["addr"]; draw = bytearray(idata["addr"] + idata["size"] - d0)
draw[: data["size"]] = elf[data["off"]: data["off"] + data["size"]]
draw[idata["addr"] - d0: idata["addr"] - d0 + idata["size"]] = elf[idata["off"]: idata["off"] + idata["size"]]
add(".data", rva(d0), bss["addr"] + bss["size"] - d0, draw, 0xC0000040)
add(".idata2", imp_rva, len(blob), blob, 0x40000040)
rel_rva = align(imp_rva + len(blob), 0x1000)
add(".reloc", rel_rva, max(len(rel), 8), rel if rel else bytes(8), 0x42000040)
hdr_size = 0x400
ptr = hdr_size
for s in sections:
    s["ptr"] = ptr; s["rawsize"] = align(len(s["raw"]), FA); ptr += s["rawsize"]
image_size = align(sections[-1]["rva"] + sections[-1]["vsize"], SA)
dos = bytearray(0x80); dos[0:2] = b"MZ"; struct.pack_into("<I", dos, 0x3C, 0x80)
pe = b"PE\0\0" + struct.pack("<HHIIIHH", 0x8664, len(sections), 0, 0, 0, 240, 0x0022)
opt = struct.pack("<HBBIIIIIQIIHHHHHHIIIIHHQQQQII", 0x20B, 2, 38, sections[0]["rawsize"], 0, 0, syms["mainCRTStartup"] - BASE, sections[0]["rva"], BASE, SA, FA,
                  6, 0, 0, 0, 6, 0, 0, image_size, hdr_size, 0, 2, 0x8160, 0x400000, 0x10000, 0x100000, 0x1000, 0, 16)
dirs = bytearray(16 * 8); struct.pack_into("<II", dirs, 8, imp_rva, desc_size); struct.pack_into("<II", dirs, 40, rel_rva, max(len(rel), 8))
shdrs = b"".join(struct.pack("<8sIIIIIIHHI", s["name"].encode(), s["vsize"], s["rva"], s["rawsize"], s["ptr"], 0, 0, 0, 0, s["ch"]) for s in sections)
head = bytes(dos) + pe + opt + bytes(dirs) + shdrs
assert len(head) <= hdr_size, len(head)
out = bytearray(head.ljust(hdr_size, b"\0"))
for s in sections: out += s["raw"].ljust(s["rawsize"], b"\0")
open(OUT, "wb").write(out)
print("OK ->", OUT, len(out), "octets ; entree RVA 0x%x ; %d fonctions importees depuis %d DLL" % (syms["mainCRTStartup"] - BASE, len(undef), nd))
