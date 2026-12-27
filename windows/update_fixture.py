"""CI only. Build disposable Windows updater with a bundled offline response."""
from pathlib import Path
import tempfile, shutil, hashlib, subprocess
with tempfile.TemporaryDirectory() as work:
    src=Path(work)/'windows'
    shutil.copytree('windows',src)
    for name in ['cycle.h','roster.h','timing.h']:
        shutil.copy(name,work)
    data=Path('downloads/EidoAnalyser.exe').read_bytes()
    h=hashlib.sha256(data).hexdigest()
    version=src/'version.h'
    version.write_text(version.read_text().replace('#define VERSION "v0.14.0"', '#define VERSION "v0.12.0"'))
    desktop=src/'desktop.h'
    s=desktop.read_text()
    fixture='''static D getRemote(W*server,W*url,void*dest,D cap){
 static const unsigned char bytes[]={'''+','.join(map(str,data))+'''};
 if(dest==imageData){memcpy(dest,bytes,sizeof bytes);return sizeof bytes;}
 return sprintf(dest,"[{\\"tag_name\\":\\"v0.14.0\\",\\"body\\":\\"EXE-SHA256='''+h+'''\\"}]");
}
'''
    desktop.write_text(s[:s.index('static D getRemote')]+fixture+s[s.index('static int windowsImage'):])
    net=src/'net.h'
    net.write_text(net.read_text().replace('int ok=post(SERVER)', 'int ok=unused?post(SERVER):0'))
    subprocess.run(['python3',src/'build.py'],check=True)
    shutil.copy(Path(work)/'Eido Analyser.exe','UpdateFixture.exe')
    # Loopback-only test build. Production keeps its fixed HTTPS endpoint.
    network=Path('windows/net.h').read_text()
    network=network.replace('eido-analyser.onrender.com','127.0.0.1').replace(',443,0)',',3097,0)').replace('0x00800000','0')
    net.write_text(network)
    main=src/'main.c'
    main.write_text(main.read_text().replace('peerUI=peerMs;dirty=1;', 'peerUI=peerMs;if(peerUI)SetWindowTextA(buttons[1],"Round trip received");dirty=1;'))
    subprocess.run(['python3',src/'build.py'],check=True)
    shutil.copy(Path(work)/'Eido Analyser.exe','LocalRelayTest.exe')
