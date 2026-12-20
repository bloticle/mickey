from pathlib import Path
from retail import root,manifest
for name in manifest:
 a=(root/name).read_bytes()
 b=(Path('build')/Path(name).name if name.endswith('.rel') else Path('build/SEME4Q')/name).read_bytes()
 print(name,len(a),len(b),sum(x!=y for x,y in zip(a,b)))
 print([(hex(i),a[i:i+4].hex(),b[i:i+4].hex()) for i in range(0,min(len(a),len(b)),4) if a[i:i+4]!=b[i:i+4]][:10])
