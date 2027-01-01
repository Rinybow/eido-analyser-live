"""Generate deterministic PE icons and a standard-user manifest without an SDK."""
from struct import pack

def icon(n):
    pixels = bytearray()
    for y in reversed(range(n)):
        for x in range(n):
            samples = []
            for a in range(4):
                for b in range(4):
                    u = (2*x + (a+.5)/2)/n-1
                    v = (2*y + (b+.5)/2)/n-1
                    if u*u+v*v > .97:
                        continue
                    # Crescent framing an angular, fork-crowned Eidolon.
                    gold = (u+.06)**2+v*v < .61 and (u-.16)**2+(v+.14)**2 > .43
                    x0 = abs(u-.18)
                    crown = -.58 < v < -.06 and abs(x0-(.07-v*.37)) < .07+v*.08
                    head = abs(u-.18)*1.3+abs(v+.09) < .20
                    torso = .05 < v < .49 and x0 < .18-.23*v
                    arms = .05 < v < .47 and abs(x0-(.22+.25*v)) < .063
                    shoulder = .02 < v < .18 and x0 < .34-v*.65
                    core = x0+abs(v-.19) < .078
                    body = crown or head or torso or arms or shoulder
                    samples.append((43,24,12) if core else (224,231,109) if body
                                   else (133,211,255) if gold else (43,24,12))
            for channel in range(3):
                pixels.append(sum(s[channel] for s in samples)//max(1,len(samples)))
            pixels.append((255*len(samples)+8)//16)
    return pack('<IiiHHIIiiII',40,n,2*n,1,32,0,len(pixels),0,0,0,0)+pixels+bytes(((n+31)//32)*4*n)

def resources(rva):
    sizes = [16,32,48,64,128]
    icons = {i:icon(n) for i,n in enumerate(sizes,1)}
    group = pack('<HHH',0,1,len(sizes))
    for i,n in enumerate(sizes,1):
        group += pack('<BBBBHHIH',n,n,0,0,1,32,len(icons[i]),i)
    manifest = b'''<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
<assemblyIdentity name="EidoAnalyser" type="win32" version="0.17.0.0" processorArchitecture="amd64"/>
<trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges>
<requestedExecutionLevel level="asInvoker" uiAccess="false"/>
</requestedPrivileges></security></trustInfo></assembly>'''
    tree = {3:icons,14:{1:group},24:{1:manifest}}
    buf = bytearray()
    def directory(entries):
        offset = len(buf)
        buf.extend(pack('<IIHHHH',0,0,0,0,0,len(entries))+bytes(8*len(entries)))
        for i,(key,value) in enumerate(entries.items()):
            if isinstance(value,dict):
                target = directory(value)|0x80000000
            else:
                target = len(buf)
                buf.extend(pack('<IIII',rva+target+16,len(value),0,0)+value)
                buf.extend(bytes(-len(buf)%4))
            pos = offset+16+i*8
            buf[pos:pos+8] = pack('<II',key,target)
        return offset
    directory({kind:{idx:{1033:data} for idx,data in items.items()} for kind,items in tree.items()})
    return buf
