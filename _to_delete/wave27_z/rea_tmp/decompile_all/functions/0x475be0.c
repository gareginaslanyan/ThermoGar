// rea decompile_all
// name: std::locale::_Impl::_M_replace_facet
// address: 0x475be0
// body: available
// range: 0x475be0-0x475c45 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x475c41 to 0x475860 std::locale::_Impl::_M_install_facet (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::locale::_Impl::_M_replace_facet(std::locale::_Impl const*, std::locale::id const*) */

void __thiscall std::locale::_Impl::_M_replace_facet(_Impl *this,_Impl *param_1,id *param_2)

{
  uint uVar1;
  _Impl *extraout_ECX;
  _Impl *extraout_ECX_00;
  _Impl *this_00;
  facet *in_stack_0000000c;
  
  uVar1 = locale::id::_M_id((id *)this);
  if ((*(int *)(param_2 + 8) - 1U < uVar1) ||
     (this_00 = extraout_ECX, *(int *)(*(int *)(param_2 + 4) + uVar1 * 4) == 0)) {
    __throw_runtime_error("locale::_Impl::_M_replace_facet");
    this_00 = extraout_ECX_00;
  }
  _M_install_facet(this_00,(id *)param_1,in_stack_0000000c);
  return;
}

