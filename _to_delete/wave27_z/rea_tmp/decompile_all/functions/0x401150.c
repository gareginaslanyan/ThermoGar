// rea decompile_all
// name: ___mingw_CRTStartup
// address: 0x401150
// body: available
// range: 0x401150-0x401265 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x401241 to 0x47c890 _ExitProcess@4 (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void ___mingw_CRTStartup(void)

{
  int *piVar1;
  undefined4 *puVar2;
  UINT uExitCode;
  char **local_10;
  _startupinfo local_c;
  
  _SetUnhandledExceptionFilter_4((LPTOP_LEVEL_EXCEPTION_FILTER)&LAB_00401000);
  __fpreset();
  local_c.newmode = 0;
  ___getmainargs(&__argc,&DAT_004c7000,&local_10,__CRT_glob,&local_c);
  if (__CRT_fmode != 0) {
    __fmode = __CRT_fmode;
    if (_iob_exref != (code *)0x0) {
      __setmode(*(int *)(_iob_exref + 0x10),__CRT_fmode);
    }
    if (_iob_exref != (code *)0xffffffe0) {
      __setmode(*(int *)(_iob_exref + 0x30),__CRT_fmode);
    }
    if (_iob_exref != (code *)0xffffffc0) {
      __setmode(*(int *)(_iob_exref + 0x50),__CRT_fmode);
    }
  }
  piVar1 = (int *)___p__fmode();
  *piVar1 = __fmode;
  __pei386_runtime_relocator();
  puVar2 = (undefined4 *)___p__environ();
  uExitCode = _main(__argc,DAT_004c7000,(char **)*puVar2);
  __cexit();
                    /* WARNING: Subroutine does not return */
  _ExitProcess_4(uExitCode);
}

