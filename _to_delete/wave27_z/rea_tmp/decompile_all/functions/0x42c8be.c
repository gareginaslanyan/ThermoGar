// rea decompile_all
// name: _main
// address: 0x42c8be
// body: available
// range: 0x42c8be-0x42c9ba inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x42c903 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int __cdecl _main(int _Argc,char **_Argv,char **_Env)

{
  char cVar1;
  int iVar2;
  int iVar3;
  ostream *poVar4;
  _func_ostream_ptr_ostream_ptr *p_Var5;
  ostream *this;
  ostream *this_00;
  size_t in_stack_ffffffd0;
  
  __alloca(in_stack_ffffffd0);
  ___main();
  cVar1 = hp(_Argv[1]);
  if (cVar1 == '\0') {
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  if (_Argc < 3) {
    _pathToTemp = "";
  }
  else {
    _pathToTemp = _Argv[2];
  }
  iVar2 = clock();
  readGUI(_pathToTemp);
  createIN(_pathToTemp);
  reAust(_pathToTemp);
  iVar3 = clock();
  poVar4 = std::operator<<((ostream *)&std::cout,"Total CPU time for calculation is ");
  p_Var5 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<
                     (this,(double)CONCAT44(SUB84((double)iVar3 / 1000.0 - (double)iVar2 / 1000.0,0)
                                            ,poVar4));
  std::ostream::operator<<(this_00,p_Var5);
  return 0;
}

