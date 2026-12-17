// rea decompile_all
// name: std::__basic_file<char>::xsputn_2
// address: 0x4780a0
// body: available
// range: 0x4780a0-0x4780cd inclusive
// range: 0x4780d0-0x478116 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::__basic_file<char>::xsputn_2(char const*, int, char const*, int) */

char * __thiscall
std::__basic_file<char>::xsputn_2
          (__basic_file<char> *this,char *param_1,int param_2,char *param_3,int param_4)

{
  int iVar1;
  int extraout_ECX;
  __basic_file<char> *extraout_ECX_00;
  int extraout_ECX_01;
  char *pcVar2;
  int in_stack_00000014;
  
  pcVar2 = (char *)0x0;
  if (param_3 != (char *)0x0) {
    fd(this);
    pcVar2 = (char *)__gnu_internal::xwrite(extraout_ECX,(char *)param_2,(int)param_3);
    if (pcVar2 != param_3) {
      return pcVar2;
    }
    this = extraout_ECX_00;
  }
  fd(this);
  iVar1 = __gnu_internal::xwrite(extraout_ECX_01,(char *)param_4,in_stack_00000014);
  return pcVar2 + iVar1;
}

