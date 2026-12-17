import struct,sys
class PE:
    def __init__(self,path):
        self.p=path; self.b=open(path,'rb').read()
        e=self.u32(0x3c); assert self.b[e:e+4]==b'PE\0\0'
        n=struct.unpack_from('<H',self.b,e+6)[0]; opt=e+24
        magic=struct.unpack_from('<H',self.b,opt)[0]
        self.imagebase=struct.unpack_from('<I',self.b,opt+28)[0]
        self.secs=[]
        so=opt+struct.unpack_from('<H',self.b,e+20)[0]
        for i in range(n):
            o=so+i*40
            name=self.b[o:o+8].rstrip(b'\0').decode('ascii','replace')
            vs,va,rs,rp=struct.unpack_from('<IIII',self.b,o+8)
            self.secs.append((name,va,vs,rs,rp))
    def u32(self,o): return struct.unpack_from('<I',self.b,o)[0]
    def off(self,va):
        r=va-self.imagebase
        for name,secva,vs,rs,rp in self.secs:
            if secva<=r<secva+max(vs,rs): return rp+(r-secva)
        raise ValueError('unmapped %x'%va)
    def bytes(self,va,n): o=self.off(va); return self.b[o:o+n]
    def d(self,va): return struct.unpack('<d',self.bytes(va,8))[0]
    def f(self,va): return struct.unpack('<f',self.bytes(va,4))[0]
    def i(self,va): return struct.unpack('<i',self.bytes(va,4))[0]
if __name__=='__main__':
    pe=PE(r'D:\JMatPro7\temper.exe')
    print('imagebase',hex(pe.imagebase),'sections',[(n,hex(va),hex(vs),hex(rp)) for n,va,vs,rs,rp in pe.secs])
    for a in sys.argv[1:]:
        va=int(a,16)
        try: print(hex(va),'double',pe.d(va),'float',pe.f(va),'i32',pe.i(va),'hex',pe.bytes(va,8).hex())
        except Exception as ex: print(hex(va),'ERR',ex)
