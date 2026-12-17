// rea decompile_all
// name: std::moneypunct_byname<char,false>::moneypunct_byname
// address: 0x4a5010
// body: available
// range: 0x4a5010-0x4a50c3 inclusive
// range: 0x4a5110-0x4a5156 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::moneypunct_byname<char, false>::moneypunct_byname(char const*, unsigned int) */

void __thiscall
std::moneypunct_byname<char,false>::moneypunct_byname
          (moneypunct_byname<char,false> *this,char *param_1,uint param_2)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  undefined1 uVar4;
  int in_stack_0000000c;
  undefined1 auStackY_ec [128];
  int *local_48 [2];
  undefined4 local_40;
  code *local_2c;
  undefined *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_24 = auStack_18 + 8;
  local_1c = auStackY_ec + 0x80;
  local_2c = ___gxx_personality_sj0;
  local_28 = &DAT_004b953c;
  local_20 = &LAB_004a50c4;
  __Unwind_SjLj_Register();
  *(undefined ***)param_1 = &PTR__moneypunct_004c6150;
  param_1[8] = '\0';
  param_1[9] = '\0';
  param_1[10] = '\0';
  param_1[0xb] = '\0';
  *(uint *)(param_1 + 4) = (uint)(in_stack_0000000c != 0);
  uVar4 = 1;
  local_40 = 2;
  moneypunct<char,false>::_M_initialize_moneypunct((int *)param_1,(char *)0x0);
  iVar1 = 2;
  *(undefined ***)param_1 = &PTR__moneypunct_byname_004c6588;
  pcVar2 = (char *)param_2;
  pcVar3 = "C";
  do {
    if (iVar1 == 0) break;
    iVar1 = iVar1 + -1;
    uVar4 = *pcVar2 == *pcVar3;
    pcVar2 = pcVar2 + 1;
    pcVar3 = pcVar3 + 1;
  } while ((bool)uVar4);
  if (!(bool)uVar4) {
    iVar1 = 6;
    pcVar2 = (char *)param_2;
    pcVar3 = "POSIX";
    do {
      if (iVar1 == 0) break;
      iVar1 = iVar1 + -1;
      uVar4 = *pcVar2 == *pcVar3;
      pcVar2 = pcVar2 + 1;
      pcVar3 = pcVar3 + 1;
    } while ((bool)uVar4);
    if (!(bool)uVar4) {
      local_40 = 1;
      locale::facet::_S_create_c_locale(local_48,(char *)param_2,(int *)0x0);
      moneypunct<char,false>::_M_initialize_moneypunct((int *)param_1,(char *)local_48[0]);
      locale::facet::_S_destroy_c_locale(local_48);
    }
  }
  __Unwind_SjLj_Unregister();
  return;
}

