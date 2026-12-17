// rea decompile_all
// name: std::getline<char,std::char_traits<char>,std::allocator<char>>
// address: 0x4b48b8
// body: available
// range: 0x4b48b8-0x4b49a5 inclusive
// range: 0x4b49a8-0x4b4b70 inclusive
// range: 0x4b4bb6-0x4b4bf7 inclusive
// range: 0x4b4c36-0x4b4cd2 inclusive
// range: 0x4b4ce3-0x4b4d02 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::istream& std::getline<char, std::char_traits<char>, std::allocator<char> >(std::istream&,
   std::string&, char) */

istream * std::getline<char,std::char_traits<char>,std::allocator<char>>
                    (istream *param_1,string *param_2,char param_3)

{
  int *piVar1;
  byte *pbVar2;
  string *this;
  uint uVar3;
  undefined1 auStackY_19c [128];
  uint local_104;
  uint local_fc;
  string *local_f0;
  uint local_ec;
  uint local_e4;
  istream local_d1 [5];
  undefined4 local_cc;
  code *local_b8;
  undefined **local_b4;
  undefined1 *local_b0;
  undefined *local_ac;
  undefined1 *local_a8;
  string local_9c [128];
  undefined1 local_1c [12];
  
  local_a8 = auStackY_19c + 0x80;
  local_b4 = &PTR_DAT_004b8ee0;
  local_b0 = local_1c;
  local_b8 = ___gxx_personality_sj0;
  local_ac = &DAT_004b4b78;
  __Unwind_SjLj_Register();
  local_e4 = 0;
  local_ec = 0;
  local_cc = 0xffffffff;
  istream::sentry::sentry((sentry *)param_1,local_d1,SUB41(param_1,0));
  if (local_d1[0] != (istream)0x0) {
    local_cc = 2;
    string::_M_mutate(this,(uint)param_2,0,*(uint *)(*(int *)param_2 + -0xc));
    local_f0 = (string *)0x0;
    piVar1 = *(int **)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x78);
    if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
      local_fc = (uint)*(byte *)piVar1[2];
    }
    else {
      local_cc = 2;
      local_fc = (**(code **)(*piVar1 + 0x24))();
    }
    while (((local_e4 < 0x3ffffffc && (local_fc != 0xffffffff)) && (local_fc != (byte)param_3))) {
      if (local_f0 == (string *)0x80) {
        local_cc = 2;
        string::append(param_2,(char *)param_2,(uint)local_9c);
        local_f0 = (string *)0x0;
      }
      local_9c[(int)local_f0] = local_fc._0_1_;
      local_e4 = local_e4 + 1;
      local_104 = 0xffffffff;
      pbVar2 = (byte *)piVar1[2];
      if (pbVar2 < (byte *)piVar1[3]) {
        uVar3 = (uint)*pbVar2;
        piVar1[2] = (int)(pbVar2 + 1);
      }
      else {
        local_cc = 2;
        uVar3 = (**(code **)(*piVar1 + 0x28))();
      }
      if (uVar3 != 0xffffffff) {
        if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
          local_104 = (uint)*(byte *)piVar1[2];
        }
        else {
          local_cc = 2;
          local_104 = (**(code **)(*piVar1 + 0x24))();
        }
      }
      local_f0 = local_f0 + 1;
      local_fc = local_104;
    }
    local_cc = 2;
    string::append(local_f0,(char *)param_2,(uint)local_9c);
    if (local_fc == 0xffffffff) {
      local_ec = 2;
    }
    else if (local_fc == (byte)param_3) {
      local_e4 = local_e4 + 1;
      if ((uint)piVar1[2] < (uint)piVar1[3]) {
        piVar1[2] = piVar1[2] + 1;
      }
      else {
        local_cc = 2;
        (**(code **)(*piVar1 + 0x28))();
      }
    }
    else {
      local_ec = 4;
    }
  }
  if (local_e4 == 0) {
    local_ec = local_ec | 4;
  }
  if (local_ec == 0) {
    __Unwind_SjLj_Unregister();
    return param_1;
  }
  local_cc = 0xffffffff;
  ios::clear();
  __Unwind_SjLj_Unregister();
  return param_1;
}

