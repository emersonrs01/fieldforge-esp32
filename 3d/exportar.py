"""Execute com Python no Windows: py exportar.py (requer OpenSCAD)."""
from pathlib import Path
import shutil, subprocess, sys
folder=Path(__file__).resolve().parent
exe=shutil.which('openscad') or next((str(p) for p in [folder/'ferramentas/openscad-2021.01/openscad.com',Path('C:/Program Files/OpenSCAD/openscad.com')] if p.exists()),None)
if not exe: sys.exit('Instale OpenSCAD ou use a copia portatil em ferramentas/.')
for part in ('base','tampa','alca','suporte_anel','cupom'):
    subprocess.run([exe,'--export-format','binstl','-o',str(folder/(part+'.stl')),'-D','part="'+part+'"',str(folder/'gabinete_v2.scad')],check=True)
subprocess.run([sys.executable,str(folder/'validar_stl.py')],check=True)
