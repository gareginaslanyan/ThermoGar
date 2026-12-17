// rea decompile_all
// name: std::filebuf::_M_convert_to_external
// address: 0x49ee2c
// body: available
// range: 0x49ee2c-0x49efa9 inclusive
// range: 0x49efac-0x49efe7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::_M_convert_to_external(char*, int) */

bool __thiscall std::filebuf::_M_convert_to_external(filebuf *this,char *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  __basic_file<char> *this_00;
  __basic_file<char> *extraout_ECX;
  __basic_file<char> *p_Var5;
  __basic_file<char> *this_01;
  __basic_file<char> *extraout_ECX_00;
  char *pcVar6;
  int in_stack_0000000c;
  int *piVar7;
  int local_20;
  char *local_1c;
  int local_18;
  undefined4 local_14;
  
  local_1c = param_1;
  piVar7 = *(int **)(param_1 + 0x58);
  if (piVar7 == (int *)0x0) {
    __throw_bad_cast();
  }
  cVar1 = (**(code **)(*piVar7 + 0x18))(piVar7);
  if (cVar1 == '\0') {
    piVar7 = *(int **)(local_1c + 0x58);
    iVar2 = (**(code **)(*piVar7 + 0x20))();
    __alloca((size_t)piVar7);
    pcVar3 = local_1c + 0x38;
    uVar4 = (**(code **)(**(int **)(local_1c + 0x58) + 8))
                      (*(int **)(local_1c + 0x58),pcVar3,param_2,param_2 + in_stack_0000000c,
                       &local_14,&local_20,(int *)((int)&local_20 + iVar2 * in_stack_0000000c),
                       &local_18);
    p_Var5 = extraout_ECX;
    if (uVar4 < 2) {
      in_stack_0000000c = local_18 - (int)&local_20;
      param_2 = (int)&local_20;
    }
    else if (uVar4 != 3) {
      __throw_ios_failure("basic_filebuf::_M_convert_to_external conversion error");
      p_Var5 = extraout_ECX_00;
      in_stack_0000000c = iVar2 * in_stack_0000000c;
      param_2 = (int)&local_20;
    }
    pcVar6 = local_1c + 0x28;
    local_20 = __basic_file<char>::xsputn(p_Var5,pcVar6,param_2);
    if (local_20 == in_stack_0000000c && uVar4 == 1) {
      iVar2 = (**(code **)(**(int **)(local_1c + 0x58) + 8))
                        (*(int **)(local_1c + 0x58),pcVar3,local_14,*(undefined4 *)(local_1c + 0x14)
                         ,&local_14,param_2,param_2 + in_stack_0000000c,&local_18);
      if (iVar2 != 2) {
        iVar2 = __basic_file<char>::xsputn(this_01,pcVar6,param_2);
        return iVar2 == local_18 - param_2;
      }
      __throw_ios_failure("basic_filebuf::_M_convert_to_external conversion error");
    }
  }
  else {
    local_20 = __basic_file<char>::xsputn(this_00,local_1c + 0x28,param_2);
  }
  return local_20 == in_stack_0000000c;
}

