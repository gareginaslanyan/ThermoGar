// rea decompile_all
// name: __gnu_cxx::stdio_sync_filebuf<char,std::char_traits<char>>::seekoff
// address: 0x47f820
// body: available
// range: 0x47f820-0x47f878 inclusive
// range: 0x47f880-0x47f8b5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __gnu_cxx::stdio_sync_filebuf<char, std::char_traits<char> >::seekoff(long long,
   std::_Ios_Seekdir, std::_Ios_Openmode) */

int * __gnu_cxx::stdio_sync_filebuf<char,std::char_traits<char>>::seekoff
                (int *param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  char cVar1;
  int iVar2;
  
  cVar1 = '\0';
  *param_1 = -1;
  param_1[1] = -1;
  param_1[2] = 0;
  if (param_5 != 0) {
    cVar1 = (param_5 != 1) + '\x01';
  }
  iVar2 = fseek(*(undefined4 *)(param_2 + 0x20),param_3,cVar1);
  if (iVar2 == 0) {
    iVar2 = ftell(*(undefined4 *)(param_2 + 0x20));
    *param_1 = iVar2;
    param_1[2] = 0;
    param_1[1] = iVar2 >> 0x1f;
    return param_1;
  }
  return param_1;
}

