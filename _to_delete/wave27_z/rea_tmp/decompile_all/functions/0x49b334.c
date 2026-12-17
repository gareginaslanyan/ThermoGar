// rea decompile_all
// name: std::string::insert
// address: 0x49b334
// body: available
// range: 0x49b334-0x49b39d inclusive
// range: 0x49b3a4-0x49b41c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::insert(unsigned int, unsigned int, char) */

uint __thiscall std::string::insert(string *this,uint param_1,uint param_2,char param_3)

{
  char cVar1;
  string *this_00;
  undefined3 in_stack_0000000d;
  char in_stack_00000010;
  uint uVar2;
  
  if (*(uint *)(*(int *)param_1 + -0xc) < param_2) {
    __throw_out_of_range("basic_string::insert");
  }
  if (0x3ffffffcU - (int)*(string **)(*(int *)param_1 + -0xc) < _param_3) {
    __throw_length_error("basic_string::_M_replace_aux");
    uVar2 = 0;
    _M_mutate(this_00,param_1,param_2,0);
    cVar1 = param_3;
  }
  else {
    uVar2 = _param_3;
    _M_mutate(*(string **)(*(int *)param_1 + -0xc),param_1,param_2,0);
    cVar1 = in_stack_00000010;
  }
  if (_param_3 == 1) {
    *(char *)(*(int *)param_1 + param_2) = cVar1;
    return param_1;
  }
  if (_param_3 == 0) {
    return param_1;
  }
  memset(param_2 + *(int *)param_1,(int)in_stack_00000010,_param_3,uVar2);
  return param_1;
}

