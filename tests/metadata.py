"""Check the icon and display title in both packaged NROs."""
import struct
from pathlib import Path
for filename in ['ZemTest-Lichii.nro','ZemTest-GL.nro']:
    data=Path(filename).read_bytes()
    offset,=struct.unpack_from('<I',data,0x18)
    aset=data[offset:]
    assert aset[:4]==b'ASET'
    io,il,no,nl=struct.unpack_from('<4Q',aset,8)
    assert aset[io:io+il]==Path('assets/icon.jpg').read_bytes()
    nacp=aset[no:no+nl]
    assert nacp==Path('ZemTest.nacp').read_bytes()
    titles=[nacp[i:i+512].split(b'\0')[0] for i in range(0,16*768,768)]
    print(filename,titles, nacp[0x3060:0x3070])
    assert titles==[b'ZemTest']*16
    assert nacp[0x3060:0x3070].rstrip(b"\0")==b"0.6.0"
