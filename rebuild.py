from functools import cache
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import subprocess,json,sys,hashlib,shutil
from retail import sha,manifest
from tools.recovered import registered as recovered, staged_source, startup_job, dol_symbols
def run(*args):
    subprocess.run(args,check=True)
mw=Path('local/Wii/1.3')
_compile_jobs=[]
_cache_dir=Path('build/.obj_cache')
def split_key():
    paths=('config/config.yml','config/splits.txt','config/symbols.txt',
           'config/rel-splits.txt','config/rel-symbols.txt')
    h=hashlib.sha256()
    for path in paths:
        data=Path(path).read_bytes()
        h.update(path.encode())
        h.update(len(data).to_bytes(8,'big'))
        h.update(data)
    h.update(bytes([have_gamebryo()]))
    return h.hexdigest()
@cache
def _header_digest(directory):
    h=hashlib.sha256()
    for path in sorted(directory.glob('*.h')):
        h.update(path.name.encode())
        h.update(path.read_bytes())
    return h.digest()
def _compile_key(src,extra,alignment):
    h=hashlib.sha256()
    h.update(Path(src).read_bytes())
    h.update(('\0'.join([str(alignment),*extra])).encode())
    # Include sibling headers from any -i directory so header edits invalidate cache
    for i,tok in enumerate(extra):
        if tok=='-i' and i+1<len(extra):
            inc=Path(extra[i+1])
            if inc.is_dir():
                h.update(_header_digest(inc))
    return h.hexdigest()
def _run_compile(job):
    src,out,extra,alignment=job
    _cache_dir.mkdir(parents=True,exist_ok=True)
    cached=_cache_dir/(_compile_key(src,extra,alignment)+'.o')
    if cached.exists():
        shutil.copyfile(cached,out)
        return
    run(mw/'mwcceppc.exe','-proc','gekko','-O4,p','-func_align',str(alignment),'-fp','hard','-Cpp_exceptions','off','-RTTI','off',*extra,'-c',src,'-o',out)
    shutil.copyfile(out,cached)
def _fix_abs_sym_sections(elf_path):
    """Map SHN_ABS LCF alias symbols inside real sections back to their section index for dtk rel make."""
    import struct
    data=bytearray(elf_path.read_bytes())
    shoff=struct.unpack_from('>I',data,32)[0]
    shentsize,shnum,_=struct.unpack_from('>HHH',data,46)
    secs=[struct.unpack_from('>IIIIIIIIII',data,shoff+i*shentsize) for i in range(shnum)]
    ranges=[(i,s[3],s[3]+s[5]) for i,s in enumerate(secs) if s[1] in (1,8) and (s[2]&2) and s[5]>0]
    symtab=next(s for s in secs if s[1]==2)
    off,sz=symtab[4],symtab[5]
    changed=0
    for j in range(0,sz,16):
        val=struct.unpack_from('>I',data,off+j+4)[0]
        shndx=struct.unpack_from('>H',data,off+j+14)[0]
        if shndx==0xFFF1:
            for si,lo,hi in ranges:
                if lo<=val<hi:
                    struct.pack_into('>H',data,off+j+14,si)
                    changed+=1
                    break
    if changed:
        elf_path.write_bytes(data)

def _defined_elf_symbols(objects, small_data_only=False):
    """Return symbols provided by input objects.

    LCF aliases are useful for recovered references whose defining object is
    still absent.  They must not shadow a real definition, especially for
    small-data objects.  MWCC emits SDA relocations based on the defining
    section and the linker rejects an absolute alias as a large-data symbol.
    """
    import struct
    defined=set()
    for path in objects:
        try:
            data=Path(path).read_bytes()
            if data[:4] != b'\x7fELF' or len(data) < 52:
                continue
            shoff=struct.unpack_from('>I',data,32)[0]
            shentsize,shnum,shstrndx=struct.unpack_from('>HHH',data,46)
            sections=[struct.unpack_from('>IIIIIIIIII',data,shoff+i*shentsize)
                      for i in range(shnum)]
            shstr=sections[shstrndx] if 0 <= shstrndx < shnum else None
            shnames=data[shstr[4]:shstr[4]+shstr[5]] if shstr else b''
            for sec in sections:
                if sec[1] != 2:  # SHT_SYMTAB
                    continue
                stridx=sec[6]
                if not 0 <= stridx < shnum:
                    continue
                strsec=sections[stridx]
                strings=data[strsec[4]:strsec[4]+strsec[5]]
                entsize=sec[9] or 16
                for off in range(sec[4],sec[4]+sec[5],entsize):
                    if off+16 > len(data):
                        break
                    name_off=struct.unpack_from('>I',data,off)[0]
                    binding=data[off+12] >> 4
                    shndx=struct.unpack_from('>H',data,off+14)[0]
                    if binding not in (1,2) or shndx == 0 or name_off >= len(strings):
                        continue
                    if small_data_only:
                        if not 0 <= shndx < shnum:
                            continue
                        sname=shnames[sections[shndx][0]:].split(b'\0',1)[0]
                        if sname not in (b'.sdata',b'.sbss',b'.sdata2',b'.sbss2'):
                            continue
                    name=strings[name_off:].split(b'\0',1)[0].decode('utf-8','replace')
                    if name:
                        defined.add(name)
                break
        except (OSError,struct.error):
            continue
    return defined

