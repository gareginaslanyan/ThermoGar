// rea decompile_all
// name: std::ostream::operator<<
// address: 0x498874
// body: available
// range: 0x498874-0x4989ec inclusive
// range: 0x4989f4-0x498a3f inclusive
// range: 0x498b14-0x498b24 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ostream::TEMPNAMEPLACEHOLDERVALUE(double) */

int * __thiscall std::ostream::operator<<(ostream *this,double param_1)

{
  int *piVar1;
  ios iVar2;
  char cVar3;
  int iVar4;
  sentry *this_00;
  char extraout_DL;
  ios *piVar5;
  ostream local_2c [4];
  int *local_28;
  
  __Unwind_SjLj_Register();
  sentry::sentry(this_00,local_2c);
  if (local_2c[0] != (ostream)0x0) {
    piVar1 = *(int **)((int)param_1._0_4_ + *(int *)(*param_1._0_4_ + -0xc) + 0x80);
    if (piVar1 == (int *)0x0) {
      __throw_bad_cast();
    }
    piVar5 = (ios *)((int)param_1._0_4_ + (int)*(ios **)(*param_1._0_4_ + -0xc));
    if (piVar5[0x75] == (ios)0x0) {
      iVar2 = (ios)ios::widen(*(ios **)(*param_1._0_4_ + -0xc),(char)piVar5);
      piVar5[0x74] = iVar2;
      piVar5[0x75] = (ios)0x1;
    }
    (**(code **)(*piVar1 + 0x1c))();
    if (extraout_DL != '\0') {
      ios::clear();
    }
  }
  if (((((*(byte *)((int)local_28 + *(int *)(*local_28 + -0xc) + 0xd) & 0x20) != 0) &&
       (cVar3 = uncaught_exception(), cVar3 == '\0')) &&
      (piVar1 = *(int **)((int)local_28 + *(int *)(*local_28 + -0xc) + 0x78), piVar1 != (int *)0x0))
     && (iVar4 = (**(code **)(*piVar1 + 0x18))(), iVar4 == -1)) {
    ios::clear();
  }
  __Unwind_SjLj_Unregister();
  return param_1._0_4_;
}

