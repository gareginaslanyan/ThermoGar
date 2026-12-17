// rea decompile_all
// name: std::istream::operator>>
// address: 0x496904
// body: available
// range: 0x496904-0x496a4c inclusive
// range: 0x496a84-0x496aba inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::istream::TEMPNAMEPLACEHOLDERVALUE(short&) */

short * __thiscall std::istream::operator>>(istream *this,short *param_1)

{
  int *piVar1;
  bool bVar2;
  undefined2 *in_stack_00000008;
  undefined1 auStackY_11c [128];
  int local_64;
  istream local_49 [5];
  undefined4 local_44;
  code *local_30;
  undefined **local_2c;
  undefined1 *local_28;
  undefined *local_24;
  undefined1 *local_20;
  undefined1 local_14 [4];
  
  local_28 = local_14;
  local_20 = auStackY_11c + 0x80;
  local_30 = ___gxx_personality_sj0;
  local_2c = &PTR_DAT_004b9108;
  local_24 = &DAT_00496a54;
  __Unwind_SjLj_Register();
  local_44 = 0xffffffff;
  sentry::sentry((sentry *)param_1,local_49,SUB41(param_1,0));
  if (local_49[0] != (istream)0x0) {
    bVar2 = false;
    piVar1 = *(int **)((int)param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x84);
    if (piVar1 == (int *)0x0) {
      local_44 = 2;
      __throw_bad_cast();
    }
    local_44 = 2;
    (**(code **)(*piVar1 + 0xc))();
    if ((local_64 < -0x8000) || (0x7fff < local_64)) {
      bVar2 = true;
    }
    else {
      *in_stack_00000008 = (short)local_64;
    }
    if (bVar2) {
      local_44 = 0xffffffff;
      ios::clear();
    }
  }
  __Unwind_SjLj_Unregister();
  return param_1;
}

