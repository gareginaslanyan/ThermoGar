// rea decompile_all
// name: std::string::_M_mutate
// address: 0x49c094
// body: available
// range: 0x49c094-0x49c182 inclusive
// range: 0x49c184-0x49c1bb inclusive
// range: 0x49c1d1-0x49c262 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::_M_mutate(unsigned int, unsigned int, unsigned int) */

void __thiscall std::string::_M_mutate(string *this,uint param_1,uint param_2,uint param_3)

{
  allocator *paVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint in_stack_00000010;
  allocator local_2c [28];
  
  __Unwind_SjLj_Register();
  iVar4 = *(int *)param_1;
  uVar3 = *(int *)(iVar4 + -0xc) - param_2;
  uVar2 = (in_stack_00000010 + *(int *)(iVar4 + -0xc)) - param_3;
  if ((*(uint *)(iVar4 + -8) < uVar2) || (0 < *(int *)(iVar4 + -4))) {
    iVar4 = _Rep::_S_create(uVar2,*(uint *)(iVar4 + -8),local_2c);
    if (param_2 != 0) {
      memcpy();
    }
    if (uVar3 != param_3) {
      memcpy();
    }
    paVar1 = (allocator *)(*(int *)param_1 + -0xc);
    if (paVar1 != (allocator *)&_Rep::_S_empty_rep_storage) {
      iVar5 = __gnu_cxx::__exchange_and_add((int *)(*(int *)param_1 + -4),-1);
      if (iVar5 < 1) {
        _Rep::_M_destroy(paVar1);
      }
    }
    *(int *)param_1 = iVar4 + 0xc;
  }
  else if (param_3 != in_stack_00000010 && uVar3 != param_3) {
    memmove();
  }
  iVar4 = *(int *)param_1;
  *(undefined4 *)(iVar4 + -4) = 0;
  *(uint *)(iVar4 + -0xc) = uVar2;
  *(undefined1 *)(iVar4 + uVar2) = 0;
  __Unwind_SjLj_Unregister();
  return;
}

