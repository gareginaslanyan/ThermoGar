// rea decompile_all
// name: std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get_year
// address: 0x48af2c
// body: available
// range: 0x48af2c-0x48b221 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::do_get_year(std::istreambuf_iterator<char, std::char_traits<char> >,
   std::istreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, std::_Ios_Iostate&, tm*)
   const */

undefined8 __cdecl
std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get_year
          (undefined4 param_1,int *param_2,uint param_3,int *param_4,uint param_5,int param_6,
          uint *param_7,int param_8)

{
  bool bVar1;
  char cVar2;
  ctype cVar3;
  ctype *pcVar4;
  uint uVar5;
  uint uVar6;
  undefined4 extraout_ECX;
  undefined4 uVar7;
  undefined3 uVar8;
  undefined4 extraout_ECX_00;
  undefined3 extraout_var;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  uint uVar9;
  int local_18;
  
  uVar9 = 0;
  pcVar4 = use_facet<std::ctype<char>>((locale *)(param_6 + 0x6c));
  local_18 = 0;
  uVar7 = extraout_ECX;
  do {
    uVar5 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar5 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar5 = (uint)*(byte *)param_2[2];
      }
      else {
        uVar5 = (**(code **)(*param_2 + 0x24))(param_2);
        uVar7 = extraout_ECX_01;
      }
      if (uVar5 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    uVar6 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar6 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar6 = (uint)*(byte *)param_4[2];
      }
      else {
        uVar6 = (**(code **)(*param_4 + 0x24))(param_4);
        uVar7 = extraout_ECX_02;
      }
      if (uVar6 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    if (uVar5 == 0xffffffff) {
      if (uVar6 == 0xffffffff) break;
    }
    else if (uVar6 != 0xffffffff) break;
    if (3 < uVar9) break;
    uVar5 = 0xffffffff;
    if ((param_2 == (int *)0x0) || (uVar5 = param_3, param_3 != 0xffffffff)) {
LAB_0048b01c:
      uVar6 = uVar5 & 0xff;
      cVar2 = (char)uVar5;
      uVar8 = (undefined3)((uint)uVar7 >> 8);
      cVar3 = pcVar4[uVar6 + 0x11d];
    }
    else {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar5 = (uint)*(byte *)param_2[2];
      }
      else {
        uVar5 = (**(code **)(*param_2 + 0x24))(param_2);
        uVar7 = extraout_ECX_03;
      }
      if (uVar5 != 0xffffffff) goto LAB_0048b01c;
      param_2 = (int *)0x0;
      uVar6 = 0xff;
      cVar2 = -1;
      uVar8 = (undefined3)((uint)uVar7 >> 8);
      cVar3 = pcVar4[0x21c];
    }
    if (cVar3 == (ctype)0x0) {
      cVar3 = (ctype)(**(code **)(*(int *)pcVar4 + 0x20))(pcVar4,(int)cVar2,0x2a);
      if (cVar3 != (ctype)0x2a) {
        pcVar4[uVar6 + 0x11d] = cVar3;
      }
      uVar8 = extraout_var;
    }
    if (9 < (byte)((char)cVar3 - 0x30U)) break;
    uVar9 = uVar9 + 1;
    local_18 = (char)cVar3 + -0x30 + local_18 * 10;
    istreambuf_iterator<char,std::char_traits<char>>::operator++
              ((istreambuf_iterator<char,std::char_traits<char>> *)CONCAT31(uVar8,cVar3));
    uVar7 = extraout_ECX_00;
  } while( true );
  if (uVar9 == 2 || uVar9 == 4) {
    if (uVar9 != 2) {
      local_18 = local_18 + -0x76c;
    }
    *(int *)(param_8 + 0x14) = local_18;
  }
  else {
    *param_7 = *param_7 | 4;
  }
  uVar9 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar9 = (uint)*(byte *)param_2[2];
    }
    else {
      uVar9 = (**(code **)(*param_2 + 0x24))(param_2);
    }
    if (uVar9 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  uVar5 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar5 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar5 = (uint)*(byte *)param_4[2];
    }
    else {
      uVar5 = (**(code **)(*param_4 + 0x24))(param_4);
    }
  }
  bVar1 = false;
  if (uVar9 == 0xffffffff) {
    if (uVar5 != 0xffffffff) goto LAB_0048b12c;
  }
  else if (uVar5 == 0xffffffff) goto LAB_0048b12c;
  bVar1 = true;
LAB_0048b12c:
  if (bVar1) {
    *param_7 = *param_7 | 2;
  }
  return CONCAT44(param_3,param_2);
}

