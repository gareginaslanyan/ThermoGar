// rea decompile_all
// name: std::istream::putback
// address: 0x494ff4
// body: available
// range: 0x494ff4-0x4950ce inclusive
// range: 0x4950d4-0x49513c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::istream::putback(char) */

int * __thiscall std::istream::putback(istream *this,char param_1)

{
  int *piVar1;
  uint uVar2;
  sentry *this_00;
  undefined3 in_stack_00000005;
  char in_stack_00000008;
  undefined1 auStackY_ec [128];
  istream local_45 [5];
  undefined4 local_40;
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_1c = auStackY_ec + 0x80;
  local_24 = auStack_18 + 8;
  local_2c = ___gxx_personality_sj0;
  local_28 = &PTR_DAT_004b9148;
  local_20 = &DAT_0049513d;
  __Unwind_SjLj_Register();
  _param_1[1] = 0;
  local_40 = 0xffffffff;
  sentry::sentry(this_00,local_45,(bool)param_1);
  if (local_45[0] == (istream)0x0) {
LAB_004950b4:
    __Unwind_SjLj_Unregister();
    return _param_1;
  }
  piVar1 = *(int **)((int)_param_1 + *(int *)(*_param_1 + -0xc) + 0x78);
  if (piVar1 != (int *)0x0) {
    uVar2 = piVar1[2];
    if (((uint)piVar1[1] < uVar2) && (*(char *)(uVar2 - 1) == in_stack_00000008)) {
      piVar1[2] = uVar2 - 1;
      uVar2 = (uint)*(byte *)(uVar2 - 1);
    }
    else {
      local_40 = 2;
      uVar2 = (**(code **)(*piVar1 + 0x2c))();
    }
    if (uVar2 != 0xffffffff) goto LAB_004950b4;
  }
  local_40 = 0xffffffff;
  ios::clear();
  __Unwind_SjLj_Unregister();
  return _param_1;
}

