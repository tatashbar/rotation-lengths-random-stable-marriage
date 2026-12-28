"""Regenerate the full simulation in isolation. Python 3.10+ and g++ 11+."""
from pathlib import Path
from tempfile import TemporaryDirectory
from shutil import copy2, which
import subprocess
import os
import csv
here=Path(__file__).resolve().parent
with TemporaryDirectory() as d:
    p=Path(d)
    for f in ['run.sh','analyse.py','simulate.cpp']:
        copy2(here/f,p/f)
    subprocess.run([which('bash'),'run.sh'],cwd=p,check=True)
    for name in ['validation.txt','n100.csv','n200.csv','n500.csv','n1000.csv','n2000.csv','n4000.csv']:
        rel=Path('data')/name
        if (p/rel).read_text() != (here/rel).read_text():
            raise SystemExit(f'Mismatch in {rel}')
        print('Matched',name,flush=True)
    subprocess.run([os.sys.executable,'analyse.py'],cwd=p,check=True)
    assert (p/'summary.csv').read_text()==(here/'summary.csv').read_text()
    assert (p/'rotation_law.pdf').read_bytes().startswith(b'%PDF')
    print('Matched numeric table and regenerated figure')
