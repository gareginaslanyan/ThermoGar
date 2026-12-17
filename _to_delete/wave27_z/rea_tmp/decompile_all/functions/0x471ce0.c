// rea decompile_all
// name: __cxxabiv1::__vmi_class_type_info::__do_upcast
// address: 0x471ce0
// body: available
// range: 0x471ce0-0x471ee2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __cxxabiv1::__vmi_class_type_info::__do_upcast(__cxxabiv1::__class_type_info const*, void const*,
   __cxxabiv1::__class_type_info::__upcast_result&) const */

bool __thiscall
__cxxabiv1::__vmi_class_type_info::__do_upcast
          (__vmi_class_type_info *this,__class_type_info *param_1,void *param_2,
          __upcast_result *param_3)

{
  uint uVar1;
  byte bVar2;
  char cVar3;
  __upcast_result *p_Var4;
  type_info *this_00;
  int iVar5;
  __class_type_info *p_Var6;
  int iVar7;
  int *in_stack_00000010;
  uint local_34;
  int local_2c;
  uint local_28;
  uint local_24;
  type_info *local_20;
  
  cVar3 = __class_type_info::__do_upcast((__class_type_info *)this,param_1,param_2,param_3);
  if (cVar3 != '\0') {
    return true;
  }
  local_34 = in_stack_00000010[2];
  if ((local_34 & 0x10) != 0) {
    local_34 = *(uint *)(param_1 + 8);
  }
  iVar7 = *(int *)(param_1 + 0xc) + -1;
  if (iVar7 != -1) {
    p_Var6 = param_1 + iVar7 * 8 + 0x10;
    do {
      while( true ) {
        local_2c = 0;
        uVar1 = *(uint *)(p_Var6 + 4);
        local_28 = 0;
        local_20 = (type_info *)0x0;
        local_24 = local_34;
        iVar5 = (int)uVar1 >> 8;
        if (((uVar1 >> 1 & 1) != 0) || ((local_34 & 1) != 0)) break;
LAB_00471d46:
        iVar7 = iVar7 + -1;
        p_Var6 = p_Var6 + -8;
        if (iVar7 == -1) goto LAB_00471e90;
      }
      p_Var4 = param_3;
      if (param_3 != (__upcast_result *)0x0) {
        if ((uVar1 & 1) != 0) {
          iVar5 = *(int *)(iVar5 + *(int *)param_3);
        }
        p_Var4 = param_3 + iVar5;
      }
      cVar3 = (**(code **)(**(int **)p_Var6 + 0x18))(*(undefined4 *)p_Var6,param_2,p_Var4,&local_2c)
      ;
      if (cVar3 == '\0') goto LAB_00471d46;
      if ((local_20 == (type_info *)0x8) && ((uVar1 & 1) != 0)) {
        local_20 = *(type_info **)p_Var6;
      }
      if ((3 < (int)local_28) && ((uVar1 >> 1 & 1) == 0)) {
        local_28 = local_28 & 0xfffffffd;
      }
      if (in_stack_00000010[3] == 0) {
        *in_stack_00000010 = local_2c;
        in_stack_00000010[1] = local_28;
        in_stack_00000010[2] = local_24;
        in_stack_00000010[3] = (int)local_20;
        if ((int)local_28 < 4) {
          return true;
        }
        if ((local_28 & 2) == 0) {
          if ((local_28 & 1) == 0) {
            return true;
          }
          bVar2 = (byte)param_1[8] & 2;
        }
        else {
          bVar2 = (byte)param_1[8] & 1;
        }
        if (bVar2 == 0) {
          return true;
        }
        goto LAB_00471d46;
      }
      if (*in_stack_00000010 != local_2c) {
        *in_stack_00000010 = 0;
LAB_00471ed2:
        in_stack_00000010[1] = 2;
        return true;
      }
      if ((*in_stack_00000010 == 0) &&
         (((local_20 == (type_info *)0x8 || (in_stack_00000010[3] == 8)) ||
          (cVar3 = std::type_info::operator==(this_00,local_20), cVar3 == '\0'))))
      goto LAB_00471ed2;
      iVar7 = iVar7 + -1;
      p_Var6 = p_Var6 + -8;
      in_stack_00000010[1] = in_stack_00000010[1] | local_28;
    } while (iVar7 != -1);
  }
LAB_00471e90:
  return in_stack_00000010[1] != 0;
}

