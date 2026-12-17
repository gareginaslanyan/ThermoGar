// rea decompile_all
// name: std::collate<char>::do_transform
// address: 0x482aec
// body: available
// range: 0x482aec-0x482cac inclusive
// range: 0x482d04-0x482d2d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::collate<char>::do_transform(char const*, char const*) const */

char * std::collate<char>::do_transform(char *param_1,char *param_2)

{
  uint uVar1;
  int iVar2;
  string *this;
  collate<char> *this_00;
  string *extraout_ECX;
  collate<char> *this_01;
  string *extraout_ECX_00;
  string *this_02;
  string *extraout_ECX_01;
  string *psVar3;
  char *in_stack_0000000c;
  allocator *in_stack_00000010;
  undefined1 auStackY_11c [128];
  char *pcVar4;
  string **local_88;
  uint local_84;
  string *local_80;
  string *local_7c;
  char *local_74;
  undefined4 local_6c;
  code *local_58;
  undefined *local_54;
  undefined1 *local_50;
  undefined1 *local_4c;
  undefined1 *local_48;
  string *local_2c [4];
  undefined1 local_1c [12];
  
  local_50 = local_1c;
  local_48 = auStackY_11c + 0x80;
  local_58 = ___gxx_personality_sj0;
  local_74 = param_2;
  local_54 = &DAT_004b97ad;
  local_4c = &LAB_00482cad;
  __Unwind_SjLj_Register();
  local_6c = 3;
  std::string::string<char_const*>(this,(char *)local_2c,in_stack_0000000c,in_stack_00000010);
  local_7c = local_2c[0];
  local_6c = 2;
  local_80 = local_2c[0] + (int)*(string **)(local_2c[0] + -0xc);
  local_84 = ((int)in_stack_00000010 - (int)in_stack_0000000c) * 2;
  pcVar4 = param_1;
  std::string::string(*(string **)(local_2c[0] + -0xc));
  while( true ) {
    __alloca((size_t)pcVar4);
    local_6c = 1;
    pcVar4 = local_74;
    uVar1 = _M_transform(this_00,local_74,(char *)&local_80,(uint)local_7c);
    psVar3 = extraout_ECX;
    if (local_84 <= uVar1) {
      local_84 = uVar1 + 1;
      __alloca((size_t)pcVar4);
      _M_transform(this_01,local_74,(char *)&local_80,(uint)local_7c);
      psVar3 = extraout_ECX_00;
    }
    local_88 = &local_80;
    local_6c = 1;
    std::string::append(psVar3,param_1,(uint)local_88);
    iVar2 = strlen();
    local_7c = local_7c + iVar2;
    if (local_7c == local_80) break;
    local_7c = local_7c + 1;
    uVar1 = *(uint *)(*(int *)param_1 + -0xc);
    psVar3 = this_02;
    if (uVar1 == 0x3ffffffc) {
      local_6c = 1;
      __throw_length_error("basic_string::_M_replace_aux");
      psVar3 = extraout_ECX_01;
    }
    local_6c = 1;
    pcVar4 = param_1;
    std::string::_M_mutate(psVar3,(uint)param_1,uVar1,0);
    *(undefined1 *)(*(int *)param_1 + uVar1) = 0;
  }
  local_6c = 0xffffffff;
  std::string::~string(this_02);
  __Unwind_SjLj_Unregister();
  return param_1;
}

