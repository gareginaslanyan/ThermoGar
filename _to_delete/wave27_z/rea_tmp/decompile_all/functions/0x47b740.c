// rea decompile_all
// name: __Unwind_ForcedUnwind_Phase2
// address: 0x47b740
// body: available
// range: 0x47b740-0x47b75c inclusive
// range: 0x47b760-0x47b82c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 __Unwind_ForcedUnwind_Phase2(void)

{
  code *pcVar1;
  undefined4 *in_EAX;
  int iVar2;
  int *in_EDX;
  int iVar3;
  code *local_1c;
  
  pcVar1 = (code *)in_EAX[3];
  iVar2 = *in_EDX;
  while( true ) {
    local_1c = (code *)0x0;
    iVar3 = 5;
    if (iVar2 != 0) {
      local_1c = *(code **)(iVar2 + 0x18);
      iVar3 = 0;
    }
    if (iVar3 != 0 && iVar3 != 5) {
      return 2;
    }
    iVar2 = (*pcVar1)(1,((iVar3 == 5) - 1 & 0xfffffff0) + 0x1a,*in_EAX,in_EAX[1]);
    if (iVar2 != 0) {
      return 2;
    }
    if (iVar3 == 5) break;
    if (local_1c != (code *)0x0) {
      iVar2 = (*local_1c)(1,10,*in_EAX,in_EAX[1]);
      if (iVar2 == 7) {
        return 7;
      }
      if (iVar2 != 8) {
        return 2;
      }
    }
    iVar2 = *(int *)*in_EDX;
    *in_EDX = iVar2;
  }
  return 5;
}

