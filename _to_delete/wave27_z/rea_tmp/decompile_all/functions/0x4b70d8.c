// rea decompile_all
// name: std::operator>>
// address: 0x4b70d8
// body: available
// range: 0x4b70d8-0x4b72e4 inclusive
// range: 0x4b72e8-0x4b73ec inclusive
// range: 0x4b747e-0x4b7525 inclusive
// range: 0x4b7536-0x4b7555 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::istream& std::TEMPNAMEPLACEHOLDERVALUE(std::istream&, std::string&) */

istream * std::operator>>(istream *param_1,string *param_2)

{
  string *psVar1;
  byte *pbVar2;
  ctype *pcVar3;
  sentry *this;
  locale *this_00;
  string *extraout_ECX;
  uint uVar4;
  undefined1 auStackY_1ac [128];
  string *local_118;
  string *local_10c;
  uint local_fc;
  int local_f8;
  uint local_f4;
  uint local_f0;
  istream local_e1 [5];
  undefined4 local_dc;
  code *local_c8;
  undefined **local_c4;
  undefined1 *local_c0;
  undefined *local_bc;
  undefined1 *local_b8;
  locale local_ac [16];
  undefined1 local_9c [128];
  undefined1 local_1c [12];
  
  local_c0 = local_1c;
  local_b8 = auStackY_1ac + 0x80;
  local_c8 = ___gxx_personality_sj0;
  local_c4 = &PTR_DAT_004b8ef0;
  local_bc = &DAT_004b73ed;
  __Unwind_SjLj_Register();
  local_f4 = 0;
  local_f0 = 0;
  local_dc = 0xffffffff;
  istream::sentry::sentry(this,local_e1,SUB41(param_1,0));
  if (local_e1[0] != (istream)0x0) {
    local_dc = 3;
    string::_M_mutate((string *)0x0,(uint)param_2,0,*(uint *)(*(int *)param_2 + -0xc));
    local_f8 = 0;
    local_fc = *(uint *)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 8);
    if ((int)local_fc < 1) {
      local_fc = 0x3ffffffc;
    }
    locale::locale(local_ac,local_ac);
    local_dc = 2;
    pcVar3 = use_facet<std::ctype<char>>(local_ac);
    locale::~locale(this_00);
    psVar1 = *(string **)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x78);
    if (*(byte **)(psVar1 + 8) < *(byte **)(psVar1 + 0xc)) {
      local_10c = (string *)(uint)**(byte **)(psVar1 + 8);
      local_118 = psVar1;
    }
    else {
      local_dc = 3;
      local_10c = (string *)(**(code **)(*(int *)psVar1 + 0x24))();
      local_118 = extraout_ECX;
    }
    while ((local_f0 < local_fc && (local_10c != (string *)0xffffffff))) {
      local_118 = (string *)pcVar3;
      if ((*(byte *)(*(int *)(pcVar3 + 0x18) + ((uint)local_10c & 0xff) * 2) & 8) != 0) break;
      if (local_f8 == 0x80) {
        local_dc = 3;
        string::append(param_2,(char *)param_2,(uint)local_9c);
        local_f8 = 0;
      }
      local_9c[local_f8] = local_10c._0_1_;
      local_f0 = local_f0 + 1;
      local_118 = (string *)0xffffffff;
      pbVar2 = *(byte **)(psVar1 + 8);
      if (pbVar2 < *(byte **)(psVar1 + 0xc)) {
        uVar4 = (uint)*pbVar2;
        *(byte **)(psVar1 + 8) = pbVar2 + 1;
      }
      else {
        local_dc = 3;
        uVar4 = (**(code **)(*(int *)psVar1 + 0x28))();
      }
      if (uVar4 != 0xffffffff) {
        if (*(byte **)(psVar1 + 8) < *(byte **)(psVar1 + 0xc)) {
          local_118 = (string *)(uint)**(byte **)(psVar1 + 8);
        }
        else {
          local_dc = 3;
          local_118 = (string *)(**(code **)(*(int *)psVar1 + 0x24))();
        }
      }
      local_f8 = local_f8 + 1;
      local_10c = local_118;
    }
    local_dc = 3;
    string::append(local_118,(char *)param_2,(uint)local_9c);
    if (local_10c == (string *)0xffffffff) {
      local_f4 = 2;
    }
    *(undefined4 *)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 8) = 0;
  }
  if (local_f0 == 0) {
    local_f4 = local_f4 | 4;
  }
  if (local_f4 == 0) {
    __Unwind_SjLj_Unregister();
    return param_1;
  }
  local_dc = 0xffffffff;
  ios::clear();
  __Unwind_SjLj_Unregister();
  return param_1;
}

