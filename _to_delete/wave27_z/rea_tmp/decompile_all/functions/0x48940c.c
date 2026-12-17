// rea decompile_all
// name: std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::_M_group_int
// address: 0x48940c
// body: available
// range: 0x48940c-0x4894b8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::_M_group_int(char
   const*, unsigned int, char, std::ios_base&, char*, char*, int&) const */

void __thiscall
std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::_M_group_int
          (num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>> *this,char *param_1,
          uint param_2,char param_3,ios_base *param_4,char *param_5,char *param_6,int *param_7)

{
  int iVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  undefined3 in_stack_0000000d;
  int *in_stack_00000020;
  
  iVar4 = 0;
  uVar3 = *(uint *)(param_5 + 0xc) & 0x4a;
  if ((*(uint *)(param_5 + 0xc) & 0x200) != 0) {
    iVar1 = *in_stack_00000020;
    if (iVar1 < 2) goto LAB_0048946e;
    if (uVar3 == 0x40) {
      iVar4 = 1;
      *param_6 = (char)*param_7;
    }
    else {
      if (uVar3 != 8) goto LAB_0048946e;
      iVar4 = 2;
      *param_6 = (char)*param_7;
      param_6[1] = *(char *)((int)param_7 + 1);
    }
  }
  iVar1 = *in_stack_00000020;
LAB_0048946e:
  pcVar2 = __add_grouping<char>
                     (param_6 + iVar4,(char)param_4,(char *)param_2,_param_3,
                      (char *)((int)param_7 + iVar4),(char *)(iVar1 + (int)param_7));
  *in_stack_00000020 = (int)pcVar2 - (int)param_6;
  return;
}

