// rea decompile_all
// name: __gnu_cxx::__mt_alloc<char>::allocate
// address: 0x47d5d0
// body: available
// range: 0x47d5d0-0x47d61d inclusive
// range: 0x47d620-0x47d7fa inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x47d619 to 0x470590 operator.new (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __gnu_cxx::__mt_alloc<char>::allocate(unsigned int, void const*) */

void * __cdecl __gnu_cxx::__mt_alloc<char>::allocate(uint param_1,void *param_2)

{
  int *piVar1;
  int *piVar2;
  ushort uVar3;
  void *pvVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  undefined4 *puVar8;
  int iVar9;
  uint uVar10;
  bool bVar11;
  
  if (_S_init == '\0') {
    if (__CRT_MT == 0) {
      _S_initialize();
    }
    else {
      ___gthr_win32_once(&_S_once,_S_initialize);
      if (_S_init == '\0') {
        _S_initialize();
      }
    }
  }
  if ((DAT_004bd484 < param_2) || (DAT_004bd498 != '\0')) {
    pvVar4 = operator_new((uint)param_2);
    return pvVar4;
  }
  uVar3 = *(ushort *)(_S_binmap + (int)param_2 * 2);
  iVar5 = _S_get_thread_id();
  piVar1 = (int *)((uint)uVar3 * 0x10 + _S_bin);
  if (*(int *)(*piVar1 + iVar5 * 4) == 0) {
    uVar10 = (DAT_004bd488 << ((byte)uVar3 & 0x1f)) + _S_options;
    uVar6 = DAT_004bd48c / uVar10;
    if (__CRT_MT == 0) {
      pvVar4 = operator_new(DAT_004bd48c);
      *(void **)*piVar1 = pvVar4;
      piVar7 = *(int **)*piVar1;
      for (iVar9 = uVar6 - 2; iVar9 != -1; iVar9 = iVar9 + -1) {
        *piVar7 = (int)piVar7 + uVar10;
        piVar7 = (int *)*piVar7;
      }
    }
    else {
      ___gthr_win32_mutex_lock(piVar1[3]);
      if (*(int *)*piVar1 != 0) {
        *(undefined4 *)(*piVar1 + iVar5 * 4) = *(undefined4 *)*piVar1;
        if (uVar6 < *(uint *)piVar1[1]) {
          *(uint *)(piVar1[1] + iVar5 * 4) = uVar6;
          *(int *)piVar1[1] = *(int *)piVar1[1] - uVar6;
          puVar8 = *(undefined4 **)*piVar1;
          for (iVar9 = uVar6 - 2; iVar9 != -1; iVar9 = iVar9 + -1) {
            puVar8 = (undefined4 *)*puVar8;
          }
          *(undefined4 *)*piVar1 = *puVar8;
          *puVar8 = 0;
        }
        else {
          *(undefined4 *)(piVar1[1] + iVar5 * 4) = *(undefined4 *)piVar1[1];
          *(undefined4 *)piVar1[1] = 0;
          *(undefined4 *)*piVar1 = 0;
        }
        if (__CRT_MT != 0) {
          ___gthr_win32_mutex_unlock(piVar1[3]);
        }
        goto LAB_0047d70b;
      }
      if (__CRT_MT != 0) {
        ___gthr_win32_mutex_unlock(piVar1[3]);
      }
      pvVar4 = operator_new(DAT_004bd48c);
      *(void **)(*piVar1 + iVar5 * 4) = pvVar4;
      *(uint *)(piVar1[1] + iVar5 * 4) = uVar6;
      piVar7 = *(int **)(*piVar1 + iVar5 * 4);
      for (iVar9 = uVar6 - 2; iVar9 != -1; iVar9 = iVar9 + -1) {
        *piVar7 = (int)piVar7 + uVar10;
        piVar7 = (int *)*piVar7;
      }
    }
    *piVar7 = 0;
  }
LAB_0047d70b:
  bVar11 = __CRT_MT != 0;
  piVar7 = *(int **)(*piVar1 + iVar5 * 4);
  *(undefined4 *)(*piVar1 + iVar5 * 4) = **(undefined4 **)(*piVar1 + iVar5 * 4);
  if (bVar11) {
    *piVar7 = iVar5;
    piVar2 = (int *)(piVar1[1] + iVar5 * 4);
    *piVar2 = *piVar2 + -1;
    piVar1 = (int *)(piVar1[2] + iVar5 * 4);
    *piVar1 = *piVar1 + 1;
  }
  return (void *)((int)piVar7 + _S_options);
}

