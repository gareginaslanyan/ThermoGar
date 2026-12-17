// rea decompile_all
// name: std::ios_base::_M_grow_words
// address: 0x472d30
// body: available
// range: 0x472d30-0x472ec9 inclusive
// range: 0x472f43-0x472f4f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ios_base::_M_grow_words(int, bool) */

undefined4 * __thiscall std::ios_base::_M_grow_words(ios_base *this,int param_1,bool param_2)

{
  undefined4 uVar1;
  void *pvVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined3 in_stack_00000009;
  char in_stack_0000000c;
  undefined4 *local_58;
  int local_54;
  
  __Unwind_SjLj_Register();
  local_54 = 8;
  local_58 = (undefined4 *)(param_1 + 0x24);
  if (7 < _param_2) {
    if (0x7ffffffe < _param_2) {
      uVar3 = *(uint *)(param_1 + 0x14) | 1;
      *(uint *)(param_1 + 0x14) = uVar3;
      if ((*(uint *)(param_1 + 0x10) & uVar3) != 0) {
        __throw_ios_failure("ios_base::_M_grow_words is not valid");
      }
      if (in_stack_0000000c == '\0') {
        *(undefined4 *)(param_1 + 0x1c) = 0;
      }
      else {
        *(undefined4 *)(param_1 + 0x20) = 0;
      }
      __Unwind_SjLj_Unregister();
      return (undefined4 *)(param_1 + 0x1c);
    }
    local_54 = _param_2 + 1;
    local_58 = operator_new__(local_54 * 8);
    puVar5 = local_58;
    for (iVar4 = _param_2; iVar4 != -1; iVar4 = iVar4 + -1) {
      *puVar5 = 0;
      puVar5[1] = 0;
      puVar5 = puVar5 + 2;
    }
    for (iVar4 = 0; iVar4 < *(int *)(param_1 + 100); iVar4 = iVar4 + 1) {
      uVar1 = *(undefined4 *)(*(int *)(param_1 + 0x68) + iVar4 * 8);
      local_58[iVar4 * 2 + 1] = *(undefined4 *)(*(int *)(param_1 + 0x68) + 4 + iVar4 * 8);
      local_58[iVar4 * 2] = uVar1;
    }
    pvVar2 = *(void **)(param_1 + 0x68);
    if ((pvVar2 != (void *)0x0) && (pvVar2 != (void *)(param_1 + 0x24))) {
      if (pvVar2 != (void *)0x0) {
        operator_delete__(pvVar2);
      }
      *(undefined4 *)(param_1 + 0x68) = 0;
    }
  }
  *(undefined4 **)(param_1 + 0x68) = local_58;
  *(int *)(param_1 + 100) = local_54;
  __Unwind_SjLj_Unregister();
  return local_58 + _param_2 * 2;
}

