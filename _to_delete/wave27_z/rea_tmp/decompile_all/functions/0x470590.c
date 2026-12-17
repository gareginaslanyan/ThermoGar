// rea decompile_all
// name: operator.new
// address: 0x470590
// body: available
// range: 0x470590-0x470608 inclusive
// range: 0x470610-0x47062a inclusive
// range: 0x47065f-0x470691 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x47068d to 0x4706f0 ___cxa_throw (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* operator new(unsigned int) */

void * __cdecl operator_new(uint param_1)

{
  undefined4 *local_5c;
  undefined **ppuStack_58;
  code *pcStack_54;
  void *local_48;
  undefined4 local_44;
  undefined4 local_40;
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_24 = auStack_18 + 8;
  local_1c = (undefined1 *)&local_5c;
  local_5c = &local_44;
  local_2c = ___gxx_personality_sj0;
  local_28 = &_gcc_except_table;
  local_20 = &DAT_00470630;
  __Unwind_SjLj_Register();
  if (param_1 == 0) {
    param_1 = 1;
  }
  local_40 = 1;
  while( true ) {
    local_5c = (undefined4 *)param_1;
    local_48 = (void *)malloc();
    if (local_48 != (void *)0x0) {
      local_5c = &local_44;
      __Unwind_SjLj_Unregister();
      return local_48;
    }
    if (___new_handler == (code *)0x0) break;
    local_40 = 1;
    (*___new_handler)();
  }
  local_5c = (undefined4 *)0x4;
  local_5c = (undefined4 *)___cxa_allocate_exception();
  *local_5c = &PTR__bad_alloc_004c68a8;
  pcStack_54 = std::bad_alloc::~bad_alloc;
  ppuStack_58 = &std::bad_alloc::typeinfo;
  local_40 = 1;
                    /* WARNING: Subroutine does not return */
  ___cxa_throw();
}

