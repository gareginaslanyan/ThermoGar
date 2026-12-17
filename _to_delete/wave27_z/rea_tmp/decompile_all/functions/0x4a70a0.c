// rea decompile_all
// name: std::__pad<char,std::char_traits<char>>::_S_pad
// address: 0x4a70a0
// body: available
// range: 0x4a70a0-0x4a71cd inclusive
// range: 0x4a71d0-0x4a735b inclusive
// range: 0x4a7360-0x4a7575 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::__pad<char, std::char_traits<char> >::_S_pad(std::ios_base&, char, char*, char const*, int,
   int, bool) */

void __cdecl
std::__pad<char,std::char_traits<char>>::_S_pad
          (ios_base *param_1,char param_2,char *param_3,char *param_4,int param_5,int param_6,
          bool param_7)

{
  int iVar1;
  bool bVar2;
  ctype cVar3;
  ctype cVar4;
  ctype *pcVar5;
  uint uVar6;
  int iVar7;
  ctype cVar8;
  ctype *pcVar9;
  ctype *pcVar10;
  undefined1 uVar11;
  int local_128;
  ctype local_11c [256];
  undefined1 local_1c [12];
  
  iVar1 = param_5 - param_6;
  if ((*(uint *)(param_1 + 0xc) & 0xb0) == 0x20) {
    memcpy(param_3,param_4,param_6);
    memset(param_3 + param_6,(int)param_2,iVar1);
    return;
  }
  local_128 = 0;
  if (((*(uint *)(param_1 + 0xc) & 0xb0) != 0x10) || (!param_7)) goto LAB_004a70f3;
  pcVar5 = use_facet<std::ctype<char>>((locale *)(param_1 + 0x6c));
  bVar2 = false;
  cVar4 = pcVar5[0x1c];
  uVar6 = 0;
  if (cVar4 == (ctype)0x0) {
    do {
      local_11c[uVar6] = SUB41(uVar6,0);
      uVar6 = uVar6 + 1;
    } while (uVar6 < 0x100);
    pcVar9 = pcVar5 + 0x1d;
    uVar11 = pcVar9 == (ctype *)0x0;
    (**(code **)(*(int *)pcVar5 + 0x1c))(pcVar5,local_11c,local_1c,pcVar9);
    pcVar5[0x1c] = (ctype)0x1;
    iVar7 = 0x100;
    pcVar10 = local_11c;
    do {
      if (iVar7 == 0) break;
      iVar7 = iVar7 + -1;
      uVar11 = *pcVar10 == *pcVar9;
      pcVar10 = pcVar10 + 1;
      pcVar9 = pcVar9 + 1;
    } while ((bool)uVar11);
    if (!(bool)uVar11) {
      pcVar5[0x1c] = (ctype)0x2;
    }
    cVar3 = (ctype)(**(code **)(*(int *)pcVar5 + 0x18))(pcVar5,0x2d);
    cVar4 = pcVar5[0x1c];
  }
  else {
    cVar3 = pcVar5[0x4a];
  }
  cVar8 = (ctype)*param_4;
  if (cVar3 == cVar8) {
LAB_004a73f4:
    bVar2 = true;
  }
  else {
    uVar6 = 0;
    if (cVar4 == (ctype)0x0) {
      do {
        local_11c[uVar6] = SUB41(uVar6,0);
        uVar6 = uVar6 + 1;
      } while (uVar6 < 0x100);
      pcVar9 = pcVar5 + 0x1d;
      uVar11 = pcVar9 == (ctype *)0x0;
      (**(code **)(*(int *)pcVar5 + 0x1c))(pcVar5,local_11c,local_1c,pcVar9);
      pcVar5[0x1c] = (ctype)0x1;
      iVar7 = 0x100;
      pcVar10 = local_11c;
      do {
        if (iVar7 == 0) break;
        iVar7 = iVar7 + -1;
        uVar11 = *pcVar10 == *pcVar9;
        pcVar10 = pcVar10 + 1;
        pcVar9 = pcVar9 + 1;
      } while ((bool)uVar11);
      if (!(bool)uVar11) {
        pcVar5[0x1c] = (ctype)0x2;
      }
      cVar3 = (ctype)(**(code **)(*(int *)pcVar5 + 0x18))(pcVar5,0x2b);
      cVar4 = pcVar5[0x1c];
      cVar8 = (ctype)*param_4;
    }
    else {
      cVar3 = pcVar5[0x48];
    }
    if (cVar3 == cVar8) goto LAB_004a73f4;
  }
  uVar6 = 0;
  if (cVar4 == (ctype)0x0) {
    do {
      local_11c[uVar6] = SUB41(uVar6,0);
      uVar6 = uVar6 + 1;
    } while (uVar6 < 0x100);
    pcVar9 = pcVar5 + 0x1d;
    uVar11 = pcVar9 == (ctype *)0x0;
    (**(code **)(*(int *)pcVar5 + 0x1c))(pcVar5,local_11c,local_1c,pcVar9);
    pcVar5[0x1c] = (ctype)0x1;
    iVar7 = 0x100;
    pcVar10 = local_11c;
    do {
      if (iVar7 == 0) break;
      iVar7 = iVar7 + -1;
      uVar11 = *pcVar10 == *pcVar9;
      pcVar10 = pcVar10 + 1;
      pcVar9 = pcVar9 + 1;
    } while ((bool)uVar11);
    if (!(bool)uVar11) {
      pcVar5[0x1c] = (ctype)0x2;
    }
    cVar4 = (ctype)(**(code **)(*(int *)pcVar5 + 0x18))(pcVar5,0x30);
    cVar8 = (ctype)*param_4;
  }
  else {
    cVar4 = pcVar5[0x4d];
  }
  if ((cVar4 == cVar8) && (1 < param_6)) {
    uVar6 = 0;
    if (pcVar5[0x1c] == (ctype)0x0) {
      do {
        local_11c[uVar6] = SUB41(uVar6,0);
        uVar6 = uVar6 + 1;
      } while (uVar6 < 0x100);
      pcVar9 = pcVar5 + 0x1d;
      uVar11 = pcVar9 == (ctype *)0x0;
      (**(code **)(*(int *)pcVar5 + 0x1c))(pcVar5,local_11c,local_1c,pcVar9);
      pcVar5[0x1c] = (ctype)0x1;
      iVar7 = 0x100;
      pcVar10 = local_11c;
      do {
        if (iVar7 == 0) break;
        iVar7 = iVar7 + -1;
        uVar11 = *pcVar10 == *pcVar9;
        pcVar10 = pcVar10 + 1;
        pcVar9 = pcVar9 + 1;
      } while ((bool)uVar11);
      if (!(bool)uVar11) {
        pcVar5[0x1c] = (ctype)0x2;
      }
      cVar4 = (ctype)(**(code **)(*(int *)pcVar5 + 0x18))(pcVar5,0x78);
    }
    else {
      cVar4 = pcVar5[0x95];
    }
    cVar3 = *(ctype *)(param_4 + 1);
    if (cVar4 != cVar3) {
      uVar6 = 0;
      if (pcVar5[0x1c] == (ctype)0x0) {
        do {
          local_11c[uVar6] = SUB41(uVar6,0);
          uVar6 = uVar6 + 1;
        } while (uVar6 < 0x100);
        pcVar9 = pcVar5 + 0x1d;
        uVar11 = pcVar9 == (ctype *)0x0;
        (**(code **)(*(int *)pcVar5 + 0x1c))(pcVar5,local_11c,local_1c,pcVar9);
        pcVar5[0x1c] = (ctype)0x1;
        iVar7 = 0x100;
        pcVar10 = local_11c;
        do {
          if (iVar7 == 0) break;
          iVar7 = iVar7 + -1;
          uVar11 = *pcVar10 == *pcVar9;
          pcVar10 = pcVar10 + 1;
          pcVar9 = pcVar9 + 1;
        } while ((bool)uVar11);
        if (!(bool)uVar11) {
          pcVar5[0x1c] = (ctype)0x2;
        }
        cVar4 = (ctype)(**(code **)(*(int *)pcVar5 + 0x18))(pcVar5,0x58);
        cVar3 = *(ctype *)(param_4 + 1);
      }
      else {
        cVar4 = pcVar5[0x75];
      }
      if (cVar4 != cVar3) goto LAB_004a72b2;
    }
    *param_3 = *param_4;
    param_3[1] = param_4[1];
    param_3 = param_3 + 2;
    local_128 = 2;
  }
  else {
LAB_004a72b2:
    if (bVar2) {
      *param_3 = *param_4;
      param_3 = param_3 + 1;
      local_128 = 1;
    }
  }
LAB_004a70f3:
  memset(param_3,(int)param_2,iVar1);
  memcpy(param_3 + iVar1,param_4 + local_128,param_6 - local_128);
  return;
}

