// rea decompile_all
// name: std::ostream::tellp
// address: 0x4977a4
// body: available
// range: 0x4977a4-0x497890 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ostream::tellp() */

undefined4 * std::ostream::tellp(void)

{
  undefined4 *in_stack_00000004;
  int *in_stack_00000008;
  undefined4 *local_9c;
  int *local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  int *local_74;
  undefined4 local_70;
  undefined4 local_6c;
  code *local_58;
  undefined **local_54;
  undefined1 *local_50;
  undefined *local_4c;
  undefined1 *local_48;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_1c [12];
  
  local_48 = (undefined1 *)&local_9c;
  local_50 = local_1c;
  local_74 = in_stack_00000008;
  local_9c = &local_70;
  local_58 = ___gxx_personality_sj0;
  local_54 = &PTR_DAT_004b8d94;
  local_4c = &DAT_00497894;
  __Unwind_SjLj_Register();
  *in_stack_00000004 = 0xffffffff;
  in_stack_00000004[1] = 0xffffffff;
  in_stack_00000004[2] = 0;
  if ((*(byte *)((int)local_74 + *(int *)(*local_74 + -0xc) + 0x14) & 5) == 0) {
    local_98 = *(int **)((int)local_74 + *(int *)(*local_74 + -0xc) + 0x78);
    local_9c = &local_3c;
    local_88 = 0x10;
    local_8c = 1;
    local_94 = 0;
    local_90 = 0;
    local_6c = 2;
    (**(code **)(*local_98 + 0x10))();
    local_28 = local_38;
    local_2c = local_3c;
    local_24 = local_34;
    *in_stack_00000004 = local_3c;
    in_stack_00000004[1] = local_38;
    in_stack_00000004[2] = local_34;
  }
  local_9c = &local_70;
  __Unwind_SjLj_Unregister();
  return in_stack_00000004;
}

