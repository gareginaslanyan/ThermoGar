// rea decompile_all
// name: __Unwind_SjLj_Unregister
// address: 0x47b3c0
// body: available
// range: 0x47b3c0-0x47b3ea inclusive
// range: 0x47b3f0-0x47b402 inclusive
// range: 0x47b410-0x47b422 inclusive
// range: 0x47b430-0x47b44e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x47b44a to 0x47c900 _GetLastError@0 (external=false, thunk=true, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void __Unwind_SjLj_Unregister(undefined4 *param_1)

{
  LPVOID lpTlsValue;
  int iVar1;
  BOOL BVar2;
  
  lpTlsValue = (LPVOID)*param_1;
  if (___w32_sharedptr == 0) {
    ___w32_sharedptr_initialize();
    iVar1 = *(int *)(___w32_sharedptr + 0x2c);
  }
  else {
    iVar1 = *(int *)(___w32_sharedptr + 0x2c);
  }
  if (iVar1 < 0) {
    fc_key_init_once();
    iVar1 = *(int *)(___w32_sharedptr + 0x2c);
  }
  else {
    iVar1 = *(int *)(___w32_sharedptr + 0x2c);
  }
  if (iVar1 == 0) {
    *(LPVOID *)(___w32_sharedptr + 0x28) = lpTlsValue;
  }
  else {
    BVar2 = _TlsSetValue_8(*(DWORD *)(___w32_sharedptr + 0x30),lpTlsValue);
    if (BVar2 == 0) {
      _GetLastError_0();
      return;
    }
  }
  return;
}

