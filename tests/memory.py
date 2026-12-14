"""Build-time regression check. Run from the project root with devkitA64 tools on PATH."""
from pathlib import Path
import hashlib, re, struct, subprocess, tempfile

def output(tool,*args):
    return subprocess.check_output(['aarch64-none-elf-'+tool,*args],text=True)

def require(cond,why):
    if not cond: raise SystemExit(why)

def check(name):
    elf=name+'.elf'
    data=Path(name+'.nro').read_bytes()
    symbols=output('nm','--defined-only',elf)
    names={line.split()[-1] for line in symbols.splitlines() if line.strip()}
    blocked={'__libnx_init_cwd','open','fopen','_open_r','_fopen_r','_write_r',
             'mkdir','opendir','unlink','rename','rmdir','mkstemps','stat','lstat',
             'access','readlink','realpath','_stat_r','_unlink_r','_rename_r'}
    bad={s for s in names if re.match(r'^(fs[A-Z]|fsdev|romfs[A-Z])',s) or s in blocked}
    require(not bad,f'{elf} unexpected filesystem symbols: {sorted(bad)}')
    def dis(fn):
        return output('objdump','-d','--disassemble='+fn,elf)
    require(' T __appInit' in symbols and '<__appInit>' in dis('__libnx_init'),'startup hook missing')
    init=dis('__appInit')
    for call in ['smInitialize','appletInitialize','timeInitialize','hidInitialize','__nx_win_init']:
        require('<'+call+'>' in init,'Missing '+call)
    require('__wrap__write_r' in names,'Unverified output path')
    if name.endswith('GL'):
        require(init.count('<setenv>')>=4 and init.index('<setenv>')<init.index('<__nx_win_init>'),'GL policy order')
        for option in ('MESA_SHADER_CACHE_DISABLE','MESA_LOG','MESA_DEBUG','EGL_LOG_LEVEL'):
            require(option.encode()+b'\0' in data,option)
        for fn in ('nvkmd_nvgpu_native_profile_log_start','ouncevk_debug_sync_flags_load','mesa_log_init_once'):
            if fn in names: require('<__wrap_fopen>' in dis(fn),'File probe changed: '+fn)
        require('<__nx_gpu_exit>' in dis('__appExit'),'GPU cleanup missing')
    off=struct.unpack_from('<I',data,24)[0]
    require(data[off:off+4]==b'ASET' and struct.unpack_from('<QQ',data,off+40)==(0,0),'Unexpected asset layout')
    for asset in (Path('art.bin').read_bytes(),Path('assets/ink.wav').read_bytes()[44:]):
        require(asset in data[:off],'Missing embedded asset')
    with tempfile.TemporaryDirectory() as folder:
        out=Path(folder)/'check.nro'
        subprocess.run(['elf2nro',elf,str(out),'--icon=assets/icon.jpg','--nacp=ZemTest.nacp'],check=True)
        require(out.read_bytes()==data,'Packaged NRO differs from checked ELF')
    print(name,'PASS',hashlib.sha256(data).hexdigest())

for name in ('ZemTest-Lichii','ZemTest-GL'):
    check(name)
