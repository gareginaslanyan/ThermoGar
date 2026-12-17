// rea decompile_all
// name: base_of_encoded_value
// address: 0x46ec10
// body: available
// range: 0x46ec10-0x46ec5a inclusive
// range: 0x46ec60-0x46ec85 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x46ec40 to 0x47c740 abort (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* base_of_encoded_value(unsigned char, _Unwind_Context*) */

undefined4 __fastcall base_of_encoded_value(uchar param_1,_Unwind_Context *param_2)

{
  byte in_AL;
  byte bVar1;
  undefined4 uVar2;
  bool bVar3;
  
  if (in_AL != 0xff) {
    bVar1 = in_AL & 0x70;
    if (bVar1 == 0x20) {
      uVar2 = __Unwind_GetTextRelBase(param_2);
      return uVar2;
    }
    if (bVar1 < 0x21) {
      if (bVar1 == 0) {
        return 0;
      }
      bVar3 = bVar1 == 0x10;
    }
    else {
      if (bVar1 == 0x40) {
        uVar2 = __Unwind_GetRegionStart(param_2);
        return uVar2;
      }
      if (bVar1 < 0x41) {
        if (bVar1 == 0x30) {
          uVar2 = __Unwind_GetDataRelBase(param_2);
          return uVar2;
        }
        goto LAB_0046ec40;
      }
      bVar3 = bVar1 == 0x50;
    }
    if (!bVar3) {
LAB_0046ec40:
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  return 0;
}

