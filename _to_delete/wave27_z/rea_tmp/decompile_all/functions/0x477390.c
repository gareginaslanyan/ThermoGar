// rea decompile_all
// name: __gnu_cxx::__pool_alloc_base::_M_allocate_chunk
// address: 0x477390
// body: available
// range: 0x477390-0x4774de inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __gnu_cxx::__pool_alloc_base::_M_allocate_chunk(unsigned int, int&) */

__pool_alloc_base * __thiscall
__gnu_cxx::__pool_alloc_base::_M_allocate_chunk(__pool_alloc_base *this,uint param_1,int *param_2)

{
  uint uVar1;
  int *piVar2;
  int *piVar3;
  __pool_alloc_base *p_Var4;
  undefined4 *puVar5;
  __pool_alloc_base *in_stack_0000000c;
  
  __Unwind_SjLj_Register();
  p_Var4 = _S_start_free;
  piVar2 = (int *)((int)param_2 * *(int *)in_stack_0000000c);
  piVar3 = (int *)(_S_end_free - (int)_S_start_free);
  if (piVar3 < piVar2) {
    if (piVar3 < param_2) {
      if (piVar3 != (int *)0x0) {
        puVar5 = (undefined4 *)_M_get_free_list(_S_start_free,param_1);
        *(undefined4 *)p_Var4 = *puVar5;
        *puVar5 = p_Var4;
      }
      uVar1 = ((_S_heap_size >> 4) + 7 & 0xfffffff8) + (int)piVar2 * 2;
      _S_start_free = operator_new(uVar1);
      _S_heap_size = _S_heap_size + uVar1;
      _S_end_free = (int)_S_start_free + uVar1;
      p_Var4 = (__pool_alloc_base *)_M_allocate_chunk(in_stack_0000000c,param_1,param_2);
      __Unwind_SjLj_Unregister();
      return p_Var4;
    }
    *(uint *)in_stack_0000000c = (uint)piVar3 / (uint)param_2;
    piVar2 = (int *)(((uint)piVar3 / (uint)param_2) * (int)param_2);
  }
  _S_start_free = _S_start_free + (int)piVar2;
  __Unwind_SjLj_Unregister();
  return p_Var4;
}

