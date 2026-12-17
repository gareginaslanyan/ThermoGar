// rea decompile_all
// name: __gnu_cxx::__mt_alloc<wchar_t>::deallocate
// address: 0x47d880
// body: available
// range: 0x47d880-0x47d8bc inclusive
// range: 0x47d8c0-0x47d95a inclusive
// range: 0x47d960-0x47d9db inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x47d8b8 to 0x4707c0 operator.delete (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __gnu_cxx::__mt_alloc<wchar_t>::deallocate(wchar_t*, unsigned int) */

void __thiscall
__gnu_cxx::__mt_alloc<wchar_t>::deallocate(__mt_alloc<wchar_t> *this,wchar_t *param_1,uint param_2)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  undefined4 *puVar10;
  int in_stack_0000000c;
  
  if ((DAT_004bd4c8 < (uint)(in_stack_0000000c * 2)) || (DAT_004bd4dc != '\0')) {
    operator_delete((void *)param_2);
    return;
  }
  uVar9 = (uint)*(ushort *)(_S_binmap + in_stack_0000000c * 4);
  piVar1 = (int *)(uVar9 * 0x10 + _S_bin);
  piVar6 = (int *)(param_2 - _S_options);
  if (__CRT_MT == 0) {
    *piVar6 = *(int *)*piVar1;
    *(int **)*piVar1 = piVar6;
  }
  else {
    iVar4 = _S_get_thread_id();
    uVar7 = *(int *)(piVar1[1] + iVar4 * 4) * DAT_004bd4d8 - *(int *)(piVar1[2] + iVar4 * 4);
    if (((int)((_S_bin_size - uVar9) * DAT_004bd4d8 * 100) < (int)uVar7) &&
       (*(int *)(piVar1[1] + iVar4 * 4) < (int)uVar7)) {
      puVar3 = *(undefined4 **)(*piVar1 + iVar4 * 4);
      uVar7 = uVar7 / DAT_004bd4d8;
      iVar5 = uVar7 - 1;
      iVar8 = uVar7 - 2;
      puVar10 = puVar3;
      while (0 < iVar5) {
        puVar10 = (undefined4 *)*puVar10;
        iVar5 = iVar8;
        iVar8 = iVar8 + -1;
      }
      *(undefined4 *)(*piVar1 + iVar4 * 4) = *puVar10;
      piVar2 = (int *)(piVar1[1] + iVar4 * 4);
      *piVar2 = *piVar2 - uVar7;
      if (__CRT_MT != 0) {
        ___gthr_win32_mutex_lock(piVar1[3]);
      }
      *puVar10 = *(undefined4 *)*piVar1;
      *(undefined4 **)*piVar1 = puVar3;
      *(int *)piVar1[1] = *(int *)piVar1[1] + uVar7;
      if (__CRT_MT != 0) {
        ___gthr_win32_mutex_unlock(piVar1[3]);
      }
    }
    piVar2 = (int *)(piVar1[2] + *piVar6 * 4);
    *piVar2 = *piVar2 + -1;
    *piVar6 = *(int *)(*piVar1 + iVar4 * 4);
    *(int **)(*piVar1 + iVar4 * 4) = piVar6;
    piVar1 = (int *)(piVar1[1] + iVar4 * 4);
    *piVar1 = *piVar1 + 1;
  }
  return;
}

