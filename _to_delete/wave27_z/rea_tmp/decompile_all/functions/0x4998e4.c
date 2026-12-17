// rea decompile_all
// name: std::ostream::operator<<
// address: 0x4998e4
// body: available
// range: 0x4998e4-0x499a6c inclusive
// range: 0x499a74-0x499abf inclusive
// range: 0x499b94-0x499ba4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ostream::TEMPNAMEPLACEHOLDERVALUE(unsigned long long) */

int * __thiscall std::ostream::operator<<(ostream *this,ulonglong param_1)

{
  int *piVar1;
  undefined1 uVar2;
  char cVar3;
  sentry *this_00;
  ios *extraout_ECX;
  ios *this_01;
  ios *extraout_ECX_00;
  char extraout_DL;
  int iVar4;
  ostream local_2c [4];
  int *local_28;
  
  __Unwind_SjLj_Register();
  sentry::sentry(this_00,local_2c);
  if (local_2c[0] != (ostream)0x0) {
    piVar1 = *(int **)((int)(int *)param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x80);
    this_01 = extraout_ECX;
    if (piVar1 == (int *)0x0) {
      __throw_bad_cast();
      this_01 = extraout_ECX_00;
    }
    iVar4 = (int)(int *)param_1 + *(int *)(*(int *)param_1 + -0xc);
    if (*(char *)(iVar4 + 0x75) == '\0') {
      uVar2 = ios::widen(this_01,(char)iVar4);
      *(undefined1 *)(iVar4 + 0x74) = uVar2;
      *(undefined1 *)(iVar4 + 0x75) = 1;
    }
    (**(code **)(*piVar1 + 0x18))();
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
  return (int *)param_1;
}

