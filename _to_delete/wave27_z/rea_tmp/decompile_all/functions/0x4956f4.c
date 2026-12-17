// rea decompile_all
// name: std::istream::operator>>
// address: 0x4956f4
// body: available
// range: 0x4956f4-0x495814 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::istream::TEMPNAMEPLACEHOLDERVALUE(std::streambuf*) */

streambuf * __thiscall std::istream::operator>>(istream *this,streambuf *param_1)

{
  bool bVar1;
  int iVar2;
  sentry *this_00;
  streambuf *in_stack_00000008;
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
  local_28 = &PTR_DAT_004b9048;
  local_20 = &DAT_00495815;
  __Unwind_SjLj_Register();
  bVar1 = false;
  local_40 = 0xffffffff;
  sentry::sentry(this_00,local_45,SUB41(param_1,0));
  if (local_45[0] == (istream)0x0) {
    if (in_stack_00000008 == (streambuf *)0x0) goto LAB_004957d4;
  }
  else {
    if (in_stack_00000008 == (streambuf *)0x0) goto LAB_004957d4;
    local_40 = 2;
    iVar2 = __copy_streambufs<char,std::char_traits<char>>
                      (*(streambuf **)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x78),
                       in_stack_00000008);
    if (iVar2 == 0) {
      bVar1 = true;
    }
  }
  if (!bVar1) {
    __Unwind_SjLj_Unregister();
    return param_1;
  }
LAB_004957d4:
  local_40 = 0xffffffff;
  ios::clear();
  __Unwind_SjLj_Unregister();
  return param_1;
}

