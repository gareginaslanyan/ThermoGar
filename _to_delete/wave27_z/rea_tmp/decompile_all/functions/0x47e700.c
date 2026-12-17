// rea decompile_all
// name: __gnu_cxx::__pool_alloc<wchar_t>::allocate
// address: 0x47e700
// body: available
// range: 0x47e700-0x47e82a inclusive
// range: 0x47e830-0x47e8a8 inclusive
// range: 0x47e91b-0x47e952 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __gnu_cxx::__pool_alloc<wchar_t>::allocate(unsigned int, void const*) */

undefined4 * __cdecl __gnu_cxx::__pool_alloc<wchar_t>::allocate(uint param_1,void *param_2)

{
  __pool_alloc_base *this;
  undefined4 *puVar1;
  int iVar2;
  undefined4 *local_68;
  
  __Unwind_SjLj_Register();
  local_68 = (undefined4 *)0x0;
  if (param_2 != (void *)0x0) {
    if ((int)param_2 < 0) {
      std::__throw_bad_alloc();
    }
    else {
      if (_S_force_new == 0) {
        iVar2 = getenv();
        if (iVar2 == 0) {
          iVar2 = -1;
        }
        else {
          iVar2 = 1;
        }
        __atomic_add(&_S_force_new,iVar2);
      }
      if ((0x80 < (uint)((int)param_2 * 2)) || (_S_force_new == 1)) {
        puVar1 = operator_new((int)param_2 * 2);
        __Unwind_SjLj_Unregister();
        return puVar1;
      }
      this = (__pool_alloc_base *)
             __pool_alloc_base::_M_get_free_list((__pool_alloc_base *)param_1,param_1);
      __pool_alloc_base::_M_get_mutex();
      if (__CRT_MT != 0) {
        ___gthr_win32_mutex_lock();
      }
      local_68 = *(undefined4 **)this;
      if (local_68 == (undefined4 *)0x0) {
        local_68 = (undefined4 *)__pool_alloc_base::_M_refill(this,param_1);
      }
      else {
        *(undefined4 *)this = *local_68;
      }
      if (local_68 == (undefined4 *)0x0) {
        std::__throw_bad_alloc();
      }
      if (__CRT_MT != 0) {
        ___gthr_win32_mutex_unlock();
      }
    }
  }
  __Unwind_SjLj_Unregister();
  return local_68;
}

