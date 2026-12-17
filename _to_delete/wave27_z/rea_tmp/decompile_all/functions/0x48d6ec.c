// rea decompile_all
// name: std::time_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::do_put
// address: 0x48d6ec
// body: available
// range: 0x48d6ec-0x48d836 inclusive
// range: 0x48d83c-0x48d908 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> >
   >::do_put(std::ostreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, char, tm
   const*, char, char) const */

undefined8 __cdecl
std::time_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::do_put
          (undefined4 param_1,int *param_2,undefined4 param_3,int param_4,undefined4 param_5,
          undefined4 param_6,byte param_7,byte param_8)

{
  undefined4 uVar1;
  ctype *pcVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  id *this;
  ctype *pcVar6;
  ctype *pcVar7;
  undefined1 uVar8;
  tm *ptVar9;
  undefined1 auStack_1e0 [112];
  undefined4 uStack_170;
  char *local_140;
  undefined4 local_128;
  ctype local_120;
  byte local_11f;
  byte local_11e;
  undefined1 local_11d;
  ctype local_11c [256];
  undefined1 local_1c [12];
  
  uStack_170 = 0x48d71a;
  pcVar2 = use_facet<std::ctype<char>>((locale *)(param_4 + 0x6c));
  uStack_170 = 0x48d72c;
  uVar3 = locale::id::_M_id(this);
  iVar4 = *(int *)(*(int *)(param_4 + 0x6c) + 4);
  if ((*(uint *)(*(int *)(param_4 + 0x6c) + 8) <= uVar3) ||
     (local_140 = *(char **)(iVar4 + uVar3 * 4), local_140 == (char *)0x0)) {
    uStack_170 = 0x48d8ef;
    __throw_bad_cast();
    local_140 = *(char **)(iVar4 + uVar3 * 4);
  }
  uVar3 = 0;
  if (pcVar2[0x1c] == (ctype)0x0) {
    do {
      local_11c[uVar3] = SUB41(uVar3,0);
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x100);
    pcVar7 = pcVar2 + 0x1d;
    uVar8 = pcVar7 == (ctype *)0x0;
    (**(code **)(*(int *)pcVar2 + 0x1c))(pcVar2,local_11c,local_1c,pcVar7);
    pcVar2[0x1c] = (ctype)0x1;
    iVar4 = 0x100;
    pcVar6 = local_11c;
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      uVar8 = *pcVar6 == *pcVar7;
      pcVar6 = pcVar6 + 1;
      pcVar7 = pcVar7 + 1;
    } while ((bool)uVar8);
    if (!(bool)uVar8) {
      pcVar2[0x1c] = (ctype)0x2;
    }
    local_120 = (ctype)(**(code **)(*(int *)pcVar2 + 0x18))(pcVar2,0x25);
  }
  else {
    local_120 = pcVar2[0x42];
  }
  if (param_8 == 0) {
    local_11e = 0;
    local_11f = param_7;
  }
  else {
    local_11d = 0;
    local_11f = param_8;
    local_11e = param_7;
  }
  ptVar9 = (tm *)&local_120;
  __timepunct<char>::_M_put
            ((__timepunct<char> *)(uint)param_7,local_140,(uint)auStack_1e0,(char *)0x80,ptVar9);
  local_128 = param_3;
  uVar1 = local_128;
  iVar4 = strlen(auStack_1e0);
  local_128._0_1_ = (char)param_3;
  if ((char)local_128 == '\0') {
    iVar5 = (**(code **)(*param_2 + 0x30))(param_2,auStack_1e0,iVar4,ptVar9,param_6);
    local_128 = uVar1;
    if (iVar5 != iVar4) {
      local_128 = CONCAT31((int3)((uint)param_3 >> 8),1);
    }
    param_3 = local_128;
  }
  return CONCAT44(param_3,param_2);
}

