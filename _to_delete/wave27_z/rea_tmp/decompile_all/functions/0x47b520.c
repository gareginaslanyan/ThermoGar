// rea decompile_all
// name: __Unwind_RaiseException_Phase2
// address: 0x47b520
// body: available
// range: 0x47b520-0x47b5a0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x47b59c to 0x47c740 abort (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 __Unwind_RaiseException_Phase2(void)

{
  int iVar1;
  undefined4 *in_EAX;
  int iVar2;
  code *pcVar3;
  int *in_EDX;
  int iVar4;
  
  iVar2 = *in_EDX;
  do {
    pcVar3 = (code *)0x0;
    iVar4 = 5;
    if (iVar2 != 0) {
      pcVar3 = *(code **)(iVar2 + 0x18);
      iVar4 = 0;
    }
    iVar1 = in_EAX[4];
    if (iVar4 != 0) {
      return 2;
    }
    if (pcVar3 != (code *)0x0) {
      iVar4 = (*pcVar3)(1,(uint)(iVar2 == iVar1) << 2 | 2,*in_EAX,in_EAX[1]);
      if (iVar4 == 7) {
        return 7;
      }
      if (iVar4 != 8) {
        return 2;
      }
    }
    if ((iVar2 == iVar1) != 0) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    iVar2 = *(int *)*in_EDX;
    *in_EDX = iVar2;
  } while( true );
}

