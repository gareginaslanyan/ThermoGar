// rea decompile_all
// name: calculateMs
// address: 0x40903e
// body: available
// range: 0x40903e-0x4091c8 inclusive
// range: 0x4091fe-0x409282 inclusive
// range: 0x4092b8-0x409342 inclusive
// range: 0x409378-0x4093ff inclusive
// range: 0x409484-0x40996e inclusive
// range: 0x4099b7-0x4099d2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* calculateMs(std::string) */

float10 __cdecl calculateMs(int *param_1)

{
  double dVar1;
  double dVar2;
  bool bVar3;
  char *pcVar4;
  int iVar5;
  uint uVar6;
  string *this;
  undefined4 extraout_ECX;
  string *this_00;
  undefined4 extraout_ECX_00;
  undefined4 uVar7;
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
  float10 fVar8;
  float10 fVar9;
  undefined1 auStackY_40c [128];
  undefined4 local_310;
  undefined4 local_30c;
  code *local_2f8;
  undefined *local_2f4;
  undefined1 *local_2f0;
  undefined *local_2ec;
  undefined1 *local_2e8;
  double local_2dc;
  double local_2d4;
  double local_2cc;
  double local_2c4;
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
  
  local_2e8 = auStackY_40c + 0x80;
  local_2f8 = ___gxx_personality_sj0;
  local_2f4 = &_gcc_except_table;
  local_2f0 = local_1c;
  local_2ec = &DAT_00409400;
  __Unwind_SjLj_Register(&local_310);
  local_30c = 0xffffffff;
  pcVar4 = (char *)std::string::c_str(this,param_1);
  strcpy(local_21c,pcVar4);
  pcVar4 = uppercase(local_21c);
  std::string::operator=(extraout_ECX,param_1,pcVar4);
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
  uVar7 = extraout_ECX_00;
  while( true ) {
    local_30c = 5;
    iVar5 = std::string::find(uVar7,param_1,'_',0);
    if (iVar5 == -1) break;
    uVar6 = std::string::find(extraout_ECX_01,param_1,'_',0);
    std::string::substr(this_01,local_2ac,param_1,0,uVar6);
    local_30c = 4;
    std::string::operator=(this_02,local_28c,local_2ac);
    local_30c = 5;
    std::string::~string(this_03,local_2ac);
    iVar5 = std::string::find(extraout_ECX_02,param_1,'_',0);
    std::string::substr(this_04,local_2ac,param_1,iVar5 + 1,0xffffffff);
    local_30c = 3;
    std::string::operator=(this_05,param_1,local_2ac);
    local_30c = 5;
    std::string::~string(this_06,local_2ac);
    uVar6 = std::string::find(extraout_ECX_03,param_1,'_',0);
    std::string::substr(this_07,local_2ac,param_1,0,uVar6);
    local_30c = 2;
    pcVar4 = (char *)std::string::c_str(this_08,local_2ac);
    fVar8 = atof(pcVar4);
    local_294 = (double)fVar8;
    local_30c = 5;
    std::string::~string(this_09,local_2ac);
    iVar5 = std::string::find(extraout_ECX_04,param_1,'_',0);
    std::string::substr(this_10,local_2ac,param_1,iVar5 + 1,0xffffffff);
    local_30c = 1;
    std::string::operator=(this_11,param_1,local_2ac);
    local_30c = 5;
    std::string::~string(this_12,local_2ac);
    bVar3 = std::operator==(extraout_ECX_05,local_28c,&_rdata);
    if (bVar3) {
      local_224 = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_06,local_28c,&DAT_0044f502);
    if (bVar3) {
      local_22c = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_07,local_28c,&DAT_0044f505);
    if (bVar3) {
      local_234 = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_08,local_28c,&DAT_0044f508);
    if (bVar3) {
      local_23c = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_09,local_28c,&DAT_0044f50b);
    if (bVar3) {
      local_244 = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_10,local_28c,&DAT_0044f50e);
    if (bVar3) {
      local_24c = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_11,local_28c,&DAT_0044f510);
    if (bVar3) {
      local_254 = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_12,local_28c,&DAT_0044f513);
    if (bVar3) {
      local_25c = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_13,local_28c,&DAT_0044f516);
    if (bVar3) {
      local_264 = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_14,local_28c,&DAT_0044f518);
    if (bVar3) {
      local_26c = local_294;
    }
    local_30c = 5;
    bVar3 = std::operator==(extraout_ECX_15,local_28c,&DAT_0044f51b);
    uVar7 = extraout_ECX_16;
    if (bVar3) {
      local_274 = local_294;
    }
  }
  local_2b4 = 0.0;
  local_2bc = local_264 * 0.5 + local_244 + local_234 + local_25c;
  dVar1 = local_24c * 0.6 + local_224;
  local_30c = 5;
  fVar8 = (float10)std::pow(local_24c,2);
  local_2c4 = (double)((float10)1.5 * fVar8 + (float10)dVar1);
  fVar8 = pow(10.0,(local_22c * 0.5 + local_254 + local_2bc) / -15.0);
  local_2cc = (double)fVar8;
  fVar8 = (float10)std::pow(1.0 - local_2cc,3);
  local_2cc = (double)((float10)1.25 * fVar8);
  local_2d4 = local_2c4 * 5.0 + local_2bc * local_2cc + local_22c * 0.5 + local_254;
  dVar1 = local_2d4 * 24.8;
  fVar8 = (float10)std::pow(local_2d4,2);
  fVar9 = (float10)std::pow(local_2d4,3);
  local_2dc = (double)((float10)(double)((float10)(540.0 - dVar1) + (float10)1.095 * fVar8) -
                      (float10)0.032 * fVar9);
  dVar1 = local_2dc - local_2bc * 18.0;
  fVar8 = (float10)std::pow(local_2bc,2);
  local_2dc = (double)(((float10)dVar1 + (float10)1.42 * fVar8) -
                      (float10)267.0 * (float10)local_2c4);
  dVar1 = local_2dc - local_23c * 42.0;
  dVar2 = local_23c * 2.25;
  fVar8 = (float10)std::pow(local_23c,3);
  dVar1 = ((local_22c * 22.0 + (double)((float10)(dVar2 + dVar1) - (float10)0.1 * fVar8)) -
          local_244 * 7.5) + local_274 * 0.0 + local_26c * -10.0;
  local_30c = 0xffffffff;
  local_2dc = dVar1;
  local_2b4 = dVar1;
  std::string::~string(this_13,local_28c);
  __Unwind_SjLj_Unregister(&local_310);
  return (float10)dVar1;
}

