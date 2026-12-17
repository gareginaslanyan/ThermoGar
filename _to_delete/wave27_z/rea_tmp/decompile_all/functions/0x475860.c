// rea decompile_all
// name: std::locale::_Impl::_M_install_facet
// address: 0x475860
// body: available
// range: 0x475860-0x475a09 inclusive
// range: 0x475a10-0x475a7b inclusive
// range: 0x475afa-0x475b2a inclusive
// range: 0x475b65-0x475b7d inclusive
// range: 0x475bc7-0x475bdf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::locale::_Impl::_M_install_facet(std::locale::id const*, std::locale::facet const*) */

void __thiscall std::locale::_Impl::_M_install_facet(_Impl *this,id *param_1,facet *param_2)

{
  int *piVar1;
  int *piVar2;
  void *pvVar3;
  void *pvVar4;
  uint uVar5;
  int iVar6;
  void *pvVar7;
  void *pvVar8;
  id *this_00;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int in_stack_0000000c;
  uint local_6c;
  
  __Unwind_SjLj_Register();
  if (in_stack_0000000c != 0) {
    uVar5 = locale::id::_M_id(this_00);
    if (*(int *)(param_1 + 8) - 1U < uVar5) {
      pvVar3 = *(void **)(param_1 + 4);
      uVar11 = uVar5 + 4;
      pvVar7 = operator_new__(uVar11 * 4);
      uVar9 = 0;
      uVar10 = *(uint *)(param_1 + 8);
      if (uVar10 != 0) {
        iVar6 = *(int *)(param_1 + 4);
        do {
          *(undefined4 *)((int)pvVar7 + uVar9 * 4) = *(undefined4 *)(iVar6 + uVar9 * 4);
          uVar9 = uVar9 + 1;
        } while (uVar9 < uVar10);
      }
      for (uVar10 = *(uint *)(param_1 + 8); uVar10 < uVar11; uVar10 = uVar10 + 1) {
        *(undefined4 *)((int)pvVar7 + uVar10 * 4) = 0;
      }
      pvVar4 = *(void **)(param_1 + 0xc);
      pvVar8 = operator_new__(uVar11 * 4);
      for (uVar10 = 0; uVar9 = *(uint *)(param_1 + 8), uVar10 < uVar9; uVar10 = uVar10 + 1) {
        *(undefined4 *)((int)pvVar8 + uVar10 * 4) =
             *(undefined4 *)(*(int *)(param_1 + 0xc) + uVar10 * 4);
      }
      for (; uVar9 < uVar11; uVar9 = uVar9 + 1) {
        *(undefined4 *)((int)pvVar8 + uVar9 * 4) = 0;
      }
      *(void **)(param_1 + 0xc) = pvVar8;
      *(uint *)(param_1 + 8) = uVar11;
      *(void **)(param_1 + 4) = pvVar7;
      if (pvVar3 != (void *)0x0) {
        operator_delete__(pvVar3);
      }
      if (pvVar4 != (void *)0x0) {
        operator_delete__(pvVar4);
      }
    }
    __gnu_cxx::__atomic_add((int *)(in_stack_0000000c + 4),1);
    piVar1 = (int *)(*(int *)(param_1 + 4) + uVar5 * 4);
    piVar2 = (int *)*piVar1;
    if (piVar2 == (int *)0x0) {
      *(int *)(*(int *)(param_1 + 4) + uVar5 * 4) = in_stack_0000000c;
    }
    else {
      iVar6 = __gnu_cxx::__exchange_and_add(piVar2 + 1,-1);
      if (iVar6 == 1) {
        (**(code **)(*piVar2 + 4))();
      }
      *piVar1 = in_stack_0000000c;
    }
    local_6c = 0;
    if (*(int *)(param_1 + 8) != 0) {
      do {
        piVar1 = *(int **)(*(int *)(param_1 + 0xc) + local_6c * 4);
        if (piVar1 != (int *)0x0) {
          iVar6 = __gnu_cxx::__exchange_and_add(piVar1 + 1,-1);
          if (iVar6 == 1) {
            (**(code **)(*piVar1 + 4))();
          }
          *(undefined4 *)(*(int *)(param_1 + 0xc) + local_6c * 4) = 0;
        }
        local_6c = local_6c + 1;
      } while (local_6c < *(uint *)(param_1 + 8));
    }
  }
  __Unwind_SjLj_Unregister();
  return;
}

