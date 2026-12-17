// rea decompile_all
// name: std::filebuf::xsputn
// address: 0x49fb1c
// body: available
// range: 0x49fb1c-0x49fb79 inclusive
// range: 0x49fb7c-0x49fc69 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::xsputn(char const*, int) */

int __thiscall std::filebuf::xsputn(filebuf *this,char *param_1,int param_2)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  __basic_file<char> *p_Var4;
  streambuf *extraout_ECX;
  int *piVar5;
  __basic_file<char> *p_Var6;
  int in_stack_0000000c;
  int local_18 [2];
  
  piVar5 = *(int **)(param_1 + 0x58);
  bVar1 = param_1[0x30];
  if (piVar5 == (int *)0x0) {
    __throw_bad_cast();
  }
  cVar2 = (**(code **)(*piVar5 + 0x18))(piVar5);
  p_Var4 = (__basic_file<char> *)extraout_ECX;
  if (((cVar2 != '\0') && ((bVar1 & 0x10) != 0)) && (param_1[0x49] == '\0')) {
    local_18[1] = 0x400;
    p_Var4 = *(__basic_file<char> **)(param_1 + 0x14);
    local_18[0] = *(int *)(param_1 + 0x18) - (int)p_Var4;
    if ((param_1[0x4a] == '\0') && (1 < *(uint *)(param_1 + 0x44))) {
      local_18[0] = *(uint *)(param_1 + 0x44) - 1;
    }
    piVar5 = local_18;
    if (0x3ff < local_18[0]) {
      piVar5 = local_18 + 1;
    }
    if (*piVar5 <= in_stack_0000000c) {
      p_Var6 = p_Var4 + -*(int *)(param_1 + 0x10);
      p_Var4 = (__basic_file<char> *)
               __basic_file<char>::xsputn_2
                         (p_Var4,param_1 + 0x28,*(int *)(param_1 + 0x10),(char *)p_Var6,param_2);
      if (p_Var6 + in_stack_0000000c == p_Var4) {
        iVar3 = *(int *)(param_1 + 0x40);
        *(int *)(param_1 + 4) = iVar3;
        *(int *)(param_1 + 8) = iVar3;
        *(int *)(param_1 + 0xc) = iVar3;
        if (((param_1[0x30] & 0x10U) == 0) || (*(uint *)(param_1 + 0x44) < 2)) {
          param_1[0x14] = '\0';
          param_1[0x15] = '\0';
          param_1[0x16] = '\0';
          param_1[0x17] = '\0';
          param_1[0x10] = '\0';
          param_1[0x11] = '\0';
          param_1[0x12] = '\0';
          param_1[0x13] = '\0';
          param_1[0x18] = '\0';
          param_1[0x19] = '\0';
          param_1[0x1a] = '\0';
          param_1[0x1b] = '\0';
          param_1[0x4a] = '\x01';
        }
        else {
          *(int *)(param_1 + 0x14) = iVar3;
          *(int *)(param_1 + 0x10) = iVar3;
          *(uint *)(param_1 + 0x18) = iVar3 + -1 + *(uint *)(param_1 + 0x44);
          param_1[0x4a] = '\x01';
        }
      }
      if ((int)p_Var6 < (int)p_Var4) {
        return (int)p_Var4 - (int)p_Var6;
      }
      return 0;
    }
  }
  iVar3 = streambuf::xsputn((streambuf *)p_Var4,param_1,param_2);
  return iVar3;
}

