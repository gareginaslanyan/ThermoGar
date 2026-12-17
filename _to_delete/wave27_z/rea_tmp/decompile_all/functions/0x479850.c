// rea decompile_all
// name: std::runtime_error::~runtime_error
// address: 0x479850
// body: available
// range: 0x479850-0x47990b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::runtime_error::~runtime_error() */

void __thiscall std::runtime_error::~runtime_error(runtime_error *this)

{
  allocator *paVar1;
  int iVar2;
  exception *extraout_ECX;
  exception *this_00;
  exception *extraout_ECX_00;
  exception *extraout_ECX_01;
  undefined4 *in_stack_00000004;
  
  __Unwind_SjLj_Register();
  *in_stack_00000004 = &PTR__runtime_error_004c6330;
  paVar1 = (allocator *)(in_stack_00000004[1] + -0xc);
  this_00 = extraout_ECX;
  if (paVar1 != (allocator *)&std::string::_Rep::_S_empty_rep_storage) {
    iVar2 = __gnu_cxx::__exchange_and_add((int *)(in_stack_00000004[1] + -4),-1);
    this_00 = extraout_ECX_00;
    if (iVar2 < 1) {
      std::string::_Rep::_M_destroy(paVar1);
      this_00 = extraout_ECX_01;
    }
  }
  exception::~exception(this_00);
  operator_delete(in_stack_00000004);
  __Unwind_SjLj_Unregister();
  return;
}

