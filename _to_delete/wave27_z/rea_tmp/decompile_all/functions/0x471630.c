// rea decompile_all
// name: __cxxabiv1::__si_class_type_info::__do_dyncast
// address: 0x471630
// body: available
// range: 0x471630-0x4716fb inclusive
// range: 0x471700-0x471715 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __cxxabiv1::__si_class_type_info::__do_dyncast(int, __cxxabiv1::__class_type_info::__sub_kind,
   __cxxabiv1::__class_type_info const*, void const*, __cxxabiv1::__class_type_info const*, void
   const*, __cxxabiv1::__class_type_info::__dyncast_result&) const */

undefined1 __thiscall
__cxxabiv1::__si_class_type_info::__do_dyncast
          (__si_class_type_info *this,type_info *param_1,int param_3,int param_4,undefined4 param_5,
          int param_6,undefined4 param_7,int param_8,int *param_9)

{
  char cVar1;
  undefined1 uVar2;
  type_info *this_00;
  
  cVar1 = std::type_info::operator==((type_info *)this,param_1);
  if (cVar1 != '\0') {
    *param_9 = param_6;
    param_9[1] = param_4;
    if (param_3 < 0) {
      if (param_3 == -2) {
        param_9[3] = 1;
      }
    }
    else {
      param_9[3] = (uint)(param_6 + param_3 == param_8) * 5 + 1;
    }
    return 0;
  }
  if ((param_6 == param_8) && (cVar1 = std::type_info::operator==(this_00,param_1), cVar1 != '\0'))
  {
    param_9[2] = param_4;
    return 0;
  }
  uVar2 = (**(code **)(**(int **)(param_1 + 8) + 0x1c))
                    (*(undefined4 *)(param_1 + 8),param_3,param_4,param_5,param_6,param_7,param_8,
                     param_9);
  return uVar2;
}

