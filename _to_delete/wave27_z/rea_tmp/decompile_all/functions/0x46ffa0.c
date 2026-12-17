// rea decompile_all
// name: std::ios_base::Init::Init
// address: 0x46ffa0
// body: available
// range: 0x46ffa0-0x470372 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* std::ios_base::Init::Init() */

void __thiscall std::ios_base::Init::Init(Init *this)

{
  code *pcVar1;
  int iVar2;
  ios_base *this_00;
  ios_base *this_01;
  ios_base *this_02;
  ios_base *this_03;
  code *pcVar3;
  
  __Unwind_SjLj_Register();
  iVar2 = __gnu_cxx::__exchange_and_add((int *)&_S_refcount,1);
  if (iVar2 == 0) {
    _S_synced_with_stdio = 1;
    _DAT_01c3a27c = 0;
    _DAT_01c3a280 = 0;
    _DAT_01c3a284 = 0;
    pcVar3 = _iob_exref + 0x20;
    _buf_cout_sync = &PTR__streambuf_004c6440;
    _DAT_01c3a274 = 0;
    _DAT_01c3a278 = 0;
    _DAT_01c3a288 = 0;
    locale::locale((locale *)0x0);
    pcVar1 = _iob_exref;
    _buf_cin_sync = &PTR__streambuf_004c6440;
    _buf_cout_sync = &PTR__stdio_sync_filebuf_004c6010;
    _DAT_01c3a234 = 0;
    _DAT_01c3a294 = 0xffffffff;
    _DAT_01c3a244 = 0;
    _DAT_01c3a238 = 0;
    _DAT_01c3a23c = 0;
    _DAT_01c3a240 = 0;
    _DAT_01c3a248 = 0;
    _DAT_01c3a290 = pcVar3;
    locale::locale((locale *)0x0);
    _DAT_01c3a1f8 = 0;
    _buf_cin_sync = &PTR__stdio_sync_filebuf_004c6010;
    _DAT_01c3a1fc = 0;
    pcVar3 = _iob_exref + 0x40;
    _DAT_01c3a250 = pcVar1;
    _DAT_01c3a254 = 0xffffffff;
    _buf_cerr_sync = &PTR__streambuf_004c6440;
    _DAT_01c3a1f4 = 0;
    _DAT_01c3a200 = 0;
    _DAT_01c3a204 = 0;
    _DAT_01c3a208 = 0;
    locale::locale((locale *)0x0);
    _buf_cerr_sync = &PTR__stdio_sync_filebuf_004c6010;
    _DAT_01c3a214 = 0xffffffff;
    _DAT_01c3a210 = pcVar3;
    ios_base(this_00);
    DAT_01c3a468 = 0;
    _DAT_01c3a464 = 0;
    _DAT_01c3a46c = 0;
    _DAT_01c3a470 = 0;
    DAT_01c3a469 = 0;
    _DAT_01c3a474 = 0;
    _DAT_01c3a478 = 0;
    _cout = &PTR__ostream_004c60fc;
    _DAT_01c3a3f4 = &PTR__ostream_004c6110;
    ios::init((ios *)&__gnu_internal::buf_cout_sync,(streambuf *)&DAT_01c3a3f4);
    ios_base(this_01);
    DAT_01c3a50c = 0;
    _DAT_01c3a508 = (undefined1 *)0x0;
    _DAT_01c3a510 = 0;
    _DAT_01c3a514 = 0;
    _DAT_01c3a518 = 0;
    DAT_01c3a50d = 0;
    _DAT_01c3a51c = 0;
    _cin = &PTR__istream_004c60bc;
    _DAT_01c3a498 = &PTR__istream_004c60d0;
    _DAT_01c3a494 = 0;
    ios::init((ios *)&__gnu_internal::buf_cin_sync,(streambuf *)&DAT_01c3a498);
    ios_base(this_02);
    DAT_01c3a3c8 = 0;
    _DAT_01c3a3c4 = 0;
    _DAT_01c3a3cc = 0;
    _DAT_01c3a3d0 = 0;
    DAT_01c3a3c9 = 0;
    _DAT_01c3a3d4 = 0;
    _DAT_01c3a3d8 = 0;
    _cerr = &PTR__ostream_004c60fc;
    _DAT_01c3a354 = &PTR__ostream_004c6110;
    ios::init((ios *)&__gnu_internal::buf_cerr_sync,(streambuf *)&DAT_01c3a354);
    ios_base(this_03);
    DAT_01c3a328 = 0;
    _DAT_01c3a324 = 0;
    _DAT_01c3a32c = 0;
    _DAT_01c3a330 = 0;
    DAT_01c3a329 = 0;
    _DAT_01c3a334 = 0;
    _DAT_01c3a338 = 0;
    _clog = &PTR__ostream_004c60fc;
    _DAT_01c3a2b4 = &PTR__ostream_004c6110;
    ios::init((ios *)&__gnu_internal::buf_cerr_sync,(streambuf *)&DAT_01c3a2b4);
    _DAT_01c3a508 = &cout;
    _DAT_01c3a360 = 0x2000;
    __gnu_cxx::__atomic_add((int *)&_S_refcount,1);
  }
  __Unwind_SjLj_Unregister();
  return;
}

