// rea decompile_all
// name: __Unwind_SjLj_RaiseException
// address: 0x47b5b0
// body: available
// range: 0x47b5b0-0x47b5ec inclusive
// range: 0x47b5f0-0x47b734 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int __Unwind_SjLj_RaiseException(undefined4 *param_1)

{
  DWORD dwTlsIndex;
  DWORD dwErrCode;
  undefined4 *puVar1;
  BOOL BVar2;
  code *pcVar3;
  int iVar4;
  undefined4 *local_18;
  undefined4 *local_14;
  
  if (___w32_sharedptr == 0) {
    ___w32_sharedptr_initialize();
    iVar4 = *(int *)(___w32_sharedptr + 0x2c);
  }
  else {
    iVar4 = *(int *)(___w32_sharedptr + 0x2c);
  }
  if (iVar4 < 0) {
    fc_key_init_once();
  }
  if (*(int *)(___w32_sharedptr + 0x2c) == 0) {
    puVar1 = *(undefined4 **)(___w32_sharedptr + 0x28);
  }
  else {
    dwTlsIndex = *(DWORD *)(___w32_sharedptr + 0x30);
    dwErrCode = _GetLastError_0();
    puVar1 = _TlsGetValue_4(dwTlsIndex);
    _SetLastError_4(dwErrCode);
  }
  local_18 = puVar1;
  local_14 = puVar1;
  do {
    pcVar3 = (code *)0x0;
    iVar4 = 5;
    if (local_18 != (undefined4 *)0x0) {
      pcVar3 = (code *)local_18[6];
      iVar4 = 0;
    }
    if (iVar4 == 5) {
      return 5;
    }
    if (iVar4 != 0) {
      return 3;
    }
    if (pcVar3 != (code *)0x0) {
      iVar4 = (*pcVar3)(1,1,*param_1,param_1[1],param_1,&local_18);
      if (iVar4 == 6) {
        param_1[3] = 0;
        param_1[4] = local_18;
        local_18 = local_14;
        iVar4 = __Unwind_RaiseException_Phase2();
        puVar1 = local_18;
        if (iVar4 != 7) {
          return iVar4;
        }
        if (___w32_sharedptr == 0) {
          ___w32_sharedptr_initialize();
        }
        if (*(int *)(___w32_sharedptr + 0x2c) < 0) {
          fc_key_init_once();
        }
        if (*(int *)(___w32_sharedptr + 0x2c) == 0) {
          *(undefined4 **)(___w32_sharedptr + 0x28) = puVar1;
        }
        else {
          BVar2 = _TlsSetValue_8(*(DWORD *)(___w32_sharedptr + 0x30),puVar1);
          if (BVar2 == 0) {
            _GetLastError_0();
          }
        }
                    /* WARNING: Could not recover jumptable at 0x0047b6fe. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        iVar4 = (*(code *)local_18[9])();
        return iVar4;
      }
      if (iVar4 != 8) {
        return 3;
      }
    }
    local_18 = (undefined4 *)*local_18;
  } while( true );
}

