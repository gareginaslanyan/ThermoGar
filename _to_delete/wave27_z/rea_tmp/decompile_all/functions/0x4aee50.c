// rea decompile_all
// name: std::ios::_M_cache_locale
// address: 0x4aee50
// body: available
// range: 0x4aee50-0x4af005 inclusive
// range: 0x4af030-0x4af08e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ios::_M_cache_locale(std::locale const&) */

void __thiscall std::ios::_M_cache_locale(ios *this,locale *param_1)

{
  int iVar1;
  bool bVar2;
  uint uVar3;
  ctype *pcVar4;
  id *this_00;
  id *extraout_ECX;
  id *piVar5;
  locale *in_stack_00000008;
  
  __Unwind_SjLj_Register();
  uVar3 = locale::id::_M_id(this_00);
  bVar2 = false;
  if ((uVar3 < *(uint *)(*(int *)in_stack_00000008 + 8)) &&
     (*(int *)(*(int *)(*(int *)in_stack_00000008 + 4) + uVar3 * 4) != 0)) {
    bVar2 = true;
  }
  if (bVar2) {
    pcVar4 = use_facet<std::ctype<char>>(in_stack_00000008);
    *(ctype **)(param_1 + 0x7c) = pcVar4;
    piVar5 = extraout_ECX;
  }
  else {
    *(undefined4 *)(param_1 + 0x7c) = 0;
    piVar5 = (id *)param_1;
  }
  uVar3 = locale::id::_M_id(piVar5);
  bVar2 = false;
  piVar5 = *(id **)(*(int *)in_stack_00000008 + 4);
  if ((uVar3 < *(uint *)(*(int *)in_stack_00000008 + 8)) && (*(int *)(piVar5 + uVar3 * 4) != 0)) {
    bVar2 = true;
  }
  if (bVar2) {
    uVar3 = locale::id::_M_id(piVar5);
    iVar1 = *(int *)(*(int *)in_stack_00000008 + 4);
    if ((*(uint *)(*(int *)in_stack_00000008 + 8) <= uVar3) || (*(int *)(iVar1 + uVar3 * 4) == 0)) {
      __throw_bad_cast();
    }
    *(undefined4 *)(param_1 + 0x80) = *(undefined4 *)(iVar1 + uVar3 * 4);
    piVar5 = (id *)param_1;
  }
  else {
    *(undefined4 *)(param_1 + 0x80) = 0;
  }
  uVar3 = locale::id::_M_id(piVar5);
  bVar2 = false;
  piVar5 = *(id **)(*(int *)in_stack_00000008 + 4);
  if ((uVar3 < *(uint *)(*(int *)in_stack_00000008 + 8)) && (*(int *)(piVar5 + uVar3 * 4) != 0)) {
    bVar2 = true;
  }
  if (bVar2) {
    uVar3 = locale::id::_M_id(piVar5);
    iVar1 = *(int *)(*(int *)in_stack_00000008 + 4);
    if ((*(uint *)(*(int *)in_stack_00000008 + 8) <= uVar3) || (*(int *)(iVar1 + uVar3 * 4) == 0)) {
      __throw_bad_cast();
    }
    *(undefined4 *)(param_1 + 0x84) = *(undefined4 *)(iVar1 + uVar3 * 4);
  }
  else {
    *(undefined4 *)(param_1 + 0x84) = 0;
  }
  __Unwind_SjLj_Unregister();
  return;
}

