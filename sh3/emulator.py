"""Talks to the separate test copy of PCSX2 in build/emulator (PINE, port 28311).

usage: python sh3/emulator.py status | read ADDRESS [WORDS] | write ADDRESS WORD
                              | shot FILE.png | key NAME [SECONDS] | save SLOT | load SLOT
Keys and pictures go to that emulator's own window only.
"""
import ctypes,socket,struct,sys,time
from ctypes import wintypes as W
PORT=28311
class Pine:
    def __init__(s):s.s=socket.create_connection(('127.0.0.1',PORT),5);s.s.settimeout(10)
    def _get(s,n):
        b=b''
        while len(b)<n:
            x=s.s.recv(n-len(b))
            if not x:raise OSError('closed')
            b+=x
        return b
    def send(s,body):
        s.s.sendall(struct.pack('<I',len(body)+4)+body);n,=struct.unpack('<I',s._get(4));r=s._get(n-4)
        if r[0]:raise OSError('the emulator refused the request')
        return r[1:]
    def read(s,at,words=1):
        out=[]
        for i in range(0,words,2000):
            n=min(2000,words-i);out+=struct.unpack('<%dI'%n,s.send(b''.join(struct.pack('<BI',2,at+4*(i+k)) for k in range(n))))
        return out
    def write(s,at,v):s.send(struct.pack('<BII',6,at,v&0xffffffff))
    def text(s,op):r=s.send(bytes([op]));return r[4:].split(b'\0')[0].decode()
    def status(s):return ['running','paused','stopped'][struct.unpack('<I',s.send(b'\x0f'))[0]]
    def state(s,op,slot):s.send(bytes([op,slot]))
u=ctypes.WinDLL('user32',use_last_error=True);k32=ctypes.WinDLL('kernel32');g=ctypes.WinDLL('gdi32')
for f,r in ((u.GetWindowDC,W.HDC),(g.CreateCompatibleDC,W.HDC),(g.CreateCompatibleBitmap,W.HBITMAP),(g.SelectObject,W.HGDIOBJ),(k32.OpenProcess,W.HANDLE)):f.restype=r
u.PrintWindow.argtypes=[W.HWND,W.HDC,W.UINT];g.SelectObject.argtypes=[W.HDC,W.HGDIOBJ];g.CreateCompatibleDC.argtypes=[W.HDC];g.CreateCompatibleBitmap.argtypes=[W.HDC,ctypes.c_int,ctypes.c_int]
g.GetDIBits.argtypes=[W.HDC,W.HBITMAP,W.UINT,W.UINT,ctypes.c_void_p,ctypes.c_void_p,W.UINT];u.PostMessageW.argtypes=[W.HWND,W.UINT,W.WPARAM,W.LPARAM]
u.ReleaseDC.argtypes=[W.HWND,W.HDC];g.DeleteObject.argtypes=[W.HGDIOBJ];g.DeleteDC.argtypes=[W.HDC];k32.CloseHandle.argtypes=[W.HANDLE]
def windows():
    """Windows of the test emulator only, found by the path of its program."""
    out=[]
    @ctypes.WINFUNCTYPE(W.BOOL,W.HWND,W.LPARAM)
    def one(h,_):
        pid=W.DWORD();u.GetWindowThreadProcessId(h,ctypes.byref(pid));p=k32.OpenProcess(0x1000,False,pid.value)
        if p:
            b=ctypes.create_unicode_buffer(600);n=W.DWORD(600)
            if k32.QueryFullProcessImageNameW(W.HANDLE(p),0,b,ctypes.byref(n)) and b.value.lower().endswith(r'build\emulator\pcsx2-qt.exe') and u.IsWindowVisible(h):
                r=W.RECT();u.GetWindowRect(h,ctypes.byref(r));out.append(((r.right-r.left)*(r.bottom-r.top),h,r.right-r.left,r.bottom-r.top))
            k32.CloseHandle(p)
        return True
    u.EnumWindows(one,0);return sorted(out,reverse=True)
def children(h):
    out=[h]
    @ctypes.WINFUNCTYPE(W.BOOL,W.HWND,W.LPARAM)
    def one(c,_):out.append(c);return True
    u.EnumChildWindows(W.HWND(h),one,0);return out
def shot(path):
    import zlib
    _,h,w,t=windows()[0];dc=u.GetWindowDC(W.HWND(h));m=g.CreateCompatibleDC(dc);b=g.CreateCompatibleBitmap(dc,w,t);g.SelectObject(m,b);u.PrintWindow(h,m,2)
    head=struct.pack('<IiiHHIIiiII',40,w,-t,1,32,0,0,0,0,0,0)+bytes(16);buf=ctypes.create_string_buffer(w*t*4);g.GetDIBits(m,b,0,t,buf,ctypes.create_string_buffer(head,len(head)),0)
    g.DeleteDC(m);g.DeleteObject(b);u.ReleaseDC(h,dc);px=bytearray(w*t*3);raw=buf.raw;px[0::3]=raw[2::4];px[1::3]=raw[1::4];px[2::3]=raw[0::4]
    z=zlib.compress(b''.join(b'\0'+bytes(px[y*w*3:(y+1)*w*3]) for y in range(t)),6);c=lambda k,d:struct.pack('>I',len(d))+k+d+struct.pack('>I',zlib.crc32(k+d))
    open(path,'wb').write(b'\x89PNG\r\n\x1a\n'+c(b'IHDR',struct.pack('>IIBBBBB',w,t,8,2,0,0,0))+c(b'IDAT',z)+c(b'IEND',b''))
KEYS={'start':0x0d,'select':8,'up':0x26,'down':0x28,'left':0x25,'right':0x27,'cross':0x4b,'circle':0x4c,'square':0x4a,'triangle':0x49,'l1':0x51,'r1':0x45,'l2':0x31,'r2':0x33}
def key(name,seconds=.15):
    v=KEYS[name];s=u.MapVirtualKeyW(v,0);e=(1<<24) if 0x25<=v<=0x28 else 0
    H=children(windows()[0][1])
    for h in H:u.PostMessageW(h,0x100,v,1|(s<<16)|e)
    time.sleep(seconds)
    for h in H:u.PostMessageW(h,0x101,v,1|(s<<16)|e|(3<<30))
if __name__=='__main__':
    a=sys.argv[1:]
    if not a:sys.exit(__doc__)
    if a[0]=='shot':shot(a[1])
    elif a[0]=='key':key(a[1],float(a[2]) if len(a)>2 else .15)
    else:
        p=Pine()
        if a[0]=='status':print(p.status(),p.text(0xb),p.text(0xc),p.text(0xd))
        elif a[0]=='read':print(' '.join('%08x'%x for x in p.read(int(a[1],16),int(a[2]) if len(a)>2 else 1)))
        elif a[0]=='write':p.write(int(a[1],16),int(a[2],16))
        elif a[0] in('save','load'):p.state(9 if a[0]=='save' else 10,int(a[1]))
        else:sys.exit(__doc__)
