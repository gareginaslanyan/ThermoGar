// rea decompile_all
// name: std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_num
// address: 0x48b2dc
// body: available
// range: 0x48b2dc-0x48b49a inclusive
// range: 0x48b49c-0x48b50e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::_M_extract_num(std::istreambuf_iterator<char, std::char_traits<char> >,
   std::istreambuf_iterator<char, std::char_traits<char> >, int&, int, int, unsigned int,
   std::ios_base&, std::_Ios_Iostate&) const */

undefined8 __cdecl
std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_num
          (undefined4 param_1,int *param_2,uint param_3,int *param_4,uint param_5,int *param_6,
          int param_7,int param_8,uint param_9,int param_10,uint *param_11)

{
  ctype cVar1;
  ctype *pcVar2;
  uint uVar3;
  uint uVar4;
  ctype *pcVar5;
  ctype *extraout_ECX;
  uint extraout_ECX_00;
  int iVar6;
  int iVar7;
  uint local_1c;
  
  iVar6 = 10;
  pcVar2 = use_facet<std::ctype<char>>((locale *)(param_10 + 0x6c));
  if (param_9 != 2) {
    iVar6 = ((param_9 == 4) - 1 & 0xfffffc19) + 1000;
  }
  iVar7 = 0;
  local_1c = 0;
  do {
    uVar3 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar3 = (uint)*(byte *)param_2[2];
      }
      else {
        uVar3 = (**(code **)(*param_2 + 0x24))(param_2);
      }
      if (uVar3 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    uVar4 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar4 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar4 = (uint)*(byte *)param_4[2];
      }
      else {
        uVar4 = (**(code **)(*param_4 + 0x24))(param_4);
      }
      if (uVar4 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    if (uVar3 == 0xffffffff) {
      if (uVar4 == 0xffffffff) {
LAB_0048b47f:
        if (local_1c == param_9) {
          *param_6 = iVar7;
          return CONCAT44(param_3,param_2);
        }
        *param_11 = *param_11 | 4;
        return CONCAT44(param_3,param_2);
      }
    }
    else if (uVar4 != 0xffffffff) goto LAB_0048b47f;
    if (param_9 <= local_1c) goto LAB_0048b47f;
    uVar3 = 0xffffffff;
    uVar4 = param_9;
    if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar3 = (uint)*(byte *)param_2[2];
      }
      else {
        uVar3 = (**(code **)(*param_2 + 0x24))(param_2);
        uVar4 = extraout_ECX_00;
      }
      if (uVar3 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    pcVar5 = (ctype *)CONCAT31((int3)(uVar4 >> 8),(char)uVar3);
    cVar1 = pcVar2[(uVar3 & 0xff) + 0x11d];
    if (cVar1 == (ctype)0x0) {
      cVar1 = (ctype)(**(code **)(*(int *)pcVar2 + 0x20))(pcVar2,(int)(char)uVar3,0x2a);
      pcVar5 = extraout_ECX;
      if (cVar1 != (ctype)0x2a) {
        pcVar2[(uVar3 & 0xff) + 0x11d] = cVar1;
        pcVar5 = pcVar2;
      }
    }
    if (9 < (byte)((char)cVar1 - 0x30U)) goto LAB_0048b47f;
    iVar7 = (char)cVar1 + -0x30 + iVar7 * 10;
    if ((param_8 < iVar7 * iVar6) || (iVar7 * iVar6 + iVar6 < param_7 + 1)) goto LAB_0048b47f;
    iVar6 = iVar6 / 10;
    istreambuf_iterator<char,std::char_traits<char>>::operator++
              ((istreambuf_iterator<char,std::char_traits<char>> *)
               CONCAT31((int3)((uint)pcVar5 >> 8),cVar1));
    local_1c = local_1c + 1;
  } while( true );
}

