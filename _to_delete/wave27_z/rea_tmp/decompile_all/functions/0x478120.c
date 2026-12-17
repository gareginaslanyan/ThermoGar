// rea decompile_all
// name: std::__basic_file<char>::seekoff
// address: 0x478120
// body: available
// range: 0x478120-0x4781a0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::__basic_file<char>::seekoff(long long, std::_Ios_Seekdir) */

longlong __thiscall
std::__basic_file<char>::seekoff
          (__basic_file<char> *this,undefined4 param_1,uint param_3,uint param_4,undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  
  if ((((int)param_4 < 1) &&
      (((0x7fffffff < param_4 || (param_3 < 0x80000000)) && (-2 < (int)param_4)))) &&
     ((-1 < (int)param_4 || (0x7fffffff < param_3)))) {
    uVar1 = fd(this);
    iVar2 = lseek(uVar1,param_3,param_5);
    return (longlong)iVar2;
  }
  return -1;
}

