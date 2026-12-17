// rea decompile_all
// name: std::locale::_Impl::_Impl
// address: 0x4755a0
// body: available
// range: 0x4755a0-0x475760 inclusive
// range: 0x4757a0-0x4757bf inclusive
// range: 0x4757e5-0x475804 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::locale::_Impl::_Impl(std::locale::_Impl const&, unsigned int) */

void __thiscall std::locale::_Impl::_Impl(_Impl *this,_Impl *param_1,uint param_2)

{
  void *pvVar1;
  int iVar2;
  uint uVar3;
  undefined4 in_stack_0000000c;
  uint local_5c;
  uint local_58;
  uint local_50;
  
  __Unwind_SjLj_Register();
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)param_1 = in_stack_0000000c;
  iVar2 = *(int *)(param_2 + 8);
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(int *)(param_1 + 8) = iVar2;
  pvVar1 = operator_new__(iVar2 << 2);
  local_50 = 0;
  *(void **)(param_1 + 4) = pvVar1;
  if (*(int *)(param_1 + 8) != 0) {
    do {
      iVar2 = *(int *)(*(int *)(param_2 + 4) + local_50 * 4);
      *(int *)(*(int *)(param_1 + 4) + local_50 * 4) = iVar2;
      if (iVar2 != 0) {
        __gnu_cxx::__atomic_add((int *)(iVar2 + 4),1);
      }
      local_50 = local_50 + 1;
    } while (local_50 < *(uint *)(param_1 + 8));
  }
  pvVar1 = operator_new__(*(int *)(param_1 + 8) << 2);
  local_58 = 0;
  *(void **)(param_1 + 0xc) = pvVar1;
  if (*(int *)(param_1 + 8) != 0) {
    do {
      iVar2 = *(int *)(*(int *)(param_2 + 0xc) + local_58 * 4);
      *(int *)(*(int *)(param_1 + 0xc) + local_58 * 4) = iVar2;
      if (iVar2 != 0) {
        __gnu_cxx::__atomic_add((int *)(iVar2 + 4),1);
      }
      local_58 = local_58 + 1;
    } while (local_58 < *(uint *)(param_1 + 8));
  }
  pvVar1 = operator_new__(0x18);
  *(void **)(param_1 + 0x10) = pvVar1;
  uVar3 = 0;
  do {
    *(undefined4 *)((int)pvVar1 + uVar3 * 4) = 0;
    uVar3 = uVar3 + 1;
  } while (uVar3 < 6);
  local_5c = 0;
  do {
    iVar2 = strlen();
    pvVar1 = operator_new__(iVar2 + 1);
    strcpy();
    *(void **)(*(int *)(param_1 + 0x10) + local_5c * 4) = pvVar1;
    local_5c = local_5c + 1;
  } while (local_5c < 6);
  __Unwind_SjLj_Unregister();
  return;
}

