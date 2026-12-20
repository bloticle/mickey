from pathlib import Path
import hashlib, json, subprocess, sys

image = Path('orig/SEME4Q.rvz')
root = Path('orig/SEME4Q')
dtk = Path('local/dtk.exe')

def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()

manifest = json.loads(Path('targets.json').read_text())['targets']

def verify(base):
    return [name for name, spec in manifest.items()
            if not (base/name).is_file() or (base/name).stat().st_size != spec['size']
            or sha(base/name) != spec['sha256']]

def inventory():
    boot = (root/'sys/boot.bin').read_bytes()
    if boot[:8] != b'SEME4Q\0\0':
        raise ValueError('Unexpected disc or revision')
    targets = {}
    for p in sorted(root.rglob('*')):
        if p.is_file() and p.suffix.lower() in {'.dol', '.rel', '.rso', '.elf'}:
            targets[p.relative_to(root).as_posix()] = dict(size=p.stat().st_size, sha256=sha(p))
    if 'sys/main.dol' not in targets:
        raise ValueError('Missing main executable')
    return targets

if __name__ == '__main__':
    if sys.argv[1:2] == ['extract'] and len(sys.argv) <= 3:
        if len(sys.argv) == 3:
            image = Path(sys.argv[2])
        if root.exists():
            sys.exit('Extraction path already exists')
        if sha(dtk) != '1782c628bbd13dc4ecd831ab33d96d5c818e7331942a89a7d344bfd148c78f6a':
            sys.exit('Expected dtk v1.9.1 Windows x86_64')
        subprocess.run([dtk,'disc','extract','--validate','-q',image,root], check=True)
        if inventory() != manifest:
            sys.exit('Unexpected target set or content')
    elif sys.argv[1:] == ['verify']:
        failed = verify(Path('build/SEME4Q'))
        if failed:
            sys.exit('Missing or different: ' + ', '.join(failed))
        print('All listed targets match')
    else:
        sys.exit('Usage: python retail.py extract|verify')