def compile_unit(src,out,*extra,alignment=4):
    if _compile_jobs is not None:
        _compile_jobs.append((src,out,list(extra),alignment))
    else:
        _run_compile((src,out,list(extra),alignment))
interface_units = {'InterfaceDefaults', 'InterfaceID', 'InterfaceHooks', 'InterfaceCleanup'}
interface_source = 'Code/Engine/Components/PropertyInterface.cpp'

def compile_interface(unit, out):
    bindings=json.loads(Path('config/interface_bindings.json').read_text())
    compile_unit(interface_source,out,'-i','Code/Engine','-sdata','0','-sdata2','0',
                 '-D'+unit, *[f'-D{name}={label}' for name,label in bindings.items()])

def dds_include_dir():
    """Use the external GetFormat definition called by all three DDS readers."""
    headers = Path('build/gb_inc')
    header = (headers / 'NiPixelFormat.h').read_text()
    methods = (headers / 'NiPixelFormat.inl').read_text()
    start = methods.index('inline NiPixelFormat::Format NiPixelFormat::GetFormat() const')
    end = methods.index('\n}', start) + 2
    # Keep the override private to this unit. Include the inline bodies in the
    # generated header so the existing object cache hashes them as well.
    override = Path('build/gb_dds')
    override.mkdir(exist_ok=True)
    (override / 'NiPixelFormat.h').write_text(
        header.replace('#include "NiPixelFormat.inl"', methods[:start] + methods[end:]))
    return str(override.resolve())


def prepare_gamebryo_lock_headers():
    """Apply the retail Wii ABI corrections used by the recovered lock TUs."""
    inc = Path('build/gb_inc')
    mesh = inc / 'NiMesh.h'
    if mesh.exists():
        text = mesh.read_text()
        marker = '    // DataStream groups\n'
        pad = '''    // Retail Wii has a 0x1c-byte base-class span before stream fields.\n#ifdef NIMESH_LOCK_LAYOUT_ADJUST\n    NiUInt8 m_auiLockLayoutPad[0x1c];\n#endif\n\n'''
        # Generated headers can retain an older hand-applied comment from a
        # previous build.  The field name is the stable idempotence marker.
        if 'm_auiLockLayoutPad[0x1c]' not in text and marker in text:
            mesh.write_text(text.replace(marker, pad + marker, 1))
    for name in ('NiObject.h', 'NiDataStream.h'):
        path = inc / name
        if not path.exists():
            continue
        text = path.read_text()
        old = '''    virtual bool GetStreamableRTTIName(char* acName, \n        unsigned int uiMaxSize) const;'''
        new = '''#ifdef NIMESH_LOCK_LAYOUT_ADJUST\n    bool GetStreamableRTTIName(char* acName, unsigned int uiMaxSize) const;\n#else\n    virtual bool GetStreamableRTTIName(char* acName, unsigned int uiMaxSize) const;\n#endif'''
        if old in text:
            text = text.replace(old, new, 1)
        if name == 'NiDataStream.h':
            old = '    virtual bool IsLockRequestValid(NiUInt8 uiLockMask) const;'
            new = '''#ifdef NIMESH_LOCK_LAYOUT_ADJUST\n    bool IsLockRequestValid(NiUInt8 uiLockMask) const;\n#else\n    virtual bool IsLockRequestValid(NiUInt8 uiLockMask) const;\n#endif'''
            if old in text:
                text = text.replace(old, new, 1)
        path.write_text(text)

