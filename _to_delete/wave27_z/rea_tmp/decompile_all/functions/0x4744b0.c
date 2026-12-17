// rea decompile_all
// name: std::locale::global
// address: 0x4744b0
// body: available
// range: 0x4744b0-0x474612 inclusive
// range: 0x474673-0x474683 inclusive
// range: 0x47471e-0x4747ac inclusive
// range: 0x4747b0-0x4747f0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::locale::global(std::locale const&) */

locale * __thiscall std::locale::global(locale *this,locale *param_1)

{
  int iVar1;
  int iVar2;
  locale *this_00;
  locale *extraout_ECX;
  locale *this_01;
  locale *extraout_ECX_00;
  locale *extraout_ECX_01;
  locale *extraout_ECX_02;
  locale *extraout_ECX_03;
  locale *extraout_ECX_04;
  locale *extraout_ECX_05;
  undefined4 *in_stack_00000008;
  int local_5c;
  int local_3c [4];
  undefined1 *local_2c;
  
  __Unwind_SjLj_Register();
  _S_initialize(this_00);
  local_2c = &__gnu_internal::locale_mutex;
  if (__CRT_MT != 0) {
    ___gthr_win32_mutex_lock();
  }
  __gnu_cxx::__atomic_add((int *)*in_stack_00000008,1);
  _S_global = *in_stack_00000008;
  name();
  iVar1 = std::string::compare((string *)0x6,(char *)local_3c);
  this_01 = extraout_ECX;
  if ((allocator *)(local_3c[0] + -0xc) != (allocator *)&std::string::_Rep::_S_empty_rep_storage) {
    iVar2 = __gnu_cxx::__exchange_and_add((int *)(local_3c[0] + -4),-1);
    this_01 = extraout_ECX_04;
    if (iVar2 < 1) {
      std::string::_Rep::_M_destroy((allocator *)(local_3c[0] + -0xc));
      this_01 = extraout_ECX_05;
    }
  }
  if (iVar1 != 0) {
    name();
    setlocale();
    this_01 = extraout_ECX_01;
    if ((allocator *)(local_5c + -0xc) != (allocator *)&std::string::_Rep::_S_empty_rep_storage) {
      iVar1 = __gnu_cxx::__exchange_and_add((int *)(local_5c + -4),-1);
      this_01 = extraout_ECX_02;
      if (iVar1 < 1) {
        std::string::_Rep::_M_destroy((allocator *)(local_5c + -0xc));
        this_01 = extraout_ECX_03;
      }
    }
  }
  if (__CRT_MT != 0) {
    ___gthr_win32_mutex_unlock();
    this_01 = extraout_ECX_00;
  }
  locale(this_01,(_Impl *)param_1);
  __Unwind_SjLj_Unregister();
  return param_1;
}

