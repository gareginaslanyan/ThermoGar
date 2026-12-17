// rea decompile_all
// name: std::string::assign
// address: 0x49aca4
// body: available
// range: 0x49aca4-0x49ad71 inclusive
// range: 0x49adab-0x49ae07 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::assign(std::string const&) */

string * __thiscall std::string::assign(string *this,string *param_1)

{
  allocator *paVar1;
  int iVar2;
  int iVar3;
  _Rep *this_00;
  int *in_stack_00000008;
  undefined1 local_2c [28];
  
  __Unwind_SjLj_Register();
  iVar2 = *in_stack_00000008;
  this_00 = (_Rep *)(iVar2 + -0xc);
  if ((_Rep *)(*(int *)param_1 + -0xc) != this_00) {
    if (*(int *)(iVar2 + -4) < 0) {
      iVar2 = _Rep::_M_clone(this_00,(allocator *)this_00,(uint)local_2c);
    }
    else if (this_00 != (_Rep *)&_Rep::_S_empty_rep_storage) {
      __gnu_cxx::__atomic_add((int *)(iVar2 + -4),1);
    }
    paVar1 = (allocator *)(*(int *)param_1 + -0xc);
    if ((paVar1 != (allocator *)&_Rep::_S_empty_rep_storage) &&
       (iVar3 = __gnu_cxx::__exchange_and_add((int *)(*(int *)param_1 + -4),-1), iVar3 < 1)) {
      _Rep::_M_destroy(paVar1);
    }
    *(int *)param_1 = iVar2;
  }
  __Unwind_SjLj_Unregister();
  return param_1;
}

