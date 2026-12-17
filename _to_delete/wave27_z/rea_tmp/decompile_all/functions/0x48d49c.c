// rea decompile_all
// name: std::time_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::put
// address: 0x48d49c
// body: available
// range: 0x48d49c-0x48d68e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> >
   >::put(std::ostreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, char, tm const*,
   char const*, char const*) const */

undefined8 __cdecl
std::time_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::put
          (int *param_1,int *param_2,undefined4 param_3,int param_4,char param_5,undefined4 param_6,
          byte *param_7,byte *param_8)

{
  byte bVar1;
  undefined4 uVar2;
  ctype cVar3;
  ctype *pcVar4;
  uint uVar5;
  undefined1 extraout_DL;
  byte *pbVar6;
  ctype local_28;
  ctype local_27;
  
  pcVar4 = use_facet<std::ctype<char>>((locale *)(param_4 + 0x6c));
  uVar2 = param_3;
  for (; param_7 != param_8; param_7 = param_7 + 1) {
    bVar1 = *param_7;
    param_3._1_3_ = (undefined3)((uint)uVar2 >> 8);
    if (pcVar4[bVar1 + 0x11d] == (ctype)0x0) {
      cVar3 = (ctype)(**(code **)(*(int *)pcVar4 + 0x20))(pcVar4,(int)(char)bVar1,0);
      if (cVar3 != (ctype)0x0) {
        pcVar4[bVar1 + 0x11d] = cVar3;
      }
      if (cVar3 != (ctype)0x25) goto LAB_0048d4f6;
LAB_0048d56c:
      pbVar6 = param_7 + 1;
      if (pbVar6 == param_8) break;
      local_28 = (ctype)0x0;
      bVar1 = *pbVar6;
      cVar3 = pcVar4[bVar1 + 0x11d];
      if ((cVar3 == (ctype)0x0) &&
         (cVar3 = (ctype)(**(code **)(*(int *)pcVar4 + 0x20))(pcVar4,(int)(char)bVar1,0),
         cVar3 != (ctype)0x0)) {
        pcVar4[bVar1 + 0x11d] = cVar3;
      }
      local_27 = cVar3;
      if (cVar3 == (ctype)0x4f || cVar3 == (ctype)0x45) {
        pbVar6 = param_7 + 2;
        if (pbVar6 == param_8) break;
        bVar1 = *pbVar6;
        local_27 = pcVar4[bVar1 + 0x11d];
        if ((local_27 == (ctype)0x0) &&
           (local_27 = (ctype)(**(code **)(*(int *)pcVar4 + 0x20))(pcVar4,(int)(char)bVar1,0),
           local_27 != (ctype)0x0)) {
          pcVar4[bVar1 + 0x11d] = local_27;
        }
        local_28 = cVar3;
      }
      param_2 = (int *)(**(code **)(*param_1 + 8))
                                 (param_1,param_2,uVar2,param_4,(int)param_5,param_6,
                                  (int)(char)local_27,(int)(char)local_28);
      param_3 = CONCAT31(param_3._1_3_,extraout_DL);
      param_7 = pbVar6;
      uVar2 = param_3;
    }
    else {
      if (pcVar4[bVar1 + 0x11d] == (ctype)0x25) goto LAB_0048d56c;
LAB_0048d4f6:
      param_3._0_1_ = (char)uVar2;
      bVar1 = *param_7;
      if ((char)param_3 == '\0') {
        if ((byte *)param_2[5] < (byte *)param_2[6]) {
          *(byte *)param_2[5] = bVar1;
          param_2[5] = param_2[5] + 1;
          uVar5 = (uint)bVar1;
        }
        else {
          uVar5 = (**(code **)(*param_2 + 0x34))(param_2,bVar1);
        }
        if (uVar5 == 0xffffffff) {
          param_3 = CONCAT31(param_3._1_3_,1);
          uVar2 = param_3;
        }
      }
    }
    param_3 = uVar2;
    uVar2 = param_3;
  }
  return CONCAT44(uVar2,param_2);
}

