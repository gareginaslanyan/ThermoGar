// rea decompile_all
// name: std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get_time
// address: 0x48adcc
// body: available
// range: 0x48adcc-0x48af26 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::do_get_time(std::istreambuf_iterator<char, std::char_traits<char> >,
   std::istreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, std::_Ios_Iostate&, tm*)
   const */

undefined8 __thiscall
std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get_time
          (time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>> *this,
          undefined4 param_2,undefined4 param_3,undefined4 param_4,int *param_5,uint param_6,
          int param_7,uint *param_8,undefined4 param_9)

{
  bool bVar1;
  undefined8 uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined8 uVar7;
  
  uVar3 = locale::id::_M_id((id *)this);
  iVar6 = *(int *)(*(int *)(param_7 + 0x6c) + 4);
  if ((*(uint *)(*(int *)(param_7 + 0x6c) + 8) <= uVar3) ||
     (iVar4 = *(int *)(iVar6 + uVar3 * 4), iVar4 == 0)) {
    __throw_bad_cast();
    iVar4 = *(int *)(iVar6 + uVar3 * 4);
  }
  uVar7 = _M_extract_via_format
                    (param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9,
                     *(undefined4 *)(*(int *)(iVar4 + 8) + 0x10));
  iVar6 = (int)((ulonglong)uVar7 >> 0x20);
  piVar5 = (int *)uVar7;
  uVar2 = CONCAT44(0xffffffff,piVar5);
  if ((piVar5 != (int *)0x0) && (uVar2 = uVar7, iVar6 == -1)) {
    if ((byte *)piVar5[2] < (byte *)piVar5[3]) {
      uVar3 = (uint)*(byte *)piVar5[2];
    }
    else {
      uVar3 = (**(code **)(*piVar5 + 0x24))(piVar5);
    }
    uVar2 = CONCAT44(uVar3,piVar5);
    if (uVar3 == 0xffffffff) {
      uVar2 = 0xffffffff00000000;
    }
  }
  param_3 = (undefined4)uVar2;
  uVar3 = 0xffffffff;
  if ((param_5 != (int *)0x0) && (uVar3 = param_6, param_6 == 0xffffffff)) {
    if ((byte *)param_5[2] < (byte *)param_5[3]) {
      uVar3 = (uint)*(byte *)param_5[2];
    }
    else {
      uVar3 = (**(code **)(*param_5 + 0x24))(param_5);
    }
  }
  bVar1 = false;
  if ((int)((ulonglong)uVar2 >> 0x20) == -1) {
    if (uVar3 != 0xffffffff) goto LAB_0048aecc;
  }
  else if (uVar3 == 0xffffffff) goto LAB_0048aecc;
  bVar1 = true;
LAB_0048aecc:
  if (bVar1) {
    *param_8 = *param_8 | 2;
  }
  return CONCAT44(iVar6,param_3);
}