def validate_split(split):
    config = json.loads((split / 'config.json').read_text())
    modules = [unit for module in config.get('modules', []) for unit in module['units']]
    for manifest_path, units in [('config/splits.txt', config['units']),
                                 ('config/rel-splits.txt', modules)]:
        expected = {line[:-1] for line in Path(manifest_path).read_text().splitlines()
                    if line.endswith(':') and not line.startswith(('#', ' ', '\t', 'Sections:'))}
        produced = {unit['name'] for unit in units if not unit['autogenerated']}
        missing = expected - produced
        if missing:
            raise ValueError(f'{manifest_path}: DTK omitted {len(missing)} source units including {min(missing)}')


def have_gamebryo():
    return Path('build/gb_inc/NiPixelFormat.h').exists()

def split_config():
    """Return the DTK config for this checkout.

    The writable tables of the two stream lock units sit among data linked before
    their own library, which DTK 1.9.1 rejects as a cyclic link order. The LCF
    aliases already pin those vtables, so leave the tables unassigned in every
    configuration; assigning them reintroduces the cycle whenever the units are
    split from source (with or without Gamebryo headers).
    """
    text=Path('config/splits.txt').read_text()
    for span in ('0x806CDDFC end:0x806CDE08','0x806D56C0 end:0x806D56D0'):
        text=text.replace(f'    .data start:{span}\n','')
    local=Path('build/local_config')
    local.mkdir(parents=True,exist_ok=True)
    (local/'splits.txt').write_text(text,newline='\n')
    config=Path('config/config.yml').read_text()
    (local/'config.yml').write_text(config.replace('config/splits.txt',(local/'splits.txt').as_posix()))
    return local/'config.yml'

