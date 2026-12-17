// rea decompile_all
// name: std::ostream::write
// address: 0x497904
// body: available
// range: 0x497904-0x497a31 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ostream::write(char const*, int) */

char * __thiscall std::ostream::write(ostream *this,char *param_1,int param_2)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  sentry *this_00;
  int in_stack_0000000c;
  ostream local_2c [4];
  int *local_28;
  
  __Unwind_SjLj_Register();
  sentry::sentry(this_00,local_2c);
  if (local_2c[0] != (ostream)0x0) {
    iVar3 = (**(code **)(**(int **)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x78) + 0x30))();
    if (iVar3 != in_stack_0000000c) {
      ios::clear();
    }
  }
  if ((*(byte *)((int)local_28 + *(int *)(*local_28 + -0xc) + 0xd) & 0x20) != 0) {
    cVar2 = uncaught_exception();
    if ((cVar2 == '\0') &&
       (piVar1 = *(int **)((int)local_28 + *(int *)(*local_28 + -0xc) + 0x78), piVar1 != (int *)0x0)
       ) {
      iVar3 = (**(code **)(*piVar1 + 0x18))();
      if (iVar3 == -1) {
        ios::clear();
      }
    }
  }
  __Unwind_SjLj_Unregister();
  return param_1;
}

