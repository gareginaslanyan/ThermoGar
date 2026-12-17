// rea decompile_all
// name: std::string::insert
// address: 0x49b0f4
// body: available
// range: 0x49b0f4-0x49b1c6 inclusive
// range: 0x49b1d4-0x49b1e2 inclusive
// range: 0x49b1e4-0x49b28d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::insert(unsigned int, char const*, unsigned int) */

uint __thiscall std::string::insert(string *this,uint param_1,char *param_2,uint param_3)

{
  char *pcVar1;
  char *pcVar2;
  string *this_00;
  string *extraout_ECX;
  uint uVar3;
  int iVar4;
  uint in_stack_00000010;
  
  uVar3 = *(uint *)param_1;
  if (*(char **)(uVar3 - 0xc) < param_2) {
    __throw_out_of_range("basic_string::insert");
    uVar3 = *(uint *)param_1;
  }
  this_00 = *(string **)(uVar3 - 0xc);
  if (0x3ffffffcU - (int)this_00 < in_stack_00000010) {
    __throw_length_error("basic_string::insert");
    uVar3 = *(uint *)param_1;
    this_00 = extraout_ECX;
  }
  if (((*(int *)(uVar3 - 4) < 1) && (uVar3 <= param_3)) &&
     (this_00 = *(string **)(uVar3 - 0xc), param_3 <= this_00 + uVar3)) {
    _M_mutate(this_00,param_1,(uint)param_2,0);
    pcVar1 = (char *)(*(int *)param_1 + (param_3 - uVar3));
    pcVar2 = param_2 + *(int *)param_1;
    if (pcVar2 < pcVar1 + in_stack_00000010) {
      if (pcVar1 < pcVar2) {
        iVar4 = (int)pcVar2 - (int)pcVar1;
        memcpy(pcVar2,pcVar1,iVar4);
        memcpy(pcVar2 + iVar4,pcVar2 + in_stack_00000010,in_stack_00000010 - iVar4);
      }
      else {
        memcpy(pcVar2,pcVar1 + in_stack_00000010);
      }
    }
    else {
      memcpy(pcVar2,pcVar1);
    }
  }
  else {
    _M_mutate(this_00,param_1,(uint)param_2,0);
    if (in_stack_00000010 == 1) {
      param_2[*(int *)param_1] = *(char *)param_3;
      return param_1;
    }
    if (in_stack_00000010 == 0) {
      return param_1;
    }
    memcpy(param_2 + *(int *)param_1,param_3);
  }
  return param_1;
}