def link(split):
    global _compile_jobs
    prepare_gamebryo_lock_headers()
    _compile_jobs=[]
    config=json.loads((split/'config.json').read_text())
    sdk_defs=[f'-D{k}={v}' for k,v in json.loads(Path('config/sdk_bindings.json').read_text()).items()]
    objects=[]
    recovered_objects=[]
    startup_names=[]
    # Gamebryo units compile against external SDK headers that cannot be shipped.
    # Without them, link the split's original objects so other work can be verified.
    retail_gamebryo=[] if have_gamebryo() else [
        unit for unit in config['units']
        if not unit['autogenerated'] and unit['name'].startswith('Code/ThirdParty/Gamebryo/')
        and Path(unit['name']).stem not in recovered()]
    if retail_gamebryo:
        print(f'WARNING: Gamebryo headers missing. Linking {len(retail_gamebryo)} Gamebryo units from '
              'original objects. Do not refresh progress from this build.')
    for unit in config['units']:
        if unit in retail_gamebryo:
            objects.append(unit['object'])
            continue
        if unit['name']=='__init_cpp_exceptions.cpp':
            compile_unit('src/'+unit['name'],'build/__init_cpp_exceptions.o')
            objects.append('build/__init_cpp_exceptions.o')
        elif unit['name']=='memory.c':
            compile_unit('src/memory.c','build/memory.o')
            objects.append('build/memory.o')
        elif not unit['autogenerated']:
            name=unit['name']
            out='build/'+Path(name).stem+'.o'
            if Path(name).stem in recovered():
                row=recovered()[Path(name).stem]
                compile_unit(staged_source(row),out,*row['flags'])
                recovered_objects.append(out)
                entry=startup_job(unit,out)
                if entry:
                    compile_unit(*entry)
                    startup_names.append(entry[-1].split('=')[1])
                    objects.append(out)
                    out=entry[1]
            elif Path(name).stem.startswith('HkReflection_'):
                from tools import havok_reflection
                key = Path(name).stem
                compile_unit(havok_reflection.source(key), out, *havok_reflection.flags(key))
                recovered_objects.append(out)
            elif name.startswith('Code/AutoRecovered/TrivialDOL_'):
                compile_unit('Code/AutoRecovered/LinkedTrivial_DOL.cpp',out,
                             '-DTRIVIAL_START=0x'+Path(name).stem.split('_')[-1],
                             '-sdata','0','-sdata2','0')
            elif Path(name).stem in interface_units:
                compile_interface(Path(name).stem,out)
            elif name=='Code/Engine/Components/ComponentIdentity.cpp':
                compile_unit(name,out,'-DCOMPONENT_PATH_RUNTIME','-DResetPath=fn_80428048',
                             '-DBasePath=fn_804280F4','-DRootPath=fn_804280F8')
            elif name=='Code/Engine/NiSystem/NiMemObject.cpp':
                compile_unit(name,out,'-i','Code/Engine','-sdata','0','-sdata2','0',
                             '-DmemoryManager=lbl_80768140','-DuseFallback=lbl_80768148',
                             '-DAllocateFallback=fn_805032D0','-DIsFallback=fn_80503504',
                             '-DFreeFallback=fn_805034C8')
            elif name.startswith('Code/ThirdParty/MSL/'):
                compile_unit(name,out,'-use_lmw_stmw','on','-inline','auto',
                             '-str','pool,readonly','-enum','int','-sdata','8','-sdata2','8',
                             '-Dmalloc=fn_8000B650','-Dfree=fn_8000B8B4',
                             '-D__StringRead=fn_80018D70',
                             '-Dstrncmp=fn_80019340','-Dstrrchr=fn_80019950',
                             '-Dstrpbrk=fn_80019998','-Dstrspn=fn_80019A40',
                             '-Dstrtok=fn_80019B88','-Dstrstr=fn_80019CAC',
                             '-D__strtold=fn_8001A17C',
                             '-Dstrtod=fn_8001B4A0','-Datof=fn_8001B528',
                             '-D__strtoul=fn_8001B584','-D__strtoull=fn_8001B998',
                             '-Dstrtoul=fn_8001BE40','-Dstrtoull=fn_8001BEE8',
                             '-Dstrtol=fn_8001BF98','-Datoi=fn_8001C084',
                             '-Dtowupper=fn_8001DB6C','-Dtowlower=fn_8001DB98',
                             '-Dwmemcpy=fn_8001DBC4','-Dwmemchr=fn_8001DBCC',
                             '-Dfwide=fn_8001FF24','-D__fwide=fn_8001FF28',
                             '-D__get_clock=fn_8001FFA0','-D__get_time=fn_8001FFC8',
                             '-D__to_gm_time=fn_80020004','-D__isdst=fn_8002000C',
                             '-D__read_console=fn_80020014','-D__delete_file=fn_800200E4',
                             '-D__rename_file=fn_800200EC','-D__temp_file_name=fn_800200F4',
                             '-Dabort=fn_800200FC','-Draise=fn_80019000',
                             '-D__aborting=lbl_806FD200',
                             '-DInitializeUART=fn_805F6980','-DReadUARTN=fn_805F69D0',
                             '-D__TRK_access_console=fn_8002838C',
                             '-Dstrlwr=fn_800249FC','-Dstricmp=fn_80024A50',
                             '-Dstrcmpi=fn_80024AF8','-Dwcsicmp=fn_80024B9C',
                             '-D__msl_add=fn_8001002C',
                             '-D__msl_ladd=fn_8001008C','-D__msl_ldiv=fn_80010150',
                             '-D__msl_lmod=fn_800101C8','-D__msl_lmul=fn_800100EC',
                             '-D__msl_mod=fn_800101C8',
                             '-Dabs=fn_8000FFC0','-Ddiv=fn_8000FFD0','-Dldiv=fn_80010150',
                             '-Dtime2tm=fn_8001C26C','-D__tm2time=fn_8001C440',
                             '-D__empty_str=lbl_806FDBC0',
                             '-Dsqrt=fn_800071F0',
                             '-D__float_nan=lbl_806FC540',
                             *sdk_defs)
            elif name.startswith('Code/ThirdParty/Revolution/GX'):
                compile_unit(name,out,'-i','Code/ThirdParty/Revolution',
                             '-use_lmw_stmw','off','-inline','noauto',
                             '-str','pool,readonly','-enum','int','-sdata','8','-sdata2','8',
                             '-Dsqrt=fn_800071F0',
                             '-D__GetImageTileCount=fn_805B3860',
                             '-DGXAdjustForOverscan=fn_805B26C0','-DGXSetDispCopySrc=fn_805B2820',
                             '-DGXSetTexCopySrc=fn_805B2860','-DGXSetDispCopyDst=fn_805B28A0',
                             '-DGXSetTexCopyDst=fn_805B28D0','-DGXSetDispCopyFrame2Field=fn_805B29E0',
                             '-DGXSetCopyClamp=fn_805B2A00','-DGXGetYScaleFactor=fn_805B2A30',
                             '-DGXSetDispCopyYScale=fn_805B2C60','-DGXSetCopyClear=fn_805B2D30',
                             '-DGXSetCopyFilter=fn_805B2DB0','-DGXSetDispCopyGamma=fn_805B2FA0',
                             '-DGXCopyDisp=fn_805B2FC0','-DGXCopyTex=fn_805B3100',
                             '-DGXClearBoundingBox=fn_805B3260',
                             '-DGXSetGPMetric=fn_805B6170','-DGXReadGPMetric=fn_805B6990',
                             '-DGXClearGPMetric=fn_805B6B20','-DGXReadXfRasMetric=fn_805B6B30',
                             '-DGXInitLightAttn=fn_805B32A0','-DGXInitLightPos=fn_805B32C0',
                             '-DGXInitLightDir=fn_805B32D0','-DGXInitSpecularDir=fn_805B32F0',
                             '-DGXInitLightColor=fn_805B3400','-DGXLoadLightObjImm=fn_805B3410',
                             '-DGXSetChanAmbColor=fn_805B3490','-DGXSetChanMatColor=fn_805B3570',
                             '-DGXSetNumChans=fn_805B3650','-DGXSetChanCtrl=fn_805B3680',
                             '-DGXSetFog=fn_805B5380','-DGXSetFogRangeAdj=fn_805B55B0',
                             '-DGXSetBlendMode=fn_805B56C0','-DGXSetColorUpdate=fn_805B5710',
                             '-DGXSetAlphaUpdate=fn_805B5740','-DGXSetZMode=fn_805B5770',
                             '-DGXSetZCompLoc=fn_805B57B0','-DGXSetPixelFmt=fn_805B57E0',
                             '-DGXSetDither=fn_805B5890','-DGXSetDstAlpha=fn_805B58C0',
                             '-DGXSetFieldMask=fn_805B58F0','-DGXSetFieldMode=fn_805B5930',
                             '-DGXBeginDisplayList=fn_805B59A0','-DGXEndDisplayList=fn_805B5A60',
                             '-DGXCallDisplayList=fn_805B5B10',
                             '-DGXFlush=fn_805B17C0','-DGXGetCPUFifo=fn_805B0520',
                             '-DGXResetWriteGatherPipe=fn_805B1820',
                             '-DGXGetFifoCount=fn_805B0660',
                             '-DGXGetFifoWrap=fn_805B0670','-D__GXSetDirtyState=fn_805B20B0',
                             '-D__GXSendFlushPrim=fn_805B2480',
                             *sdk_defs,
                             alignment=16)
            elif name=='Code/ThirdParty/Revolution/EXIBios.c':
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','auto','-opt','noschedule',
                             '-str','reuse','-enum','int','-sdata','8','-sdata2','8',
                             '-D__OSGetInterruptHandler=fn_8059E970',
                             '-DOSGetAppType=fn_80599190',
                             '-DEXISetExiCallback=fn_805A6830',
                             *sdk_defs,
                             alignment=16)
            elif name=='Code/ThirdParty/Revolution/dvdfs.c':
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','noauto','-ipa','file',
                             '-str','reuse','-enum','int','-sdata','8','-sdata2','8',
                             
                             
                             '-DOSWakeupThread=fn_805A33B0',
                             '-DDVDReadAbsAsyncPrio=fn_805BB720','-DDVDCancel=fn_805BBE30',
                             '-D__DVDShift=__DVDLayoutFormat',
                             *sdk_defs,
                             alignment=16)
            elif name=='Code/ThirdParty/Revolution/SISamplingRate.c':
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','noauto',
                             '-str','reuse','-enum','int','-sdata','8','-sdata2','8',
                             *sdk_defs,
                             alignment=16)
            elif name=='Code/ThirdParty/Revolution/dvderror.c':
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','noauto','-ipa','file',
                             '-str','reuse','-enum','int','-sdata','8','-sdata2','8',
                             *sdk_defs,
                             alignment=16)
            elif name=='Code/ThirdParty/Revolution/dvdqueue.c':
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','auto','-ipa','file',
                             '-str','reuse','-enum','int','-sdata','8','-sdata2','8',
                             *sdk_defs,
                             alignment=16)
            elif name.startswith('Code/ThirdParty/Revolution/dvd'):
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','noauto','-ipa','file',
                             '-str','reuse','-enum','int','-sdata','8','-sdata2','8',
                             '-Dstrncmp=fn_80019340',
                             '-DSCGetProductGameRegion=fn_805D1D80',
                             '-D__DVD_FatalMsgJP=lbl_8069DC08',
                             '-D__DVD_FatalMsgEU=lbl_8069DC24',
                             *sdk_defs,
                             alignment=16)
            elif name=='Code/ThirdParty/Revolution/nand.c':
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','noauto',
                             '-str','pool,readonly','-enum','int','-sdata','8','-sdata2','8',
                             *sdk_defs,
                             alignment=16)
            elif name=='Code/ThirdParty/Revolution/NANDOpenClose.c':
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','noauto',
                             '-str','reuse','-enum','int','-sdata','8','-sdata2','8',
                             *sdk_defs,
                             alignment=16)
            elif name=='Code/ThirdParty/Revolution/GXTev.c':
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','noauto',
                             '-i','Code/ThirdParty/Revolution',
                             '-str','pool,readonly','-enum','int','-sdata','8','-sdata2','8',
                             *sdk_defs,
                             alignment=16)
            elif name.startswith('Code/ThirdParty/Revolution/'):
                compile_unit(name,out,'-use_lmw_stmw','off','-inline','auto',
                             '-str','reuse','-enum','int','-sdata','8','-sdata2','8',
                             '-DPPCSync=fn_80597BD0','-DPPCMfwpar=fn_80597CD0',
                             '-DOSSetPeriodicAlarm=fn_80599590','-DOSCancelAlarm=fn_80599620',
                             '-DOSSetAlarmUserData=fn_80599A50','-DOSGetAlarmUserData=fn_80599A60',
                             '-DOSSetAlarmTag=fn_80599A70','-DOSCancelAlarms=fn_80599A80',
                             '-DOSAllocFromHeap=fn_80599BE0','-DOSFreeToHeap=fn_80599CE0',
                             '-DOSAllocFromMEM2ArenaLo=fn_80599E60',
                             
                             
                             '-DIPCReInit=fn_805D2B10',
                             
                             
                             
                             '-DOSGetIPCBufferHi=fn_805A3C60','-DOSGetIPCBufferLo=fn_805A3C70',
                             '-DOSInitSemaphore=fn_805A1E00',
                             
                             '-DEXIAttach=fn_805A6A40','-DEXIDetach=fn_805A6B60',
                             
                             
                             
                             
                             
                             
                             
                             
                             '-DSCFindByteArrayItem=fn_805D0BA0','-DSCReplaceByteArrayItem=fn_805D0C80',
                             '-DSCFindU8Item=fn_805D0DB0','-DSCFindS8Item=fn_805D0E90',
                             '-DSCFindU32Item=fn_805D0F70','-DSCReplaceU8Item=fn_805D1050',
                             '-DSCGetProductArea=fn_805D1CF0',
                             '-D__DSP_debug_printf=fn_805CAF60',
                             '-D__DSPHandler=fn_805CAFB0',
                             '-D__DSP_boot_task=fn_805CB590',
                             '-D__DSP_insert_task=fn_805CB720',
                             '-D__DSP_rude_task_pending=lbl_806FD910',
                             '-D__DSP_rude_task=lbl_806FD914',
                             '-D__DSP_tmp_task=lbl_806FD918',
                             '-D__DSP_last_task=lbl_806FD91C',
                             '-D__DSP_first_task=lbl_806FD920',
                             '-D__DSP_curr_task=lbl_806FD924',
                             '-DDCStoreRange=fn_8059A3E0','-DDCStoreRangeNoSync=fn_8059A440',
                             '-DLCEnable=fn_8059A5E0',
                             '-DOSGetCurrentContext=fn_8059AB60','-DOSSaveContext=fn_8059AB70',
                             '-DOSSwitchStack=fn_8059ACE0','-DOSSwitchFiber=fn_8059AD10',
                             '-DOSInitContext=fn_8059AD70',
                             '-D__OSGetInterruptHandler=fn_8059E970','-D__OSDispatchInterrupt=fn_8059EDB0',
                             '-DConfig24MBWrapper=fn_805A0450',
                             '-DOSInitMessageQueue=fn_8059FAF0','-DOSSendMessage=fn_8059FB50',
                             '-DOSReceiveMessage=fn_8059FC20','-DOSJamMessage=fn_8059FD00',
                             '-DOSInitMutex=fn_805A0570','-DOSLockMutex=fn_805A05B0',
                             '-DOSUnlockMutex=fn_805A0690','-D__OSUnlockAllMutex=fn_805A0760',
                             '-DOSTryLockMutex=fn_805A07D0','-DOSInitCond=fn_805A0890',
                             '-DOSWaitCond=fn_805A08A0','-DOSSignalCond=fn_805A0980',
                             
                             '-DOSGetCurrentThread=fn_805A2190','-D__OSGetEffectivePriority=fn_805A2290',
                             '-D__OSSystemCallVectorStart=fn_805A1E60','-D__OSPromoteThread=fn_805A2480','-DOSWakeupThread=fn_805A33B0',
                             '-D__OSTimeToSystemTime=fn_805A3680','-DOSTicksToCalendarTime=fn_805A36E0',
                             '-D__DVDTestAlarm=fn_805BC5B0',
                             '-D__OSFpscrEnableBits=lbl_806FCD38',
                             *sdk_defs,
                             alignment=16)
            elif name.startswith('Code/ThirdParty/Gamebryo/'):
                gb_extra=['-gccinc','-i',str(Path('.').resolve()),
                          '-i',str(Path(name).parent.resolve()),
                          '-i',str(Path('build/gb_shim').resolve()),
                          '-prefix',str(Path('build/gb_shim/NiWiiShim.h').resolve()),
                          '-i',str(Path('build/gb_inc').resolve()),
                          '-fp','fmadd','-Cpp_exceptions','off','-RTTI','off',
                          '-use_lmw_stmw','on','-inline','on,noauto','-str','pool,readonly',
                          '-enum','int','-sdata','0','-sdata2','0']
                if name == 'Code/ThirdParty/Gamebryo/NiMain/NiDDSReader.cpp':
                    gb_extra = ['-i', dds_include_dir(), *gb_extra]
                if name in ('Code/ThirdParty/Gamebryo/NiMain/NiDevImageConverterCanConvert.cpp',
                            'Code/ThirdParty/Gamebryo/NiMain/NiDevImageConverterFindClosestPlatform.cpp'):
                    gb_extra += ['-i','Code/ThirdParty/Gamebryo/NiMain']
                if name in ('Code/ThirdParty/Gamebryo/NiMesh/NiDataStreamElementLock.cpp',
                            'Code/ThirdParty/Gamebryo/NiMesh/NiDataStreamPrimitiveLock.cpp'):
                    gb_extra += ['-DNIMESH_LOCK_LAYOUT_ADJUST']
                compile_unit(name,out,*gb_extra,*sdk_defs,alignment=4)
            elif name.startswith('Code/ThirdParty/zlib/'):
                compile_unit(name,out,'-i','Code/ThirdParty/zlib','-Cpp_exceptions','on','-use_lmw_stmw','on','-inline','noauto',
                             '-str','pool,readonly','-enum','int','-sdata','0','-sdata2','0',
                             '-Dmalloc=fn_8000B650','-Dfree=fn_8000B8B4',
                             '-Dz_errmsg=lbl_80659BB8',
                             '-Dadler32=fn_80135580','-Dcrc32=fn_801359A0',
                             '-DdeflateInit_=fn_801361AC','-DdeflateInit2_=fn_801361C8',
                             '-DdeflateReset=fn_8013649C','-Ddeflate=fn_80136688',
                             '-DdeflateEnd=fn_8013726C',
                             '-Dinflate_fast=fn_80138970','-DinflateReset=fn_80138E9C',
                             '-DinflateReset2=fn_80138F28','-DinflateInit2_=fn_8013900C',
                             '-DinflateInit_=fn_8013913C','-Dinflate=fn_801392F4',
                             '-DinflateEnd=fn_8013AB24','-Dinflate_table=fn_8013ABAC',
                             '-D_tr_init=fn_8013B300','-D_tr_stored_block=fn_8013C79C',
                             '-D_tr_align=fn_8013C830','-D_tr_flush_block=fn_8013CAD8',
                             '-Dzcalloc=fn_8013D624','-Dzcfree=fn_8013D62C')
            elif name.startswith('math_'):
                compile_unit('src/math_group.cpp',out,'-DMATH_UNIT=0x'+Path(name).stem[5:])
            else:
                compile_unit('src/'+name,out,alignment=16 if name=='sdkArena.c' else 4)
            objects.append(out)
        elif unit['object']:
            objects.append(unit['object'])
    if _compile_jobs:
        with ThreadPoolExecutor(max_workers=8) as ex:
            list(ex.map(_run_compile,_compile_jobs))
        _compile_jobs.clear()
    _compile_jobs=None
    Path('build/main.rsp').write_text('\n'.join(objects)+'\n')
    lcf=(split/'ldscript.lcf').read_text().replace('(_db_stack_addr + 0x1f) & ~0x1f','_db_stack_addr')
    lcf=lcf.replace('FORCEACTIVE\n{\n','FORCEACTIVE\n{\n    fn_8000FFD0\n    fn_805B6990\n    fn_805B6B30\n')
    # Retail retains even the unreferenced callbacks in these ranges.
    import re
    trivial=Path('Code/AutoRecovered/LinkedTrivial_DOL.cpp').read_text()
    names=re.findall(r'^extern "C" .*?\b(\w+)\(',trivial,re.M)
    known=_defined_elf_symbols(recovered_objects)
    names+=sorted(name for name in known if name in dol_symbols())+startup_names
    header='FORCEACTIVE\n{\n'
    lcf=lcf.replace(header,header+''.join(f'    {name}\n' for name in names))
    gb_alias_path=Path('config/gamebryo_lcf_aliases.json')
    if gb_alias_path.exists():
        gb_aliases=json.loads(gb_alias_path.read_text())
        if gb_aliases:
            def _fmt_sym(k):
                return f'"{k}"' if ('<' in k or '>' in k) else k
            # Do not let an absolute alias shadow a real .sdata/.sbss/.text
            # definition.  The latter carries the relocation class required
            # by MWLinker, while the alias would be treated as large data.
            defined=_defined_elf_symbols(objects, small_data_only=True)
            alias_lines='\n'.join(f'    {_fmt_sym(k)} = {v};'
                                  for k,v in gb_aliases.items()
                                  if k not in defined)
            lcf=lcf.replace('    __ArenaHi = 0x81700000;','    __ArenaHi = 0x81700000;\n'+alias_lines)
    gb_force_path=Path('config/gamebryo_forceactive.json')
    if gb_force_path.exists():
        gb_force=json.loads(gb_force_path.read_text())
        if gb_force:
            def _fmt_fa(k):
                return f'"{k}"' if ('<' in k or '>' in k) else k
            force_lines='\n'.join(f'    {_fmt_fa(k)}' for k in gb_force)
            lcf=lcf.replace('FORCEACTIVE\n{\n','FORCEACTIVE\n{\n'+force_lines+'\n')
    Path('build/main.lcf').write_text(lcf)
    run(mw/'mwldeppc.exe','-nodefaults','-fp','hardware','-lcf','build/main.lcf','-o','build/main.elf','@build/main.rsp')
    _fix_abs_sym_sections(Path('build/main.elf'))
    out=Path('build/SEME4Q/sys/main.dol')
    out.parent.mkdir(parents=True,exist_ok=True)
    run(Path('local/dtk.exe'),'elf2dol','build/main.elf',out)
    print(sha(out))
    if '--mod' not in sys.argv and sha(out)!=manifest['sys/main.dol']['sha256']:
        raise SystemExit('DOL differs')
if __name__=='__main__':
    Path('build').mkdir(exist_ok=True)
    split=Path('build/integrated')
    split_stamp=Path('build/.splits_sha')
    cur_sha=split_key()
    need_split = ('--force-split' in sys.argv or not (split / 'config.json').exists()
                  or not split_stamp.exists() or split_stamp.read_text().strip() != cur_sha)
    if not need_split:
        try:
            validate_split(split)
        except ValueError as error:
            print(error)
            need_split = True
    if need_split:
        run(sys.executable,'tools/snap_splits.py')
        cur_sha = split_key()
        # DTK interprets a Windows drive colon as an archive separator.
        run(Path('local/dtk.exe'),'dol','split','--no-update','-j','4',split_config(),split)
        validate_split(split)
        split_stamp.write_text(cur_sha)
    link(split)
    from link_rel import module
    module(split)
    if '--mod' not in sys.argv:
        run(sys.executable,'retail.py','verify')
        run(sys.executable, '-m', 'tools.linked_layout')
