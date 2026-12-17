// rea decompile_all
// name: check_exception_spec
// address: 0x46efe0
// body: available
// range: 0x46efe0-0x46f03e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* check_exception_spec(lsda_header_info*, std::type_info const*, void*, int) */

undefined4 __fastcall
check_exception_spec(lsda_header_info *param_1,type_info *param_2,void *param_3,int param_4)

{
  char cVar1;
  lsda_header_info *extraout_ECX;
  uchar *extraout_ECX_00;
  void **in_stack_ffffffe4;
  lsda_header_info *local_18;
  uint local_14;
  
  local_18 = param_1;
  do {
    read_uleb128(param_3,&local_14);
    if (local_14 == 0) {
      return 0;
    }
    get_ttype_entry(extraout_ECX,local_14);
    cVar1 = get_adjusted_ptr((type_info *)&local_18,param_2,in_stack_ffffffe4);
    param_3 = extraout_ECX_00;
  } while (cVar1 == '\0');
  return 1;
}

