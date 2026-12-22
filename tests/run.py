"""Run native behavior tests; these do not substitute for the Wii link."""
from pathlib import Path
from subprocess import run

Path('build').mkdir(exist_ok=True)
cases = {
    'Array': [],
    'HashTable': [],
    'Brush': [],
    'PlayerPickupTarget': [],
    'PaintThinnerGameplay': [],
    'PaintThinnerCounterComponent': [
        '-ICode/Engine/Components', '-DPARTIAL_WAD', '-DCOUNTER_TRANSITIONS',
        'Code/Engine/WadFiles/WadComponent1.cpp'],
    'exceptions': ['src/__init_cpp_exceptions.cpp'],
}
for case, flags in cases.items():
    binary=Path('build')/(case+'_host.exe')
    run(['g++','-ICode/Engine',*flags,'tests/'+case+'.cpp','-o',binary],check=True)
    run([binary],check=True)
    print(case,'passed')
