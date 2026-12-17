// rea decompile_all
// name: calculateBs
// address: 0x40a4ca
// body: available
// range: 0x40a4ca-0x40a654 inclusive
// range: 0x40a68a-0x40a70e inclusive
// range: 0x40a744-0x40a7ce inclusive
// range: 0x40a804-0x40a88b inclusive
// range: 0x40a910-0x40ac87 inclusive
// range: 0x40acd0-0x40aceb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* calculateBs(std::string) */

float10 __cdecl calculateBs(int *param_1)

{
  double dVar1;
  double dVar2;
  double dVar3;
  bool bVar4;
  char *pcVar5;
  int iVar6;
  uint uVar7;
  string *this;
  undefined4 extraout_ECX;
  string *this_00;
  undefined4 extraout_ECX_00;
  undefined4 uVar8;
  undefined4 extraout_ECX_01;
  string *this_01;
  string *this_02;
  string *this_03;
  undefined4 extraout_ECX_02;
  string *this_04;
  string *this_05;
  string *this_06;
  undefined4 extraout_ECX_03;
  string *this_07;
  string *this_08;
  string *this_09;
  undefined4 extraout_ECX_04;
  string *this_10;
  string *this_11;
  string *this_12;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 extraout_ECX_15;
  undefined4 extraout_ECX_16;
  string *this_13;
  float10 fVar9;
  undefined1 auStackY_3cc [128];
  undefined4 local_2f0;
  undefined4 local_2ec;
  code *local_2d8;
  undefined *local_2d4;
  undefined1 *local_2d0;
  undefined *local_2cc;
  undefined1 *local_2c8;
  double local_2bc;
  double local_2b4;
  int local_2ac [6];
  double local_294;
  int local_28c [6];
  double local_274;
  double local_26c;
  double local_264;
  double local_25c;
  double local_254;
  double local_24c;
  double local_244;
  double local_23c;
  double local_234;
  double local_22c;
  double local_224;
  char local_21c [512];
  undefined1 local_1c [12];
  
  local_2c8 = auStackY_3cc + 0x80;
  local_2d8 = ___gxx_personality_sj0;
  local_2d4 = &DAT_0044c0ae;
  local_2d0 = local_1c;
  local_2cc = &DAT_0040a88c;
  __Unwind_SjLj_Register(&local_2f0);
  local_2ec = 0xffffffff;
  pcVar5 = (char *)std::string::c_str(this,param_1);
  strcpy(local_21c,pcVar5);
  pcVar5 = uppercase(local_21c);
  std::string::operator=(extraout_ECX,param_1,pcVar5);
  local_224 = 0.0;
  local_22c = 0.0;
  local_234 = 0.0;
  local_23c = 0.0;
  local_244 = 0.0;
  local_24c = 0.0;
  local_254 = 0.0;
  local_25c = 0.0;
  local_264 = 0.0;
  local_26c = 0.0;
  local_274 = 0.0;
  std::string::string(this_00,local_28c);
  uVar8 = extraout_ECX_00;
  while( true ) {
    local_2ec = 5;
    iVar6 = std::string::find(uVar8,param_1,'_',0);
    if (iVar6 == -1) break;
    uVar7 = std::string::find(extraout_ECX_01,param_1,'_',0);
    std::string::substr(this_01,local_2ac,param_1,0,uVar7);
    local_2ec = 4;
    std::string::operator=(this_02,local_28c,local_2ac);
    local_2ec = 5;
    std::string::~string(this_03,local_2ac);
    iVar6 = std::string::find(extraout_ECX_02,param_1,'_',0);
    std::string::substr(this_04,local_2ac,param_1,iVar6 + 1,0xffffffff);
    local_2ec = 3;
    std::string::operator=(this_05,param_1,local_2ac);
    local_2ec = 5;
    std::string::~string(this_06,local_2ac);
    uVar7 = std::string::find(extraout_ECX_03,param_1,'_',0);
    std::string::substr(this_07,local_2ac,param_1,0,uVar7);
    local_2ec = 2;
    pcVar5 = (char *)std::string::c_str(this_08,local_2ac);
    fVar9 = atof(pcVar5);
    local_294 = (double)fVar9;
    local_2ec = 5;
    std::string::~string(this_09,local_2ac);
    iVar6 = std::string::find(extraout_ECX_04,param_1,'_',0);
    std::string::substr(this_10,local_2ac,param_1,iVar6 + 1,0xffffffff);
    local_2ec = 1;
    std::string::operator=(this_11,param_1,local_2ac);
    local_2ec = 5;
    std::string::~string(this_12,local_2ac);
    bVar4 = std::operator==(extraout_ECX_05,local_28c,&_rdata);
    if (bVar4) {
      local_224 = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_06,local_28c,&DAT_0044f505);
    if (bVar4) {
      local_22c = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_07,local_28c,&DAT_0044f508);
    if (bVar4) {
      local_234 = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_08,local_28c,&DAT_0044f50b);
    if (bVar4) {
      local_23c = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_09,local_28c,&DAT_0044f510);
    if (bVar4) {
      local_244 = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_10,local_28c,&DAT_0044f513);
    if (bVar4) {
      local_24c = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_11,local_28c,&DAT_0044f516);
    if (bVar4) {
      local_254 = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_12,local_28c,&DAT_0044f50e);
    if (bVar4) {
      local_25c = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_13,local_28c,&DAT_0044f502);
    if (bVar4) {
      local_264 = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_14,local_28c,&DAT_0044f518);
    if (bVar4) {
      local_26c = local_294;
    }
    local_2ec = 5;
    bVar4 = std::operator==(extraout_ECX_15,local_28c,&DAT_0044f51b);
    uVar8 = extraout_ECX_16;
    if (bVar4) {
      local_274 = local_294;
    }
  }
  local_2b4 = local_22c * 22.0 * local_244 * local_23c;
  if (40.0 < local_2b4) {
    local_2b4 = 40.0;
  }
  dVar1 = local_224 * 150.0;
  dVar3 = local_234 * 35.0;
  dVar2 = local_24c * 75.0;
  local_2ec = 5;
  fVar9 = (float10)std::pow(local_24c,2);
  dVar1 = (double)((float10)273.15 +
                  ((((((((float10)(((693.0 - dVar1) - dVar3) - dVar2) + (float10)18.0 * fVar9) -
                       (float10)15.0 * (float10)local_244) -
                      (float10)22.0 * (float10)local_22c * (float10)local_244 * (float10)local_224)
                     - (float10)local_2b4) - (float10)9.0 * (float10)local_23c) -
                   (float10)15.0 * (float10)local_254) - (float10)18.6 * (float10)local_22c));
  local_2ec = 0xffffffff;
  local_2bc = dVar1;
  std::string::~string(this_13,local_28c);
  __Unwind_SjLj_Unregister(&local_2f0);
  return (float10)dVar1;
}

