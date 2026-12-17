// rea decompile_all
// name: __GLOBAL__I__home_zazen_crossbuilddir_source_gcc_3.4.5_20051220_1_libstdc___v3_src_allocator_inst.cc_3F6EE7DC_21928936
// address: 0x470450
// body: available
// range: 0x470450-0x47054c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void __GLOBAL__I__home_zazen_crossbuilddir_source_gcc_3_4_5_20051220_1_libstdc___v3_src_allocator_inst_cc_3F6EE7DC_21928936
               (void)

{
  int iVar1;
  bool bVar2;
  
  bVar2 = 0xfffffffe < __gnu_cxx::__mt_alloc<char>::_S_options;
  __gnu_cxx::__mt_alloc<char>::_S_options = __gnu_cxx::__mt_alloc<char>::_S_options + 1;
  DAT_004bd414 = DAT_004bd414 + (uint)bVar2;
  if (__gnu_cxx::__mt_alloc<char>::_S_options == 1 && DAT_004bd414 == 0) {
    __gnu_cxx::__mt_alloc<char>::_S_options = 8;
    DAT_004bd484 = 0x80;
    DAT_004bd488 = 8;
    DAT_004bd48c = 0xff0;
    DAT_004bd490 = 0x1000;
    DAT_004bd494 = 10;
    iVar1 = getenv("GLIBCXX_FORCE_NEW");
    DAT_004bd498 = iVar1 != 0;
  }
  bVar2 = 0xfffffffe < __gnu_cxx::__mt_alloc<wchar_t>::_S_options;
  __gnu_cxx::__mt_alloc<wchar_t>::_S_options = __gnu_cxx::__mt_alloc<wchar_t>::_S_options + 1;
  DAT_004bd41c = DAT_004bd41c + (uint)bVar2;
  if (__gnu_cxx::__mt_alloc<wchar_t>::_S_options == 1 && DAT_004bd41c == 0) {
    __gnu_cxx::__mt_alloc<wchar_t>::_S_options = 8;
    DAT_004bd4c8 = 0x80;
    DAT_004bd4cc = 8;
    DAT_004bd4d0 = 0xff0;
    DAT_004bd4d4 = 0x1000;
    DAT_004bd4d8 = 10;
    iVar1 = getenv("GLIBCXX_FORCE_NEW");
    DAT_004bd4dc = iVar1 != 0;
    return;
  }
  return;
}

