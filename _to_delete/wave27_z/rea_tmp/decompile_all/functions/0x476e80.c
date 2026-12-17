// rea decompile_all
// name: std::__throw_invalid_argument
// address: 0x476e80
// body: available
// range: 0x476e80-0x476f47 inclusive
// range: 0x476fa6-0x476fe2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x476f43 to 0x4706f0 ___cxa_throw (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::__throw_invalid_argument(char const*) */

void std::__throw_invalid_argument(char *param_1)

{
  string *psVar1;
  int iVar2;
  string *this;
  invalid_argument *this_00;
  int local_2c [7];
  
  __Unwind_SjLj_Register();
  string::string(this,(char *)local_2c,(allocator *)param_1);
  psVar1 = (string *)___cxa_allocate_exception();
  invalid_argument::invalid_argument(this_00,psVar1);
  if ((allocator *)(local_2c[0] + -0xc) != (allocator *)&string::_Rep::_S_empty_rep_storage) {
    iVar2 = __gnu_cxx::__exchange_and_add((int *)(local_2c[0] + -4),-1);
    if (iVar2 < 1) {
      string::_Rep::_M_destroy((allocator *)(local_2c[0] + -0xc));
    }
  }
                    /* WARNING: Subroutine does not return */
  ___cxa_throw();
}

