// rea decompile_all
// name: std::operator>>
// address: 0x4b6b38
// body: available
// range: 0x4b6b38-0x4b6d34 inclusive
// range: 0x4b6daf-0x4b6dfb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::istream& std::TEMPNAMEPLACEHOLDERVALUE(std::istream&, char*) */

istream * std::operator>>(istream *param_1,char *param_2)

{
  int *piVar1;
  byte *pbVar2;
  ctype *pcVar3;
  locale *this;
  uint uVar4;
  undefined1 auStackY_11c [128];
  uint local_88;
  int local_74;
  uint local_70;
  int local_6c;
  istream local_61 [5];
  undefined4 local_5c;
  code *local_48;
  undefined **local_44;
  undefined1 *local_40;
  undefined *local_3c;
  undefined1 *local_38;
  locale local_2c [16];
  undefined1 local_1c [12];
  
  local_40 = local_1c;
  local_38 = auStackY_11c + 0x80;
  local_48 = ___gxx_personality_sj0;
  local_44 = &PTR_DAT_004b8f74;
  local_3c = &DAT_004b6d35;
  __Unwind_SjLj_Register();
  local_6c = 0;
  local_70 = 0;
  local_5c = 0xffffffff;
  istream::sentry::sentry((sentry *)param_1,local_61,SUB41(param_1,0));
  if (local_61[0] != (istream)0x0) {
    local_74 = *(int *)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 8);
    if (local_74 < 1) {
      local_74 = 0x7fffffff;
    }
    locale::locale(local_2c,local_2c);
    local_5c = 2;
    pcVar3 = use_facet<std::ctype<char>>(local_2c);
    locale::~locale(this);
    piVar1 = *(int **)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x78);
    if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
      local_88 = (uint)*(byte *)piVar1[2];
    }
    else {
      local_5c = 3;
      local_88 = (**(code **)(*piVar1 + 0x24))();
    }
    while (((local_6c < local_74 + -1 && (local_88 != 0xffffffff)) &&
           ((*(byte *)(*(int *)(pcVar3 + 0x18) + (local_88 & 0xff) * 2) & 8) == 0))) {
      *param_2 = (char)local_88;
      local_6c = local_6c + 1;
      local_88 = 0xffffffff;
      pbVar2 = (byte *)piVar1[2];
      if (pbVar2 < (byte *)piVar1[3]) {
        uVar4 = (uint)*pbVar2;
        piVar1[2] = (int)(pbVar2 + 1);
      }
      else {
        local_5c = 3;
        uVar4 = (**(code **)(*piVar1 + 0x28))();
      }
      if (uVar4 != 0xffffffff) {
        if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
          local_88 = (uint)*(byte *)piVar1[2];
        }
        else {
          local_5c = 3;
          local_88 = (**(code **)(*piVar1 + 0x24))();
        }
      }
      param_2 = param_2 + 1;
    }
    if (local_88 == 0xffffffff) {
      local_70 = 2;
    }
    *param_2 = '\0';
    *(undefined4 *)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 8) = 0;
  }
  if (local_6c == 0) {
    local_70 = local_70 | 4;
  }
  if (local_70 == 0) {
    __Unwind_SjLj_Unregister();
    return param_1;
  }
  local_5c = 0xffffffff;
  ios::clear();
  __Unwind_SjLj_Unregister();
  return param_1;
}

