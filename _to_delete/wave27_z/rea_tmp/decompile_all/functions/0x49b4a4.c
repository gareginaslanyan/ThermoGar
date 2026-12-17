// rea decompile_all
// name: std::string::resize
// address: 0x49b4a4
// body: available
// range: 0x49b4a4-0x49b59c inclusive
// range: 0x49b5a4-0x49b5cb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::resize(unsigned int, char) */

void __thiscall std::string::resize(string *this,uint param_1,char param_2)

{
  uint uVar1;
  string *extraout_ECX;
  undefined3 in_stack_00000009;
  byte in_stack_0000000c;
  undefined1 uVar2;
  uint uVar3;
  undefined4 uStack_18;
  
  uStack_18 = (uint)in_stack_0000000c << 0x18;
  if (0x3ffffffc < _param_2) {
    __throw_length_error("basic_string::resize");
    this = extraout_ECX;
  }
  uVar1 = *(uint *)(*(int *)param_1 + -0xc);
  if (uVar1 < _param_2) {
    _param_2 = _param_2 - uVar1;
    if (0x3ffffffc - uVar1 < _param_2) {
      __throw_length_error("basic_string::_M_replace_aux");
      uVar2 = 0;
      _M_mutate((string *)0x0,param_1,uVar1,0);
      uStack_18 = _param_2;
    }
    else {
      uVar3 = _param_2;
      _M_mutate((string *)0x0,param_1,uVar1,0);
      uVar2 = (undefined1)uVar3;
    }
    if (_param_2 == 1) {
      *(undefined1 *)(*(int *)param_1 + uVar1) = uVar2;
      return;
    }
    if (_param_2 != 0) {
      uStack_18._3_1_ = (char)(uStack_18 >> 0x18);
      memset(uVar1 + *(int *)param_1,(int)uStack_18._3_1_,_param_2);
      return;
    }
  }
  else if (_param_2 < uVar1) {
    _M_mutate(this,param_1,_param_2,uVar1 - _param_2);
    return;
  }
  return;
}

