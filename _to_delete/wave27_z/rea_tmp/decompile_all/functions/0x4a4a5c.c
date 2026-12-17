// rea decompile_all
// name: std::__numpunct_cache<char>::~__numpunct_cache
// address: 0x4a4a5c
// body: available
// range: 0x4a4a5c-0x4a4a99 inclusive
// range: 0x4a4a9c-0x4a4ab6 inclusive
// range: 0x4a4abc-0x4a4ad5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x4a4a95 to 0x4707c0 operator.delete (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x4a4ab2 to 0x4707c0 operator.delete (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::__numpunct_cache<char>::~__numpunct_cache() */

void __thiscall std::__numpunct_cache<char>::~__numpunct_cache(__numpunct_cache<char> *this)

{
  void *pvVar1;
  facet *this_00;
  __numpunct_cache<char> *extraout_ECX;
  __numpunct_cache<char> *extraout_ECX_00;
  undefined4 *in_stack_00000004;
  
  *in_stack_00000004 = &PTR____numpunct_cache_004c6550;
  if (*(char *)(in_stack_00000004 + 0x19) != '\0') {
    if ((void *)in_stack_00000004[2] == (void *)0x0) {
      pvVar1 = (void *)in_stack_00000004[5];
    }
    else {
      operator_delete__((void *)in_stack_00000004[2]);
      pvVar1 = (void *)in_stack_00000004[5];
      this = extraout_ECX;
    }
    if (pvVar1 != (void *)0x0) {
      operator_delete__(pvVar1);
      this = extraout_ECX_00;
    }
    if ((void *)in_stack_00000004[7] != (void *)0x0) {
      operator_delete__((void *)in_stack_00000004[7]);
      locale::facet::~facet(this_00);
      operator_delete(in_stack_00000004);
      return;
    }
  }
  locale::facet::~facet((facet *)this);
  operator_delete(in_stack_00000004);
  return;
}

