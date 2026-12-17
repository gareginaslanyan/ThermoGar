// rea decompile_all
// name: ___cxa_call_unexpected
// address: 0x46f590
// body: available
// range: 0x46f590-0x46f713 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x46f6f5 to 0x4706f0 ___cxa_throw (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x46f6fa to 0x470760 ___cxa_rethrow (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x46f70f to 0x472660 __cxxabiv1::__terminate (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void ___cxa_call_unexpected(int param_1)

{
  char cVar1;
  int *piVar2;
  undefined4 *puVar3;
  lsda_header_info *plVar4;
  int in_stack_ffffff5c;
  _func_void *local_74;
  void *local_70;
  uchar *local_6c;
  _Unwind_Context local_34 [24];
  lsda_header_info local_1c [12];
  
  plVar4 = local_1c;
  __Unwind_SjLj_Register();
  ___cxa_begin_catch();
  __cxxabiv1::__unexpected(*(_func_void **)(param_1 + -0x28));
  ___cxa_end_catch();
  ___cxa_end_catch();
  __Unwind_SjLj_Resume();
  ___cxa_begin_catch();
  piVar2 = (int *)___cxa_get_globals_fast();
  puVar3 = (undefined4 *)*piVar2;
  parse_lsda_header(local_34,local_6c,plVar4);
  cVar1 = check_exception_spec
                    ((lsda_header_info *)(puVar3 + 0x14),(type_info *)*puVar3,local_70,
                     in_stack_ffffff5c);
  if (cVar1 != '\0') {
                    /* WARNING: Subroutine does not return */
    ___cxa_rethrow();
  }
  cVar1 = check_exception_spec
                    ((lsda_header_info *)0x0,(type_info *)&std::bad_exception::typeinfo,local_70,
                     in_stack_ffffff5c);
  if (cVar1 == '\0') {
                    /* WARNING: Subroutine does not return */
    __cxxabiv1::__terminate(local_74);
  }
  puVar3 = (undefined4 *)___cxa_allocate_exception();
  *puVar3 = &PTR__bad_exception_004c6298;
                    /* WARNING: Subroutine does not return */
  ___cxa_throw();
}

