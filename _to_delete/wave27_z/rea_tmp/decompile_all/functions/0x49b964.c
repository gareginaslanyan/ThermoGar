// rea decompile_all
// name: std::string::replace
// address: 0x49b964
// body: available
// range: 0x49b964-0x49bb2d inclusive
// range: 0x49bb34-0x49bc72 inclusive
// range: 0x49bcbf-0x49bd43 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0049bad0) */
/* std::string::replace(unsigned int, unsigned int, char const*, unsigned int) */

uint __thiscall
std::string::replace(string *this,uint param_1,uint param_2,char *param_3,uint param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  int iVar3;
  string *psVar4;
  allocator *in_stack_00000014;
  undefined1 *local_2c [7];
  
  __Unwind_SjLj_Register();
  if (*(uint *)(*(int *)param_1 + -0xc) < param_2) {
    __throw_out_of_range("basic_string::replace");
  }
  psVar4 = (string *)(*(int *)(*(int *)param_1 + -0xc) - param_2);
  if (psVar4 <= param_3) {
    param_3 = (char *)psVar4;
  }
  if ((allocator *)(0x3ffffffcU - (*(int *)(*(int *)param_1 + -0xc) - (int)param_3)) <
      in_stack_00000014) {
    __throw_length_error("basic_string::replace");
  }
  uVar1 = *(uint *)param_1;
  if (((0 < *(int *)(uVar1 - 4)) || (param_4 < uVar1)) || (uVar1 + *(int *)(uVar1 - 0xc) < param_4))
  {
    _M_mutate((string *)param_2,param_1,param_2,(uint)param_3);
    if (in_stack_00000014 == (allocator *)0x1) {
      *(undefined1 *)(*(int *)param_1 + param_2) = *(undefined1 *)param_4;
    }
    else if (in_stack_00000014 != (allocator *)0x0) {
      memcpy();
    }
    __Unwind_SjLj_Unregister();
    return param_1;
  }
  if (((allocator *)(*(int *)param_1 + param_2) < in_stack_00000014 + param_4) &&
     (param_4 < (allocator *)(*(int *)param_1 + param_2) + (int)param_3)) {
    string((string *)param_4,(char *)local_2c,param_4,in_stack_00000014);
    puVar2 = local_2c[0];
    _M_mutate((string *)param_3,param_1,param_2,(uint)param_3);
    if (in_stack_00000014 == (allocator *)0x1) {
      *(undefined1 *)(*(int *)param_1 + param_2) = *puVar2;
    }
    else if (in_stack_00000014 != (allocator *)0x0) {
      memcpy();
    }
    if (((allocator *)(local_2c[0] + -0xc) != (allocator *)&_Rep::_S_empty_rep_storage) &&
       (iVar3 = __gnu_cxx::__exchange_and_add((int *)(local_2c[0] + -4),-1), iVar3 < 1)) {
      _Rep::_M_destroy((allocator *)(local_2c[0] + -0xc));
    }
  }
  else {
    _M_mutate((string *)param_3,param_1,param_2,(uint)param_3);
    memcpy();
  }
  __Unwind_SjLj_Unregister();
  return param_1;
}

