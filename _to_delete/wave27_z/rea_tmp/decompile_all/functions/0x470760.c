// rea decompile_all
// name: ___cxa_rethrow
// address: 0x470760
// body: available
// range: 0x470760-0x4707aa inclusive
// range: 0x4707b0-0x4707b7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x4707a6 to 0x4726c0 std::terminate (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void ___cxa_rethrow(void)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)___cxa_get_globals();
  iVar1 = *piVar2;
  if (iVar1 != 0) {
    if (*(int *)(iVar1 + 0x34) == 0x474e5543 && *(int *)(iVar1 + 0x30) == 0x432b2b00) {
      *(int *)(iVar1 + 0x14) = -*(int *)(iVar1 + 0x14);
    }
    else {
      *piVar2 = 0;
    }
    __Unwind_SjLj_Resume_or_Rethrow(iVar1 + 0x30);
    ___cxa_begin_catch(iVar1 + 0x30);
  }
                    /* WARNING: Subroutine does not return */
  std::terminate();
}

